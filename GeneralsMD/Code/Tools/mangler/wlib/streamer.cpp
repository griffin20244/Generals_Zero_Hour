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

#include "streamer.h"

#ifdef _WIN32
#include <windows.h>
#endif

Streamer::Streamer()
    : std::streambuf(),
      m_buffer(nullptr),
      Output_Device(nullptr)
{
}

Streamer::~Streamer()
{
    // Do not call sync here: the original Win32 implementation documented
    // crashes during destruction when flushing the output device.
    delete[] m_buffer;
}

int Streamer::setOutputDevice(OutputDevice *device)
{
    Output_Device = device;
    return 0;
}

// Put n characters from the string into the output buffer.
std::streamsize Streamer::xsputn(const char *buf, std::streamsize size)
{
    if (size <= 0) {
        return 0;
    }

    for (std::streamsize i = 0; i < size; ++i) {
        const int_type ch = traits_type::to_int_type(buf[i]);
        if (buf[i] == '\n') {
            if (traits_type::eq_int_type(overflow(ch), traits_type::eof())) {
                return i;
            }
        } else if (traits_type::eq_int_type(sputc(buf[i]), traits_type::eof())) {
            return i;
        }
    }

    return size;
}

// Flush the buffer and make more room if needed.
Streamer::int_type Streamer::overflow(int_type ch)
{
    if (traits_type::eq_int_type(ch, traits_type::eof())) {
        return sync() == 0 ? traits_type::not_eof(ch) : traits_type::eof();
    }

    if (pbase() == nullptr && doallocate() == 0) {
        return traits_type::eof();
    }

    if (pptr() >= epptr() && sync() != 0) {
        return traits_type::eof();
    }

    const char value = traits_type::to_char_type(ch);
    if (traits_type::eq_int_type(sputc(value), traits_type::eof())) {
        return traits_type::eof();
    }

    if (value == '\n' || pptr() >= epptr()) {
        if (sync() != 0) {
            return traits_type::eof();
        }
    }

    return ch;
}

// This is a write-only stream; reads are not supported.
Streamer::int_type Streamer::underflow()
{
    return traits_type::eof();
}

int Streamer::doallocate()
{
    if (m_buffer != nullptr) {
        return 0;
    }

    // Keep the legacy two-region allocation layout. Only the put area is
    // used by this write-only stream.
    m_buffer = new char[2 * STREAMER_BUFSIZ];
    memset(m_buffer, 0, 2 * STREAMER_BUFSIZ);
    setp(m_buffer + STREAMER_BUFSIZ, m_buffer + 2 * STREAMER_BUFSIZ);
    return 1;
}

int Streamer::sync()
{
    if (pbase() == nullptr || pptr() <= pbase()) {
        return 0;
    }

    const int written = static_cast<int>(pptr() - pbase());
    if (Output_Device != nullptr) {
        Output_Device->print(pbase(), written);
    }

    setp(pbase(), pbase() + STREAMER_BUFSIZ);
    return 0;
}
