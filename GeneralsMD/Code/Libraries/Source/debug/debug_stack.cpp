/*
**	Command & Conquer Generals Zero Hour(tm)
**	Copyright 2025 Electronic Arts Inc.
**
**	This program is free software: you can redistribute it and/or modify
**	it under the terms of the GNU General Public License as published by
**	the Free Software Foundation, either version 3 of the License, or
**	(at your option) any later version.
**
**	This program is distributed in the hope that it will be useful,
**	but WITHOUT ANY WARRANTY; without even the implied warranty of
**	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
**	GNU General Public License for more details.
**
**	You should have received a copy of the GNU General Public License
**	along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

/////////////////////////////////////////////////////////////////////////EA-V1
// $File: //depot/GeneralsMD/Staging/code/Libraries/Source/debug/debug_stack.cpp $
// $Author: KMorness $
// $Revision: #2 $
// $DateTime: 2005/01/19 15:02:33 $
//
// ©2003 Electronic Arts
//
// Stack walker
//////////////////////////////////////////////////////////////////////////////
#include "_pch.h"
#include "dbghelp.h"

// The Windows SDK maps StackWalk to StackWalk64 in x64 builds.  This
// project has its own DebugStackwalk::StackWalk member, so remove that
// compatibility macro after importing the DbgHelp declarations.
#ifdef StackWalk
#undef StackWalk
#endif

#include <cstdio>

// Definitions to allow run-time linking to the dbghelp.dll functions.

#define DBGHELP(name,ret,par) typedef ret (WINAPI *name##Type) par;
#include "debug_stack.inl"
#undef DBGHELP

#define DBGHELP(name,ret,par) name##Type _##name;
static union 
{
  struct  
  {
#include "debug_stack.inl"
  };
  ULONG_PTR funcPtr[9];
} gDbg;
#undef DBGHELP

#define DBGHELP(name,ret,par) #name,
static char const *DebughelpFunctionNames[] =
{
#include "debug_stack.inl"
	NULL
};
#undef DBGHELP

// local dbghelp.dll module handle
static HMODULE g_dbghelp;

// local flag that is true if we're using an old dbghelp.dll version
static bool g_oldDbghelp;

static void InitDbghelp(void)
{
  // already called?
  if (g_dbghelp)
    return;

	// firstly check for dbghelp.dll in the EXE directory
	char dbgHelpPath[256];
	if (GetModuleFileName(NULL,dbgHelpPath,sizeof(dbgHelpPath)))
	{
		char *slash=strrchr(dbgHelpPath,'\\');
		if (slash)
		{
			strcpy(slash+1,"DBGHELP.DLL");
			g_dbghelp=::LoadLibrary(dbgHelpPath);
		}
	}
	if (!g_dbghelp)
		// load any version we can
		g_dbghelp=::LoadLibrary("DBGHELP.DLL");
  
  if (!g_dbghelp)
    return;

  // Get function addresses
  ULONG_PTR *funcptr=gDbg.funcPtr;
  for (unsigned k=0;DebughelpFunctionNames[k];++k,++funcptr)
  {
    *funcptr=reinterpret_cast<ULONG_PTR>(GetProcAddress(g_dbghelp,DebughelpFunctionNames[k]));
    if (!*funcptr)
      break;
  }
  if (DebughelpFunctionNames[k])
  {
    // not all functions found -> clear them all
    while (funcptr!=gDbg.funcPtr)
      *--funcptr=NULL;
  }
  else
  {
    // Set options
    gDbg._SymSetOptions(gDbg._SymGetOptions()|SYMOPT_DEFERRED_LOADS|SYMOPT_LOAD_LINES);

    // Init module
    gDbg._SymInitialize(GetCurrentProcess(),NULL,TRUE);

    // Check: are we using a newer version of dbghelp.dll?
    // (older versions have some serious issues.. err... bugs)
    if (!GetProcAddress(g_dbghelp,"SymEnumSymbolsForAddr"))
      g_oldDbghelp=true;
  }
}

//////////////////////////////////////////////////////////////////////////////

DebugStackwalk::Signature::Signature(const Signature &src)
{
  *this=src;
}

DebugStackwalk::Signature& DebugStackwalk::Signature::operator=(const Signature& src)
{
  if (&src!=this)
  {
    m_numAddr=src.m_numAddr;
    memcpy(m_addr,src.m_addr,m_numAddr*sizeof(*m_addr));
  }
  return *this;
}

ULONG_PTR DebugStackwalk::Signature::GetAddress(int n) const
{
	DFAIL_IF_MSG(n < 0 || n >= MAX_ADDR, n << "/" << MAX_ADDR) return 0;
	return m_addr[n];
}

void DebugStackwalk::Signature::GetSymbol(ULONG_PTR addr, char *buf, unsigned bufSize)
{
	DFAIL_IF(!buf) return;
	DFAIL_IF(bufSize < 64 || bufSize >= 0x80000000) return;

	InitDbghelp();
#if defined(_WIN64)
	if (!gDbg._SymGetModuleBase64 || !gDbg._SymGetSymFromAddr64 || !gDbg._SymGetLineFromAddr64)
	{
		std::snprintf(buf, bufSize, "%016llx (symbols unavailable)", static_cast<unsigned long long>(addr));
		return;
	}
#else
	if (!gDbg._SymGetModuleBase || !gDbg._SymGetSymFromAddr || !gDbg._SymGetLineFromAddr)
	{
		_snprintf_s(buf, bufSize, _TRUNCATE, "%08x (symbols unavailable)", static_cast<unsigned>(addr));
		return;
	}
#endif
	char *bufEnd = buf + bufSize;
	*buf = 0;
#if defined(_WIN64)
	const DWORD64 address64 = static_cast<DWORD64>(addr);
	buf += wsprintfA(buf, "%08lx%08lx",
		static_cast<DWORD>(address64 >> 32), static_cast<DWORD>(address64 & 0xffffffffu));
	const DWORD64 modBase = gDbg._SymGetModuleBase64(GetCurrentProcess(), static_cast<DWORD64>(addr));
	if (!modBase)
	{
		strcpy(buf, " (unknown module)");
		return;
	}
	if (IsBadReadPtr(reinterpret_cast<void *>(addr), sizeof(void *)) ||
		IsBadCodePtr(reinterpret_cast<FARPROC>(addr)))
	{
		strcpy(buf, " (invalid code addr)");
		return;
	}

	char symbolBuffer[512];
	GetModuleFileNameA(reinterpret_cast<HMODULE>(static_cast<ULONG_PTR>(modBase)), symbolBuffer, sizeof(symbolBuffer));
	char *moduleName = strrchr(symbolBuffer, '\\');
	moduleName = moduleName ? moduleName + 1 : symbolBuffer;
	*buf++ = ' ';
	strcpy(buf, moduleName);
	buf += strlen(buf);
	if (bufEnd - buf < 32)
		return;
	const DWORD64 relativeAddress = address64 - modBase;
	buf += wsprintfA(buf, "+0x%08lx%08lx",
		static_cast<DWORD>(relativeAddress >> 32), static_cast<DWORD>(relativeAddress & 0xffffffffu));

	PIMAGEHLP_SYMBOL64 symbol = reinterpret_cast<PIMAGEHLP_SYMBOL64>(symbolBuffer);
	memset(symbol, 0, sizeof(symbolBuffer));
	symbol->SizeOfStruct = sizeof(IMAGEHLP_SYMBOL64);
	symbol->MaxNameLength = sizeof(symbolBuffer) - sizeof(IMAGEHLP_SYMBOL64);
	DWORD64 displacement = 0;
	if (!gDbg._SymGetSymFromAddr64(GetCurrentProcess(), static_cast<DWORD64>(addr), &displacement, symbol))
		return;
	if (static_cast<size_t>(bufEnd - buf) < strlen(symbol->Name) + 24)
		return;
	buf += wsprintfA(buf, ", %s+0x%llx", symbol->Name, static_cast<unsigned long long>(displacement));

	IMAGEHLP_LINE64 line;
	memset(&line, 0, sizeof(line));
	line.SizeOfStruct = sizeof(line);
	displacement = 0;
	if (!gDbg._SymGetLineFromAddr64(GetCurrentProcess(), static_cast<DWORD64>(addr), &displacement, &line))
		return;
	char *fileName = strrchr(line.FileName, '\\');
	fileName = fileName ? fileName + 1 : line.FileName;
	if (static_cast<size_t>(bufEnd - buf) < strlen(fileName) + 24)
		return;
	buf += wsprintfA(buf, ", %s:%lu+0x%llx", fileName, line.LineNumber, static_cast<unsigned long long>(displacement));
#else
	buf += wsprintfA(buf, "%08x", static_cast<unsigned>(addr));
	unsigned modBase = gDbg._SymGetModuleBase(GetCurrentProcess(), static_cast<DWORD>(addr));
	if (!modBase)
	{
		strcpy(buf, " (unknown module)");
		return;
	}
	if (IsBadReadPtr(reinterpret_cast<void *>(addr), 4) || IsBadCodePtr(reinterpret_cast<FARPROC>(addr)))
	{
		strcpy(buf, " (invalid code addr)");
		return;
	}

	char symbolBuffer[512];
	GetModuleFileNameA(reinterpret_cast<HMODULE>(modBase), symbolBuffer, sizeof(symbolBuffer));
	char *moduleName = strrchr(symbolBuffer, '\\');
	moduleName = moduleName ? moduleName + 1 : symbolBuffer;
	*buf++ = ' ';
	strcpy(buf, moduleName);
	buf += strlen(buf);
	if (bufEnd - buf < 32)
		return;
	buf += wsprintfA(buf, "+0x%x", static_cast<unsigned>(addr - modBase));

	PIMAGEHLP_SYMBOL symbol = reinterpret_cast<PIMAGEHLP_SYMBOL>(symbolBuffer);
	memset(symbol, 0, sizeof(symbolBuffer));
	symbol->SizeOfStruct = sizeof(IMAGEHLP_SYMBOL);
	symbol->MaxNameLength = sizeof(symbolBuffer) - sizeof(IMAGEHLP_SYMBOL);
	DWORD displacement = 0;
	if (!gDbg._SymGetSymFromAddr(GetCurrentProcess(), static_cast<DWORD>(addr), &displacement, symbol))
		return;
	if (static_cast<size_t>(bufEnd - buf) < strlen(symbol->Name) + 16)
		return;
	buf += wsprintfA(buf, ", %s+0x%x", symbol->Name, displacement);

	IMAGEHLP_LINE line;
	memset(&line, 0, sizeof(line));
	line.SizeOfStruct = sizeof(line);
	if (!gDbg._SymGetLineFromAddr(GetCurrentProcess(), static_cast<DWORD>(addr), &displacement, &line))
		return;
	char *fileName = strrchr(line.FileName, '\\');
	fileName = fileName ? fileName + 1 : line.FileName;
	if (static_cast<size_t>(bufEnd - buf) < strlen(fileName) + 16)
		return;
	buf += wsprintfA(buf, ", %s:%lu+0x%x", fileName, line.LineNumber, displacement);
#endif
}

void DebugStackwalk::Signature::GetSymbol(ULONG_PTR addr,
                                          char *bufMod, unsigned sizeMod, ULONG_PTR *relMod,
                                          char *bufSym, unsigned sizeSym, unsigned *relSym,
                                          char *bufFile, unsigned sizeFile, unsigned *linePtr, unsigned *relLine)
{
	InitDbghelp();
	if (bufMod) *bufMod = 0;
	if (relMod) *relMod = 0;
	if (bufSym) *bufSym = 0;
	if (relSym) *relSym = 0;
	if (bufFile) *bufFile = 0;
	if (linePtr) *linePtr = 0;
	if (relLine) *relLine = 0;

#if defined(_WIN64)
	if (!gDbg._SymGetModuleBase64 || (bufSym && !gDbg._SymGetSymFromAddr64) ||
		(bufFile && !gDbg._SymGetLineFromAddr64))
	{
		if (bufMod && sizeMod >= 16) strcpy(bufMod, "(symbols unavailable)");
		if (bufSym && sizeSym >= 16) strcpy(bufSym, "(unknown)");
		if (bufFile && sizeFile >= 16) strcpy(bufFile, "(unknown)");
		return;
	}
#else
	if (!gDbg._SymGetModuleBase || (bufSym && !gDbg._SymGetSymFromAddr) ||
		(bufFile && !gDbg._SymGetLineFromAddr))
	{
		if (bufMod && sizeMod >= 16) strcpy(bufMod, "(symbols unavailable)");
		if (bufSym && sizeSym >= 16) strcpy(bufSym, "(unknown)");
		if (bufFile && sizeFile >= 16) strcpy(bufFile, "(unknown)");
		return;
	}
#endif

	DFAIL_IF(bufMod && sizeMod < 16) return;
	DFAIL_IF(bufSym && sizeSym < 16) return;
	DFAIL_IF(bufFile && sizeFile < 16) return;

#if defined(_WIN64)
	const DWORD64 moduleBase = gDbg._SymGetModuleBase64(GetCurrentProcess(), static_cast<DWORD64>(addr));
	if (!moduleBase)
	{
		if (bufMod) strcpy(bufMod, "(unknown mod)");
		if (bufSym) strcpy(bufSym, "(unknown)");
		return;
	}
	if (IsBadReadPtr(reinterpret_cast<void *>(addr), sizeof(void *)) ||
		IsBadCodePtr(reinterpret_cast<FARPROC>(addr)))
	{
		if (bufMod) strcpy(bufMod, "(invalid code addr)");
		if (bufSym) strcpy(bufSym, "(unknown)");
		return;
	}
	char symbolBuffer[512];
	if (bufMod)
	{
		GetModuleFileNameA(reinterpret_cast<HMODULE>(static_cast<ULONG_PTR>(moduleBase)), symbolBuffer, sizeof(symbolBuffer));
		char *moduleName = strrchr(symbolBuffer, '\\');
		moduleName = moduleName ? moduleName + 1 : symbolBuffer;
		strncpy(bufMod, moduleName, sizeMod);
		bufMod[sizeMod - 1] = 0;
	}
	if (relMod) *relMod = static_cast<ULONG_PTR>(addr - moduleBase);

	if (bufSym)
	{
		PIMAGEHLP_SYMBOL64 symbol = reinterpret_cast<PIMAGEHLP_SYMBOL64>(symbolBuffer);
		memset(symbol, 0, sizeof(symbolBuffer));
		symbol->SizeOfStruct = sizeof(IMAGEHLP_SYMBOL64);
		symbol->MaxNameLength = sizeof(symbolBuffer) - sizeof(IMAGEHLP_SYMBOL64);
		DWORD64 displacement = 0;
		if (gDbg._SymGetSymFromAddr64(GetCurrentProcess(), static_cast<DWORD64>(addr), &displacement, symbol))
		{
			strncpy(bufSym, symbol->Name, sizeSym);
			bufSym[sizeSym - 1] = 0;
			if (relSym) *relSym = static_cast<unsigned>(displacement);
		}
		else strcpy(bufSym, "(unknown)");
	}

	if (bufFile)
	{
		IMAGEHLP_LINE64 line;
		memset(&line, 0, sizeof(line));
		line.SizeOfStruct = sizeof(line);
		DWORD64 displacement = 0;
		if (!gDbg._SymGetLineFromAddr64(GetCurrentProcess(), static_cast<DWORD64>(addr), &displacement, &line))
			strcpy(bufFile, "(unknown)");
		else
		{
			char *fileName = strrchr(line.FileName, '\\');
			fileName = fileName ? fileName + 1 : line.FileName;
			strncpy(bufFile, fileName, sizeFile);
			bufFile[sizeFile - 1] = 0;
			if (linePtr) *linePtr = line.LineNumber;
			if (relLine) *relLine = static_cast<unsigned>(displacement);
		}
	}
#else
	const DWORD moduleBase = gDbg._SymGetModuleBase(GetCurrentProcess(), static_cast<DWORD>(addr));
	if (!moduleBase)
	{
		if (bufMod) strcpy(bufMod, "(unknown mod)");
		if (bufSym) strcpy(bufSym, "(unknown)");
		return;
	}
	if (IsBadReadPtr(reinterpret_cast<void *>(addr), 4) || IsBadCodePtr(reinterpret_cast<FARPROC>(addr)))
	{
		if (bufMod) strcpy(bufMod, "(inv code addr)");
		if (bufSym) strcpy(bufSym, "(unknown)");
		return;
	}
	char symbolBuffer[512];
	if (bufMod)
	{
		GetModuleFileNameA(reinterpret_cast<HMODULE>(moduleBase), symbolBuffer, sizeof(symbolBuffer));
		char *moduleName = strrchr(symbolBuffer, '\\');
		moduleName = moduleName ? moduleName + 1 : symbolBuffer;
		strncpy(bufMod, moduleName, sizeMod);
		bufMod[sizeMod - 1] = 0;
	}
	if (relMod) *relMod = static_cast<ULONG_PTR>(addr - moduleBase);
	if (bufSym)
	{
		PIMAGEHLP_SYMBOL symbol = reinterpret_cast<PIMAGEHLP_SYMBOL>(symbolBuffer);
		memset(symbol, 0, sizeof(symbolBuffer));
		symbol->SizeOfStruct = sizeof(IMAGEHLP_SYMBOL);
		symbol->MaxNameLength = sizeof(symbolBuffer) - sizeof(IMAGEHLP_SYMBOL);
		DWORD displacement = 0;
		if (gDbg._SymGetSymFromAddr(GetCurrentProcess(), static_cast<DWORD>(addr), &displacement, symbol))
		{
			strncpy(bufSym, symbol->Name, sizeSym);
			bufSym[sizeSym - 1] = 0;
			if (relSym) *relSym = displacement;
		}
		else strcpy(bufSym, "(unknown)");
	}
	if (bufFile)
	{
		IMAGEHLP_LINE line;
		memset(&line, 0, sizeof(line));
		line.SizeOfStruct = sizeof(line);
		DWORD displacement = 0;
		if (!gDbg._SymGetLineFromAddr(GetCurrentProcess(), static_cast<DWORD>(addr), &displacement, &line))
			strcpy(bufFile, "(unknown)");
		else
		{
			char *fileName = strrchr(line.FileName, '\\');
			fileName = fileName ? fileName + 1 : line.FileName;
			strncpy(bufFile, fileName, sizeFile);
			bufFile[sizeFile - 1] = 0;
			if (linePtr) *linePtr = line.LineNumber;
			if (relLine) *relLine = displacement;
		}
	}
#endif
}

Debug& operator<<(Debug &dbg, const DebugStackwalk::Signature &sig)
{
  dbg << sig.Size() << " addresses:\n";

  for (unsigned k=0;k<sig.Size();k++)
  {
    char buf[512];
    sig.GetSymbol(sig.GetAddress(k),buf,sizeof(buf));
    dbg << buf << "\n";
  }

  return dbg;
}

//////////////////////////////////////////////////////////////////////////////

DebugStackwalk::DebugStackwalk(void)
{
  // it doesn't harm to do this here
  InitDbghelp();
}

DebugStackwalk::~DebugStackwalk()
{
}

void *DebugStackwalk::GetDbghelpHandle(void)
{
  return g_dbghelp;
}

bool DebugStackwalk::IsOldDbghelp(void)
{
  return g_oldDbghelp;
}

int DebugStackwalk::StackWalk(Signature &sig, struct _CONTEXT *ctx)
{
	InitDbghelp();
	sig.m_numAddr = 0;
#if defined(_WIN64)
	if (!gDbg._StackWalk64 || !gDbg._SymFunctionTableAccess64 || !gDbg._SymGetModuleBase64)
		return 0;

	CONTEXT currentContext;
	if (ctx)
		currentContext = *ctx;
	else
	{
		memset(&currentContext, 0, sizeof(currentContext));
		RtlCaptureContext(&currentContext);
	}

	STACKFRAME64 stackFrame;
	memset(&stackFrame, 0, sizeof(stackFrame));
	stackFrame.AddrPC.Offset = currentContext.Rip;
	stackFrame.AddrStack.Offset = currentContext.Rsp;
	stackFrame.AddrFrame.Offset = currentContext.Rbp;
	stackFrame.AddrPC.Mode = AddrModeFlat;
	stackFrame.AddrStack.Mode = AddrModeFlat;
	stackFrame.AddrFrame.Mode = AddrModeFlat;

	bool skipFirst = (ctx == NULL);
	while (sig.m_numAddr < Signature::MAX_ADDR &&
		gDbg._StackWalk64(IMAGE_FILE_MACHINE_AMD64, GetCurrentProcess(), GetCurrentThread(),
			&stackFrame, &currentContext, NULL, gDbg._SymFunctionTableAccess64,
			gDbg._SymGetModuleBase64, NULL))
	{
		if (skipFirst)
			skipFirst = false;
		else
			sig.m_addr[sig.m_numAddr++] = static_cast<ULONG_PTR>(stackFrame.AddrPC.Offset);
	}
	return static_cast<int>(sig.m_numAddr);
#else
	if (!gDbg._StackWalk)
		return 0;

	STACKFRAME stackFrame;
	memset(&stackFrame, 0, sizeof(stackFrame));
	stackFrame.AddrPC.Mode = AddrModeFlat;
	stackFrame.AddrStack.Mode = AddrModeFlat;
	stackFrame.AddrFrame.Mode = AddrModeFlat;

	CONTEXT currentContext;
	if (ctx)
		currentContext = *ctx;
	else
	{
		memset(&currentContext, 0, sizeof(currentContext));
		RtlCaptureContext(&currentContext);
	}
	stackFrame.AddrPC.Offset = currentContext.Eip;
	stackFrame.AddrStack.Offset = currentContext.Esp;
	stackFrame.AddrFrame.Offset = currentContext.Ebp;

	bool skipFirst = (ctx == NULL);
	while (sig.m_numAddr < Signature::MAX_ADDR &&
		gDbg._StackWalk(IMAGE_FILE_MACHINE_I386, GetCurrentProcess(), GetCurrentThread(),
			&stackFrame, &currentContext, NULL, gDbg._SymFunctionTableAccess,
			gDbg._SymGetModuleBase, NULL))
	{
		if (skipFirst)
			skipFirst = false;
		else
			sig.m_addr[sig.m_numAddr++] = static_cast<ULONG_PTR>(stackFrame.AddrPC.Offset);
	}
	return static_cast<int>(sig.m_numAddr);
#endif
}
