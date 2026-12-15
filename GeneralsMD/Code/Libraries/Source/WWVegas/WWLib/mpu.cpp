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

/***********************************************************************************************
 ***              C O N F I D E N T I A L  ---  W E S T W O O D  S T U D I O S               ***
 ***********************************************************************************************
 *                                                                                             *
 *                 Project Name : Command & Conquer                                            *
 *                                                                                             *
 *                     $Archive:: /Commando/Code/wwlib/mpu.cpp                                $*
 *                                                                                             *
 *                      $Author:: Denzil_l                                                    $*
 *                                                                                             *
 *                     $Modtime:: 8/23/01 5:07p                                               $*
 *                                                                                             *
 *                    $Revision:: 4                                                           $*
 *                                                                                             *
 *---------------------------------------------------------------------------------------------*
 * Functions:                                                                                  *
 *   Get_CPU_Rate -- Fetch the rate of CPU ticks per second.                                   *
 * - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

#include	"always.h"
#include	"win.h"
#include	"mpu.h"
#include "math.h"
#include <assert.h>
#include <intrin.h>
#include <stdint.h>

typedef union {
	LARGE_INTEGER LargeInt;
	struct QuadPart {
		unsigned long LowPart;
		unsigned long HighPart;
	} QuadPart;
} QuadValue;


/***********************************************************************************************
 * Get_CPU_Rate -- Fetch the rate of CPU ticks per second.                                     *
 *                                                                                             *
 *    This routine will query the CPU to determine how many clock per second it is.            *
 *                                                                                             *
 * INPUT:   high  -- Reference to the location that will be filled with the upper 32 bits      *
 *                   of the result.                                                            *
 *                                                                                             *
 * OUTPUT:  Returns with the lower 32 bits of the result.                                      *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/20/1997 JLB : Created.                                                                 *
 *=============================================================================================*/
unsigned long Get_CPU_Rate(unsigned long & high)
{
	union {
		LARGE_INTEGER LargeInt;
		struct {
			unsigned long LowPart;
			unsigned long HighPart;
		} QuadPart;
	} value;

	if (QueryPerformanceFrequency(&value.LargeInt)) {
		high = value.QuadPart.HighPart;
		return(value.QuadPart.LowPart);
	}
	high = 0;
	return(0);
}


unsigned long Get_CPU_Clock(unsigned long & high)
{
#if defined(_M_X64) || defined(_M_IX86)
	const unsigned long long stamp = __rdtsc();
	high = static_cast<unsigned long>(stamp >> 32);
	return static_cast<unsigned long>(stamp & 0xffffffffu);
#else
	LARGE_INTEGER stamp;
	if (!QueryPerformanceCounter(&stamp)) { high = 0; return 0; }
	high = static_cast<unsigned long>(static_cast<unsigned long long>(stamp.QuadPart) >> 32);
	return static_cast<unsigned long>(stamp.QuadPart & 0xffffffffu);
#endif
}




/*
** Portable CPU timestamp and frequency helpers.
*/
static unsigned long TSC_Low = 0;
static unsigned long TSC_High = 0;

static unsigned long long ReadCpuTimestamp()
{
#if defined(_M_X64) || defined(_M_IX86)
	return __rdtsc();
#else
	return 0;
#endif
}

void RDTSC(void)
{
	const unsigned long long stamp = ReadCpuTimestamp();
	TSC_Low = static_cast<unsigned long>(stamp & 0xffffffffu);
	TSC_High = static_cast<unsigned long>(stamp >> 32);
}

int Get_RDTSC_CPU_Speed(void)
{
	LARGE_INTEGER frequency;
	LARGE_INTEGER startCounter;
	LARGE_INTEGER currentCounter;
	if (!QueryPerformanceFrequency(&frequency) || frequency.QuadPart <= 0)
		return 0;

	const unsigned long long startStamp = ReadCpuTimestamp();
	if (startStamp == 0)
		return 0;
	if (!QueryPerformanceCounter(&startCounter))
		return 0;

	const LONGLONG sampleTicks = frequency.QuadPart / 10; // 100 ms.
	if (sampleTicks <= 0)
		return 0;

	do
	{
		if (!QueryPerformanceCounter(&currentCounter))
			return 0;
	} while ((currentCounter.QuadPart - startCounter.QuadPart) < sampleTicks);

	const unsigned long long endStamp = ReadCpuTimestamp();
	if (endStamp <= startStamp)
		return 0;

	const double elapsedSeconds =
		static_cast<double>(currentCounter.QuadPart - startCounter.QuadPart) /
		static_cast<double>(frequency.QuadPart);
	if (elapsedSeconds <= 0.0)
		return 0;

	const double megahertz =
		(static_cast<double>(endStamp - startStamp) / elapsedSeconds) / 1000000.0;
	return static_cast<int>(megahertz + 0.5);
}
