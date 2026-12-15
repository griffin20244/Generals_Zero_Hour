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
 *                     $Archive:: /G/wwlib/lcw.cpp                                            $* 
 *                                                                                             * 
 *                      $Author:: Neal_k                                                      $*
 *                                                                                             * 
 *                     $Modtime:: 10/04/99 10:25a                                             $*
 *                                                                                             * 
 *                    $Revision:: 4                                                           $*
 *                                                                                             *
 *---------------------------------------------------------------------------------------------* 
 * Functions:                                                                                  * 
 *   LCW_Comp -- Performes LCW compression on a block of data.                                 * 
 *   LCW_Uncomp -- Decompress an LCW encoded data block.                                       *
 * - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

#include	"always.h"
#include	"lcw.h"
#include <vector>
#include <cstring>
#include <cstddef>

/***************************************************************************
 * LCW_Uncomp -- Decompress an LCW encoded data block.                     *
 *                                                                         *
 * Uncompress data to the following codes in the format b = byte, w = word *
 * n = byte code pulled from compressed data.                              *
 *                                                                         *
 *   Command code, n        |Description                                   *
 * ------------------------------------------------------------------------*
 * n=0xxxyyyy,yyyyyyyy      |short copy back y bytes and run x+3 from dest *
 * n=10xxxxxx,n1,n2,...,nx+1|med length copy the next x+1 bytes from source*
 * n=11xxxxxx,w1            |med copy from dest x+3 bytes from offset w1   *
 * n=11111111,w1,w2         |long copy from dest w1 bytes from offset w2   *
 * n=11111110,w1,b1         |long run of byte b1 for w1 bytes              *
 * n=10000000               |end of data reached                           *
 *                                                                         *
 *                                                                         *
 * INPUT:                                                                  *
 *      void * source ptr                                                  *
 *      void * destination ptr                                             *
 *      unsigned long length of uncompressed data                          *
 *                                                                         *
 *                                                                         *
 * OUTPUT:                                                                 *
 *     unsigned long # of destination bytes written                        *
 *                                                                         *
 * WARNINGS:                                                               *
 *     3rd argument is dummy. It exists to provide cross-platform          *
 *      compatibility. Note therefore that this implementation does not    *
 *      check for corrupt source data by testing the uncompressed length.  *
 *                                                                         *
 * HISTORY:                                                                *
 *    03/20/1995 IML : Created.                                            *
 *=========================================================================*/
int LCW_Uncomp(void const * source, void * dest, unsigned long )
{
	unsigned char * source_ptr, * dest_ptr, * copy_ptr;
	unsigned char op_code, data;
	unsigned count;
	unsigned * word_dest_ptr;
	unsigned word_data;

	/* Copy the source and destination ptrs. */
	source_ptr = (unsigned char*) source;
	dest_ptr   = (unsigned char*) dest;

	for (;;) {

		/* Read in the operation code. */
		op_code = *source_ptr++;

		if (!(op_code & 0x80)) {

			/* Do a short copy from destination. */
			count = (op_code >> 4) + 3;
			copy_ptr = dest_ptr - ((unsigned) *source_ptr++ + (((unsigned) op_code & 0x0f) << 8));

			while (count--) *dest_ptr++ = *copy_ptr++;

		} else {

			if (!(op_code & 0x40)) {

				if (op_code == 0x80) {

					/* Return # of destination bytes written. */
					return ((unsigned long) (dest_ptr - (unsigned char*) dest));

				} else {

					/* Do a medium copy from source. */
					count = op_code & 0x3f;

					while (count--) *dest_ptr++ = *source_ptr++;
				}

			} else {

				if (op_code == 0xfe) {

					/* Do a long run. */
					count = *source_ptr + ((unsigned) *(source_ptr + 1) << 8);
					word_data = data = *(source_ptr + 2);
					word_data  = (word_data << 24) + (word_data << 16) + (word_data << 8) + word_data;
					source_ptr += 3;

					copy_ptr = dest_ptr + 4 - ((unsigned) dest_ptr & 0x3);
					count -= (copy_ptr - dest_ptr);
					while (dest_ptr < copy_ptr) *dest_ptr++ = data;

					word_dest_ptr = (unsigned*) dest_ptr;

					dest_ptr += (count & 0xfffffffc);

					while (word_dest_ptr < (unsigned*) dest_ptr) {
						*word_dest_ptr		= word_data;
						*(word_dest_ptr + 1) = word_data;
						word_dest_ptr += 2;
					}

					copy_ptr = dest_ptr + (count & 0x3);
					while (dest_ptr < copy_ptr) *dest_ptr++ = data;

				} else {

					if (op_code == 0xff) {

						/* Do a long copy from destination. */
						count = *source_ptr + ((unsigned) *(source_ptr + 1) << 8);
						copy_ptr = (unsigned char*) dest + *(source_ptr + 2) + ((unsigned) *(source_ptr + 3) << 8);
						source_ptr += 4;

						while (count--) *dest_ptr++ = *copy_ptr++;

					} else {

						/* Do a medium copy from destination. */
						count = (op_code & 0x3f) + 3;
						copy_ptr = (unsigned char*) dest + *source_ptr + ((unsigned) *(source_ptr + 1) << 8);
						source_ptr += 2;

						while (count--) *dest_ptr++ = *copy_ptr++;
					}
				}
			}
		}
	}
}


/*
 * Portable LCW encoder. It emits the original Westwood LCW command stream.
 */
#if !defined(_MSC_VER)
extern "C"
#endif
int LCW_Comp(void const * source, void * dest, int datasize)
{
	if (datasize < 0 || dest == NULL || (source == NULL && datasize != 0))
		return 0;

	const unsigned char *input = static_cast<const unsigned char *>(source);
	unsigned char *output = static_cast<unsigned char *>(dest);
	std::vector<int> hashHead(1u << 16, -1);
	std::vector<int> previous(static_cast<size_t>(datasize), -1);
	int outputSize = 0;
	int literalStart = 0;
	int literalCount = 0;

	const auto hashAt = [input, datasize](int position) -> unsigned
	{
		if (position + 2 >= datasize)
			return 0;
		const unsigned value = (static_cast<unsigned>(input[position]) << 16) |
			(static_cast<unsigned>(input[position + 1]) << 8) |
			static_cast<unsigned>(input[position + 2]);
		return ((value * 2654435761u) >> 16) & 0xffffu;
	};

	const auto insertPosition = [&](int position)
	{
		if (position + 2 >= datasize)
			return;
		const unsigned hash = hashAt(position);
		previous[static_cast<size_t>(position)] = hashHead[hash];
		hashHead[hash] = position;
	};

	const auto flushLiterals = [&]()
	{
		if (literalCount == 0)
			return;
		output[outputSize++] = static_cast<unsigned char>(0x80u | literalCount);
		memcpy(output + outputSize, input + literalStart, static_cast<size_t>(literalCount));
		outputSize += literalCount;
		literalCount = 0;
	};

	int position = 0;
	while (position < datasize)
	{
		int repeated = 1;
		while (position + repeated < datasize &&
			input[position + repeated] == input[position] && repeated < 65535)
			++repeated;

		if (repeated >= 4)
		{
			flushLiterals();
			output[outputSize++] = 0xFE;
			output[outputSize++] = static_cast<unsigned char>(repeated & 0xff);
			output[outputSize++] = static_cast<unsigned char>((repeated >> 8) & 0xff);
			output[outputSize++] = input[position];

			for (int index = 0; index < repeated; ++index)
				insertPosition(position + index);
			position += repeated;
			continue;
		}

		int bestPosition = -1;
		int bestLength = 0;
		if (position + 2 < datasize)
		{
			const unsigned hash = hashAt(position);
			int candidate = hashHead[hash];
			int probes = 0;
			const int maximumLength = (datasize - position < 65535) ? datasize - position : 65535;

			while (candidate >= 0 && position - candidate <= 65535 && probes++ < 128)
			{
				const int candidateLimit = candidate > 65535
					? ((maximumLength < 10) ? maximumLength : 10)
					: maximumLength;
				int length = 0;
				while (length < candidateLimit &&
					input[candidate + length] == input[position + length])
					++length;

				if (length > bestLength)
				{
					bestLength = length;
					bestPosition = candidate;
					if (bestLength == maximumLength)
						break;
				}

				candidate = previous[static_cast<size_t>(candidate)];
			}
		}

		if (bestLength >= 3 && bestPosition >= 0)
		{
			flushLiterals();
			const int distance = position - bestPosition;
			if (bestLength <= 10 && distance <= 4095)
			{
				const unsigned token = (static_cast<unsigned>(bestLength - 3) << 4) |
					(static_cast<unsigned>(distance) >> 8);
				output[outputSize++] = static_cast<unsigned char>(token);
				output[outputSize++] = static_cast<unsigned char>(distance & 0xff);
			}
			else if (bestPosition <= 65535 && bestLength <= 64)
			{
				output[outputSize++] = static_cast<unsigned char>(0xC0u | (bestLength - 3));
				output[outputSize++] = static_cast<unsigned char>(bestPosition & 0xff);
				output[outputSize++] = static_cast<unsigned char>((bestPosition >> 8) & 0xff);
			}
			else if (bestPosition <= 65535)
			{
				output[outputSize++] = 0xFF;
				output[outputSize++] = static_cast<unsigned char>(bestLength & 0xff);
				output[outputSize++] = static_cast<unsigned char>((bestLength >> 8) & 0xff);
				output[outputSize++] = static_cast<unsigned char>(bestPosition & 0xff);
				output[outputSize++] = static_cast<unsigned char>((bestPosition >> 8) & 0xff);
			}
			else
			{
				if (literalCount == 0)
					literalStart = position;
				++literalCount;
				insertPosition(position);
				++position;
				if (literalCount == 63)
					flushLiterals();
				continue;
			}

			for (int index = 0; index < bestLength; ++index)
				insertPosition(position + index);
			position += bestLength;
			continue;
		}

		if (literalCount == 0)
			literalStart = position;
		++literalCount;
		insertPosition(position);
		++position;
		if (literalCount == 63)
			flushLiterals();
	}

	flushLiterals();
	output[outputSize++] = 0x80;
	return outputSize;
}




