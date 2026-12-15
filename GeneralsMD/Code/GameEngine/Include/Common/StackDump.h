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

#pragma once

#ifndef __STACKDUMP_H_
#define __STACKDUMP_H_

#ifndef IG_DEGBUG_STACKTRACE
#define IG_DEBUG_STACKTRACE 1
#endif

#if defined(_DEBUG) || defined(_INTERNAL) || defined(IG_DEBUG_STACKTRACE)

// Writes a stack dump. A NULL callback sends output to the debug log.
void StackDump(void (*callback)(const char*));

// Uses a 64-bit instruction, stack, and frame pointer.
void StackDumpFromContext(DWORD64 instructionPointer, DWORD64 stackPointer,
                          DWORD64 framePointer, void (*callback)(const char*));

// Unwinds the exact register context captured by an exception.
void StackDumpFromExceptionContext(const CONTEXT* exceptionContext,
                                   void (*callback)(const char*));

// Gets count addresses from the current stack.
void FillStackAddresses(void** addresses, unsigned int count, unsigned int skip = 0);

// Dumps a supplied list of stack addresses.
void StackDumpFromAddresses(void** addresses, unsigned int count,
                            void (*callback)(const char*));

void GetFunctionDetails(void* pointer, char* name, char* filename,
                        unsigned int* lineNumber, DWORD64* address);

// Dumps exception information and a 64-bit stack trace.
void DumpExceptionInfo(unsigned int unused, EXCEPTION_POINTERS* exceptionInfo);

#else

__inline void StackDump(void (*)(const char*)) {}
__inline void StackDumpFromContext(DWORD64, DWORD64, DWORD64, void (*)(const char*)) {}
__inline void StackDumpFromExceptionContext(const CONTEXT*, void (*)(const char*)) {}
__inline void FillStackAddresses(void**, unsigned int, unsigned int = 0) {}
__inline void StackDumpFromAddresses(void**, unsigned int, void (*)(const char*)) {}
__inline void GetFunctionDetails(void*, char*, char*, unsigned int*, DWORD64*) {}
__inline void DumpExceptionInfo(unsigned int, EXCEPTION_POINTERS*) {}

#endif

extern AsciiString g_LastErrorDump;

#endif // __STACKDUMP_H_
