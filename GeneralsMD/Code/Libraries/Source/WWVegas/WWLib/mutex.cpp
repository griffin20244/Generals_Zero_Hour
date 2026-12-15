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

#include "mutex.h"
#include "wwdebug.h"
#include <windows.h>


// ----------------------------------------------------------------------------

MutexClass::MutexClass(const char* name) : handle(NULL), locked(0)
{
	#ifdef _UNIX
		//assert(0);
	#else
		handle = CreateMutex(NULL, FALSE, name);
		WWASSERT(handle != NULL);
	#endif
}

MutexClass::~MutexClass()
{
	#ifdef _UNIX
		//assert(0);
	#else
		WWASSERT(InterlockedCompareExchange(&locked, 0, 0) == 0);
		if (handle != NULL) CloseHandle((HANDLE)handle);
	#endif
}

bool MutexClass::Lock(int time)
{
	#ifdef _UNIX
		//assert(0);
		return true;
	#else
		if (handle == NULL || (time < 0 && time != WAIT_INFINITE))
			return false;
		const DWORD timeout = (time == WAIT_INFINITE) ? INFINITE : static_cast<DWORD>(time);
		const DWORD result = WaitForSingleObject((HANDLE)handle, timeout);
		// WAIT_ABANDONED also grants ownership to this thread.
		if (result != WAIT_OBJECT_0 && result != WAIT_ABANDONED)
			return false;
		InterlockedIncrement(&locked);
		return true;
	#endif
}

void MutexClass::Unlock()
{
	#ifdef _UNIX
		//assert(0);
	#else
		WWASSERT(InterlockedCompareExchange(&locked, 0, 0) > 0);
		const BOOL released = ReleaseMutex((HANDLE)handle);
		WWASSERT(released != FALSE);
		if (released) InterlockedDecrement(&locked);
	#endif
}

// ----------------------------------------------------------------------------

MutexClass::LockClass::LockClass(MutexClass& mutex_,int time) : mutex(mutex_)
{
	failed=!mutex.Lock(time);
}

MutexClass::LockClass::~LockClass()
{
	if (!failed) mutex.Unlock();
}







// ----------------------------------------------------------------------------

CriticalSectionClass::CriticalSectionClass() : handle(NULL), locked(0)
{
	#ifdef _UNIX
		//assert(0);
	#else
		handle = new CRITICAL_SECTION;
		InitializeCriticalSection(static_cast<CRITICAL_SECTION*>(handle));
	#endif
}

CriticalSectionClass::~CriticalSectionClass()
{
	#ifdef _UNIX
		//assert(0);
	#else
		WWASSERT(InterlockedCompareExchange(&locked, 0, 0) == 0);
		DeleteCriticalSection(static_cast<CRITICAL_SECTION*>(handle));
		delete static_cast<CRITICAL_SECTION*>(handle);
	#endif
}

void CriticalSectionClass::Lock()
{
	#ifdef _UNIX
		//assert(0);
	#else
		EnterCriticalSection(static_cast<CRITICAL_SECTION*>(handle));
		InterlockedIncrement(&locked);
	#endif
}

void CriticalSectionClass::Unlock()
{
	#ifdef _UNIX
		//assert(0);
	#else
		WWASSERT(InterlockedCompareExchange(&locked, 0, 0) > 0);
		LeaveCriticalSection(static_cast<CRITICAL_SECTION*>(handle));
		InterlockedDecrement(&locked);
	#endif
}

// ----------------------------------------------------------------------------

CriticalSectionClass::LockClass::LockClass(CriticalSectionClass& critical_section) : CriticalSection(critical_section)
{
	CriticalSection.Lock();
}

CriticalSectionClass::LockClass::~LockClass()
{
	CriticalSection.Unlock();
}


