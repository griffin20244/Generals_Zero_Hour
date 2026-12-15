/*
**	Command & Conquer Generals(tm) / Zero Hour(tm)
**	Copyright 2025 Electronic Arts Inc.
**
**	This program is free software: you can redistribute it and/or modify
**	it under the terms of the GNU General Public License as published by
**	the Free Software Foundation, either version 3 of the License, or
**	(at your option) any later version.
**
**	This program is distributed in the hope that it will be useful,
**	but WITHOUT ANY WARRANTY; without even the implied warranty of
**	MERCHANTIBILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
**	GNU General Public License for more details.
*/

#include "PreRTS.h"	// This must go first in EVERY cpp file in the GameEngine

#if defined(_DEBUG) || defined(_INTERNAL) || defined(IG_DEBUG_STACKTRACE)

#include <DbgHelp.h>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma pack(push, 8)
#pragma comment(linker, "/defaultlib:Dbghelp.lib")

#include "Common/StackDump.h"
#include "Common/Debug.h"

// DbgHelp's stack and symbol APIs use 64-bit addresses on every architecture.
// The project is now built for AMD64, so never route an instruction pointer,
// stack pointer, or symbol address through DWORD/LONG.
static Bool gsInit = FALSE;

static BOOL InitSymbolInfo(void);
static void UninitSymbolInfo(void);
static void MakeStackTrace(const CONTEXT* context, unsigned int skipFrames,
                           void (*callback)(const char*));
static void WriteStackLine(void* address, void (*callback)(const char*));

void StackDumpDefaultHandler(const char* line)
{
    if (line != NULL)
    {
        DEBUG_LOG(("%s", line));
    }
}

static BOOL InitSymbolInfo(void)
{
    if (gsInit == TRUE)
    {
        return TRUE;
    }

    HANDLE process = GetCurrentProcess();
    SymSetOptions(SymGetOptions() | SYMOPT_DEFERRED_LOADS |
                  SYMOPT_UNDNAME | SYMOPT_LOAD_LINES |
                  SYMOPT_OMAP_FIND_NEAREST);

    // Invading the process lets DbgHelp discover the executable and loaded
    // modules using their real 64-bit image bases.
    if (!SymInitialize(process, NULL, TRUE))
    {
        return FALSE;
    }

    gsInit = TRUE;
    atexit(UninitSymbolInfo);
    return TRUE;
}

static void UninitSymbolInfo(void)
{
    if (gsInit == TRUE)
    {
        gsInit = FALSE;
        SymCleanup(GetCurrentProcess());
    }
}

static BOOL WalkOneFrame(CONTEXT* context, STACKFRAME64* frame,
                         HANDLE process, HANDLE thread)
{
    return StackWalk64(
        IMAGE_FILE_MACHINE_AMD64,
        process,
        thread,
        frame,
        context,
        NULL,
        SymFunctionTableAccess64,
        SymGetModuleBase64,
        NULL);
}

static void InitializeStackFrame(const CONTEXT* context, STACKFRAME64* frame)
{
    memset(frame, 0, sizeof(*frame));
    frame->AddrPC.Offset = context->Rip;
    frame->AddrPC.Mode = AddrModeFlat;
    frame->AddrStack.Offset = context->Rsp;
    frame->AddrStack.Mode = AddrModeFlat;
    frame->AddrFrame.Offset = context->Rbp;
    frame->AddrFrame.Mode = AddrModeFlat;
}

// Capture the current thread without inline assembly. MSVC does not support
// inline x86 assembly in an x64 compilation.
void StackDump(void (*callback)(const char*))
{
    if (callback == NULL)
    {
        callback = StackDumpDefaultHandler;
    }

    CONTEXT context;
    memset(&context, 0, sizeof(context));
    RtlCaptureContext(&context);
    MakeStackTrace(&context, 2, callback);
}

void StackDumpFromContext(DWORD64 instructionPointer, DWORD64 stackPointer,
                          DWORD64 framePointer, void (*callback)(const char*))
{
    CONTEXT context;
    memset(&context, 0, sizeof(context));
    context.ContextFlags = CONTEXT_CONTROL;
    context.Rip = instructionPointer;
    context.Rsp = stackPointer;
    context.Rbp = framePointer;
    MakeStackTrace(&context, 0, callback);
}

void StackDumpFromExceptionContext(const CONTEXT* exceptionContext,
                                   void (*callback)(const char*))
{
    if (exceptionContext == NULL)
    {
        return;
    }

    // StackWalk64 mutates the context while unwinding. Keep the exception's
    // original register state intact for the rest of the crash report.
    CONTEXT context = *exceptionContext;
    MakeStackTrace(&context, 0, callback);
}

static void MakeStackTrace(const CONTEXT* sourceContext, unsigned int skipFrames,
                           void (*callback)(const char*))
{
    if (callback == NULL)
    {
        callback = StackDumpDefaultHandler;
    }

    if (sourceContext == NULL || !InitSymbolInfo())
    {
        callback("Call Stack unavailable (DbgHelp initialization failed).\n");
        return;
    }

    CONTEXT context = *sourceContext;
    STACKFRAME64 frame;
    InitializeStackFrame(&context, &frame);

    HANDLE thread = GetCurrentThread();
    HANDLE process = GetCurrentProcess();

    callback("Call Stack\n**********\n");

    while (skipFrames > 0)
    {
        if (!WalkOneFrame(&context, &frame, process, thread))
        {
            return;
        }
        --skipFrames;
    }

    // Bound the walk: corrupted exception contexts must not cause an
    // unbounded diagnostic loop.
    for (unsigned int frameIndex = 0; frameIndex < 64; ++frameIndex)
    {
        if (!WalkOneFrame(&context, &frame, process, thread) ||
            frame.AddrPC.Offset == 0)
        {
            break;
        }

        void* address = reinterpret_cast<void*>(
            static_cast<ULONG_PTR>(frame.AddrPC.Offset));
        WriteStackLine(address, callback);
    }
}

void GetFunctionDetails(void* pointer, char* name, char* filename,
                        unsigned int* lineNumber, DWORD64* address)
{
    if (name != NULL)
    {
        strcpy(name, "<Unknown>");
    }
    if (filename != NULL)
    {
        strcpy(filename, "<Unknown>");
    }
    if (lineNumber != NULL)
    {
        *lineNumber = 0xFFFFFFFFu;
    }
    if (address != NULL)
    {
        *address = 0xFFFFFFFFFFFFFFFFull;
    }

    if (pointer == NULL || !InitSymbolInfo())
    {
        return;
    }

    // SYMBOL_INFO contains a variable-length name, so provide aligned storage
    // large enough for the maximum symbol name.
    alignas(SYMBOL_INFO) char symbolStorage[sizeof(SYMBOL_INFO) + MAX_SYM_NAME];
    memset(symbolStorage, 0, sizeof(symbolStorage));

    PSYMBOL_INFO symbol = reinterpret_cast<PSYMBOL_INFO>(symbolStorage);
    symbol->SizeOfStruct = sizeof(SYMBOL_INFO);
    symbol->MaxNameLen = MAX_SYM_NAME;

    const DWORD64 targetAddress = reinterpret_cast<DWORD64>(pointer);
    DWORD64 displacement = 0;
    HANDLE process = GetCurrentProcess();

    if (SymFromAddr(process, targetAddress, &displacement, symbol))
    {
        if (name != NULL)
        {
            strcpy(name, symbol->Name);
            strcat(name, "();");
        }
    }

    IMAGEHLP_LINE64 line;
    memset(&line, 0, sizeof(line));
    line.SizeOfStruct = sizeof(line);
    DWORD lineDisplacement = 0;

    if (SymGetLineFromAddr64(process, targetAddress, &lineDisplacement, &line))
    {
        if (filename != NULL && line.FileName != NULL)
        {
            strcpy(filename, line.FileName);
        }
        if (lineNumber != NULL)
        {
            *lineNumber = line.LineNumber;
        }
        if (address != NULL)
        {
            *address = line.Address;
        }
    }
    else if (address != NULL)
    {
        *address = targetAddress;
    }
}

void FillStackAddresses(void** addresses, unsigned int count, unsigned int skip)
{
    if (addresses == NULL)
    {
        return;
    }

    const unsigned int requestedCount = count;
    for (unsigned int i = 0; i < requestedCount; ++i)
    {
        addresses[i] = NULL;
    }

    if (count == 0 || !InitSymbolInfo())
    {
        return;
    }

    CONTEXT context;
    memset(&context, 0, sizeof(context));
    RtlCaptureContext(&context);

    STACKFRAME64 frame;
    InitializeStackFrame(&context, &frame);

    HANDLE thread = GetCurrentThread();
    HANDLE process = GetCurrentProcess();

    while (skip > 0)
    {
        if (!WalkOneFrame(&context, &frame, process, thread))
        {
            return;
        }
        --skip;
    }

    unsigned int written = 0;
    while (written < requestedCount)
    {
        if (!WalkOneFrame(&context, &frame, process, thread) ||
            frame.AddrPC.Offset == 0)
        {
            break;
        }

        addresses[written++] = reinterpret_cast<void*>(
            static_cast<ULONG_PTR>(frame.AddrPC.Offset));
    }
}

void StackDumpFromAddresses(void** addresses, unsigned int count,
                            void (*callback)(const char*))
{
    if (callback == NULL)
    {
        callback = StackDumpDefaultHandler;
    }
    if (addresses == NULL || !InitSymbolInfo())
    {
        return;
    }

    while (count > 0 && *addresses != NULL)
    {
        WriteStackLine(*addresses, callback);
        ++addresses;
        --count;
    }
}

AsciiString g_LastErrorDump;

static void WriteStackLine(void* address, void (*callback)(const char*))
{
    if (callback == NULL)
    {
        callback = StackDumpDefaultHandler;
    }

    char line[MAX_PATH + 640];
    char functionName[512];
    char filename[MAX_PATH];
    unsigned int lineNumber = 0;
    DWORD64 symbolAddress = 0;

    GetFunctionDetails(address, functionName, filename, &lineNumber,
                       &symbolAddress);

    sprintf_s(line, sizeof(line), "  %s(%u) : %s %p",
              filename, lineNumber, functionName, address);

    if (g_LastErrorDump.isNotEmpty())
    {
        g_LastErrorDump.concat(line);
        g_LastErrorDump.concat("\n");
    }

    callback(line);
    callback("\n");
}

void DumpExceptionInfo(unsigned int /*unused*/, EXCEPTION_POINTERS* exceptionInfo)
{
    DEBUG_LOG(("\n********** EXCEPTION DUMP ****************\n"));
    g_LastErrorDump.clear();

    if (exceptionInfo == NULL || exceptionInfo->ExceptionRecord == NULL ||
        exceptionInfo->ContextRecord == NULL)
    {
        DEBUG_LOG(("Exception information is unavailable.\n"));
        return;
    }

    static const DWORD exceptionCodes[] = {
        EXCEPTION_ACCESS_VIOLATION,
        EXCEPTION_ARRAY_BOUNDS_EXCEEDED,
        EXCEPTION_BREAKPOINT,
        EXCEPTION_DATATYPE_MISALIGNMENT,
        EXCEPTION_FLT_DENORMAL_OPERAND,
        EXCEPTION_FLT_DIVIDE_BY_ZERO,
        EXCEPTION_FLT_INEXACT_RESULT,
        EXCEPTION_FLT_INVALID_OPERATION,
        EXCEPTION_FLT_OVERFLOW,
        EXCEPTION_FLT_STACK_CHECK,
        EXCEPTION_FLT_UNDERFLOW,
        EXCEPTION_ILLEGAL_INSTRUCTION,
        EXCEPTION_IN_PAGE_ERROR,
        EXCEPTION_INT_DIVIDE_BY_ZERO,
        EXCEPTION_INT_OVERFLOW,
        EXCEPTION_INVALID_DISPOSITION,
        EXCEPTION_NONCONTINUABLE_EXCEPTION,
        EXCEPTION_PRIV_INSTRUCTION,
        EXCEPTION_SINGLE_STEP,
        EXCEPTION_STACK_OVERFLOW
    };

    static const char* const exceptionDescriptions[] = {
        "The thread tried to read from or write to a virtual address without the required access.",
        "The thread accessed an out-of-range array element and the hardware supports bounds checking.",
        "A breakpoint was encountered.",
        "The thread accessed data that was misaligned for the hardware.",
        "A floating-point operand was denormal.",
        "A floating-point divide by zero occurred.",
        "A floating-point result could not be represented exactly.",
        "An invalid floating-point operation was attempted.",
        "A floating-point operation overflowed.",
        "The floating-point stack overflowed or underflowed.",
        "A floating-point operation underflowed.",
        "The thread tried to execute an invalid instruction.",
        "The thread accessed a page that could not be loaded.",
        "An integer divide by zero occurred.",
        "An integer operation overflowed.",
        "An exception handler returned an invalid disposition.",
        "Execution continued after a noncontinuable exception.",
        "The thread tried to execute a privileged instruction.",
        "A trace or single-step exception occurred.",
        "The thread exhausted its stack."
    };

    EXCEPTION_RECORD* record = exceptionInfo->ExceptionRecord;
    CONTEXT* context = exceptionInfo->ContextRecord;
    AsciiString message;

#define DOUBLE_DEBUG(x) { message.format x; g_LastErrorDump.concat(message); DEBUG_LOG(x); }

    bool foundDescription = false;
    for (unsigned int i = 0;
         i < sizeof(exceptionCodes) / sizeof(exceptionCodes[0]); ++i)
    {
        if (exceptionCodes[i] == record->ExceptionCode)
        {
            DOUBLE_DEBUG(("Exception 0x%08X: %s\n",
                          record->ExceptionCode, exceptionDescriptions[i]));
            foundDescription = true;
            break;
        }
    }

    if (!foundDescription)
    {
        DOUBLE_DEBUG(("Unknown exception code: 0x%08X\n",
                      record->ExceptionCode));
    }

    if (record->ExceptionCode == EXCEPTION_ACCESS_VIOLATION &&
        record->NumberParameters >= 2)
    {
        const ULONG_PTR operation = record->ExceptionInformation[0];
        const ULONG_PTR faultAddress = record->ExceptionInformation[1];
        DOUBLE_DEBUG(("Access violation: address %p was %s.\n",
                      reinterpret_cast<void*>(faultAddress),
                      operation == 0 ? "read" :
                      (operation == 1 ? "written" : "executed")));
    }

    const ULONG_PTR winMainAddress = reinterpret_cast<ULONG_PTR>(WinMain);
    DOUBLE_DEBUG(("WinMain at %p\n",
                  reinterpret_cast<void*>(winMainAddress)));

    DOUBLE_DEBUG(("\nStack Dump:\n"));
    StackDumpFromExceptionContext(context, StackDumpDefaultHandler);

    DOUBLE_DEBUG(("\nDetails:\n"));
    DOUBLE_DEBUG(("Register dump...\n"));

#if defined(_M_X64)
    DOUBLE_DEBUG(("RIP:%016llX\tRSP:%016llX\tRBP:%016llX\n",
                  static_cast<unsigned long long>(context->Rip),
                  static_cast<unsigned long long>(context->Rsp),
                  static_cast<unsigned long long>(context->Rbp)));
    DOUBLE_DEBUG(("RAX:%016llX\tRBX:%016llX\tRCX:%016llX\tRDX:%016llX\n",
                  static_cast<unsigned long long>(context->Rax),
                  static_cast<unsigned long long>(context->Rbx),
                  static_cast<unsigned long long>(context->Rcx),
                  static_cast<unsigned long long>(context->Rdx)));
    DOUBLE_DEBUG(("RSI:%016llX\tRDI:%016llX\tR8:%016llX\tR9:%016llX\n",
                  static_cast<unsigned long long>(context->Rsi),
                  static_cast<unsigned long long>(context->Rdi),
                  static_cast<unsigned long long>(context->R8),
                  static_cast<unsigned long long>(context->R9)));
    DOUBLE_DEBUG(("R10:%016llX\tR11:%016llX\tR12:%016llX\tR13:%016llX\n",
                  static_cast<unsigned long long>(context->R10),
                  static_cast<unsigned long long>(context->R11),
                  static_cast<unsigned long long>(context->R12),
                  static_cast<unsigned long long>(context->R13)));
    DOUBLE_DEBUG(("R14:%016llX\tR15:%016llX\tEFlags:%08X\n",
                  static_cast<unsigned long long>(context->R14),
                  static_cast<unsigned long long>(context->R15),
                  context->EFlags));
#else
    DOUBLE_DEBUG(("RIP:%016llX\tRSP:%016llX\tRBP:%016llX\n",
                  static_cast<unsigned long long>(context->Rip),
                  static_cast<unsigned long long>(context->Rsp),
                  static_cast<unsigned long long>(context->Rbp)));
    DOUBLE_DEBUG(("EFlags:%08X\n", context->EFlags));
#endif

    DOUBLE_DEBUG(("\nInstruction bytes at RIP:\n"));
    const BYTE* instruction = reinterpret_cast<const BYTE*>(
        static_cast<ULONG_PTR>(context->Rip));
    char bytes[32 * 3 + 1];
    size_t outputOffset = 0;

    for (unsigned int i = 0; i < 32; ++i)
    {
        if (IsBadReadPtr(instruction + i, 1))
        {
            outputOffset += sprintf_s(bytes + outputOffset,
                                      sizeof(bytes) - outputOffset, "?? ");
        }
        else
        {
            outputOffset += sprintf_s(bytes + outputOffset,
                                      sizeof(bytes) - outputOffset,
                                      "%02X ", instruction[i]);
        }
    }

    strcat_s(bytes, sizeof(bytes), "\n");
    DOUBLE_DEBUG(("%s", bytes));

#undef DOUBLE_DEBUG

    DEBUG_LOG(("********** END EXCEPTION DUMP ****************\n\n"));
}

#pragma pack(pop)

#endif
