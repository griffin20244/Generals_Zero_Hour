#include "imageassetdecoder.h"
#include <stdio.h>
#include <string.h>
#include "ffactory.h"

FileFactoryClass g_test_file_factory;
FileFactoryClass* _TheFileFactory = &g_test_file_factory;

static int Check_Image(const char* filename, unsigned expected_width, unsigned expected_height)
{
    if (!Is_Supported_Raster_Image_Format(filename)) {
        printf("FAIL: format not recognized: %s\n", filename);
        return 1;
    }
    unsigned info_width = 0, info_height = 0;
    if (!Get_Raster_Image_Info(filename, info_width, info_height)) {
        printf("FAIL: image metadata could not be read: %s\n", filename);
        return 1;
    }
    if (info_width != expected_width || info_height != expected_height) {
        printf("FAIL: unexpected dimensions for %s: %u x %u\n", filename, info_width, info_height);
        return 1;
    }
    unsigned decoded_width = 0, decoded_height = 0;
    unsigned char* pixels = Load_Raster_Image(filename, decoded_width, decoded_height);
    if (!pixels) {
        printf("FAIL: image decoding failed: %s\n", filename);
        return 1;
    }
    if (decoded_width != expected_width || decoded_height != expected_height) {
        printf("FAIL: decoded dimensions differ for %s\n", filename);
        Free_Raster_Image(pixels);
        return 1;
    }
    const unsigned long pixel_count = (unsigned long)decoded_width * (unsigned long)decoded_height;
    for (unsigned long i = 0; i < pixel_count; ++i) {
        if (pixels[i * 4 + 3] != 255) {
            printf("FAIL: unexpected alpha channel in %s\n", filename);
            Free_Raster_Image(pixels);
            return 1;
        }
    }
    if (strstr(filename, ".png") || strstr(filename, ".PNG")) {
        if (decoded_width == 2 && decoded_height == 2 &&
            !(pixels[0] == 255 && pixels[1] == 0 && pixels[2] == 0 && pixels[3] == 255)) {
            printf("FAIL: PNG channel order or vertical orientation is incorrect\n");
            Free_Raster_Image(pixels);
            return 1;
        }
    }
    Free_Raster_Image(pixels);
    printf("PASS: %s (%u x %u)\n", filename, decoded_width, decoded_height);
    return 0;
}

int main(int argc, char** argv)
{
    if (argc != 4) {
        printf("Usage: raster-decoder-smoke.exe image.png image.jpg image.bmp\n");
        return 2;
    }
    int failures = 0;
    failures += Check_Image(argv[1], 2, 2);
    failures += Check_Image(argv[2], 2, 2);
    failures += Check_Image(argv[3], 2, 2);
    if (Is_Supported_Raster_Image_Format("not-an-image.tga")) {
        printf("FAIL: legacy TGA should continue through the original Targa loader\n");
        failures++;
    }
    if (failures != 0) {
        printf("Raster decoder smoke tests failed: %d\n", failures);
        return 1;
    }
    printf("All raster decoder smoke tests passed.\n");
    return 0;
}
