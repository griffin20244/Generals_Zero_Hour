/*
** Command & Conquer Generals Zero Hour asset format support.
** Copyright 2026.
**
** This file is part of the Generals Zero Hour source code and is licensed
** under the GNU General Public License, version 3 or later.
*/

#ifndef IMAGEASSETDECODER_H
#define IMAGEASSETDECODER_H

// Returns true for image formats handled by the additional raster decoder.
// TGA continues to use the original Westwood Targa implementation.
bool Is_Supported_Raster_Image_Format(const char* filename);

// Reads dimensions without retaining decoded pixel data.
bool Get_Raster_Image_Info(const char* filename, unsigned& width, unsigned& height);

// Decodes to a newly allocated, bottom-up BGRA8 buffer compatible with
// WW3D_FORMAT_A8R8G8B8. Release the returned buffer with Free_Raster_Image.
unsigned char* Load_Raster_Image(const char* filename, unsigned& width, unsigned& height);
void Free_Raster_Image(unsigned char* image);

#endif // IMAGEASSETDECODER_H
