/*
** Command & Conquer Generals Zero Hour asset format support.
** Copyright 2026.
**
** This file is part of the Generals Zero Hour source code and is licensed
** under the GNU General Public License, version 3 or later.
*/

#include "imageassetdecoder.h"
#include "ffactory.h"

#include <limits.h>
#include <new>
#include <string.h>

#define STBI_NO_STDIO
#define STBI_FAILURE_USERMSG
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

static bool Read_Raster_Image_File(
    const char* filename,
    unsigned char** file_data,
    int* file_size)
{
    if (!filename || !file_data || !file_size || !_TheFileFactory) {
        return false;
    }

    *file_data = NULL;
    *file_size = 0;

    // Use the game's file factory so that images in MIX archives and normal
    // directories follow the same lookup rules as the existing TGA loader.
    file_auto_ptr image_file(_TheFileFactory, filename);
    if (!image_file->Is_Available()) {
        return false;
    }

    image_file->Open();
    if (!image_file->Is_Open()) {
        image_file->Close();
        return false;
    }

    const int size = image_file->Size();
    if (size <= 0) {
        image_file->Close();
        return false;
    }

    unsigned char* bytes = new (std::nothrow) unsigned char[size];
    if (!bytes) {
        image_file->Close();
        return false;
    }

    const int bytes_read = image_file->Read(bytes, size);
    image_file->Close();

    if (bytes_read != size) {
        delete[] bytes;
        return false;
    }

    *file_data = bytes;
    *file_size = size;
    return true;
}

bool Is_Supported_Raster_Image_Format(const char* filename)
{
    if (!filename) {
        return false;
    }

    const char* extension = strrchr(filename, '.');
    if (!extension) {
        return false;
    }

    return
        stricmp(extension, ".png") == 0 ||
        stricmp(extension, ".jpg") == 0 ||
        stricmp(extension, ".jpeg") == 0 ||
        stricmp(extension, ".bmp") == 0 ||
        stricmp(extension, ".psd") == 0 ||
        stricmp(extension, ".gif") == 0 ||
        stricmp(extension, ".ppm") == 0 ||
        stricmp(extension, ".pgm") == 0 ||
        stricmp(extension, ".pnm") == 0;
}

bool Get_Raster_Image_Info(const char* filename, unsigned& width, unsigned& height)
{
    width = 0;
    height = 0;

    if (!Is_Supported_Raster_Image_Format(filename)) {
        return false;
    }

    unsigned char* file_data = NULL;
    int file_size = 0;
    if (!Read_Raster_Image_File(filename, &file_data, &file_size)) {
        return false;
    }

    int image_width = 0;
    int image_height = 0;
    int channels = 0;
    const int result = stbi_info_from_memory(
        file_data,
        file_size,
        &image_width,
        &image_height,
        &channels);

    delete[] file_data;

    if (!result || image_width <= 0 || image_height <= 0) {
        return false;
    }

    width = (unsigned)image_width;
    height = (unsigned)image_height;
    return true;
}

unsigned char* Load_Raster_Image(
    const char* filename,
    unsigned& width,
    unsigned& height)
{
    width = 0;
    height = 0;

    if (!Is_Supported_Raster_Image_Format(filename)) {
        return NULL;
    }

    unsigned char* file_data = NULL;
    int file_size = 0;
    if (!Read_Raster_Image_File(filename, &file_data, &file_size)) {
        return NULL;
    }

    int image_width = 0;
    int image_height = 0;
    int source_channels = 0;
    stbi_uc* rgba = stbi_load_from_memory(
        file_data,
        file_size,
        &image_width,
        &image_height,
        &source_channels,
        STBI_rgb_alpha);

    delete[] file_data;

    if (!rgba || image_width <= 0 || image_height <= 0) {
        if (rgba) {
            stbi_image_free(rgba);
        }
        return NULL;
    }

    // Keep allocation and all row/column offsets in signed 32-bit range. The
    // renderer applies its own hardware texture-size validation afterwards.
    if ((unsigned long)image_width >
        (unsigned long)INT_MAX / 4UL / (unsigned long)image_height) {
        stbi_image_free(rgba);
        return NULL;
    }

    const unsigned long byte_count =
        (unsigned long)image_width * (unsigned long)image_height * 4UL;
    unsigned char* bgra = new (std::nothrow) unsigned char[byte_count];
    if (!bgra) {
        stbi_image_free(rgba);
        return NULL;
    }

    // stb_image returns top-down RGBA. The legacy Direct3D texture path
    // consumes bottom-up BGRA8 data, matching the orientation adjustment
    // performed by the existing TGA loader.
    for (int y = 0; y < image_height; ++y) {
        const int source_y = image_height - y - 1;
        for (int x = 0; x < image_width; ++x) {
            const unsigned long source_offset =
                ((unsigned long)source_y * (unsigned long)image_width +
                 (unsigned long)x) * 4UL;
            const unsigned long target_offset =
                ((unsigned long)y * (unsigned long)image_width +
                 (unsigned long)x) * 4UL;

            bgra[target_offset + 0] = rgba[source_offset + 2];
            bgra[target_offset + 1] = rgba[source_offset + 1];
            bgra[target_offset + 2] = rgba[source_offset + 0];
            bgra[target_offset + 3] = rgba[source_offset + 3];
        }
    }

    stbi_image_free(rgba);
    width = (unsigned)image_width;
    height = (unsigned)image_height;
    return bgra;
}

void Free_Raster_Image(unsigned char* image)
{
    delete[] image;
}
