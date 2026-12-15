#pragma once

#ifndef NOMINMAX
# define NOMINMAX
#endif

#include "Lib/BaseType.h"
#include <cstddef>
#include <cstdint>

#ifndef AILCALLBACK
# define AILCALLBACK __cdecl
#endif

using U32 = std::uint32_t;
using S32 = std::int32_t;

struct ModernAudioVoice;
struct ModernAudioDriver { int emulated_ds = 0; };
struct ModernAudioProvider;
using HTIMER = S32;

using HSAMPLE = ModernAudioVoice*;
using H3DSAMPLE = ModernAudioVoice*;
using HSTREAM = ModernAudioVoice*;
using HAUDIO = ModernAudioVoice*;
using HDIGDRIVER = ModernAudioDriver*;
using HPROVIDER = ModernAudioProvider*;
using H3DPOBJECT = void*;
using HPROENUM = std::uint32_t;

static constexpr HPROENUM HPROENUM_FIRST = 0;
static constexpr int DP_FILTER = 1;
static constexpr S32 AIL_NO_ERROR = 0;
static constexpr S32 M3D_NOERR = 0;
static constexpr S32 AIL_LOCK_PROTECTION = 1;
static constexpr S32 DIG_USE_WAVEOUT = 2;
static constexpr S32 AIL_FILE_SEEK_BEGIN = 0;
static constexpr S32 AIL_FILE_SEEK_CURRENT = 1;
static constexpr S32 AIL_FILE_SEEK_END = 2;
static constexpr S32 ENVIRONMENT_GENERIC = 0;

#ifndef WAVE_FORMAT_PCM
# define WAVE_FORMAT_PCM 0x0001
#endif
#ifndef WAVE_FORMAT_IMA_ADPCM
# define WAVE_FORMAT_IMA_ADPCM 0x0011
#endif

enum ModernAILSpeakerType
{
    AIL_3D_2_SPEAKER = 0,
    AIL_3D_HEADPHONE = 1,
    AIL_3D_4_SPEAKER = 2,
    AIL_3D_SURROUND = 3,
    AIL_3D_51_SPEAKER = 4,
    AIL_3D_71_SPEAKER = 5
};

struct AILSOUNDINFO
{
    U32 format;
    U32 channels;
    U32 rate;
    U32 bits;
    U32 block_size;
    const void* data;
    U32 data_size;
    const void* file_data;
    U32 file_size;

    AILSOUNDINFO()
        : format(0), channels(0), rate(0), bits(0), block_size(0),
          data(nullptr), data_size(0), file_data(nullptr), file_size(0)
    {
    }
};

using AILSAMPLECB = void (AILCALLBACK*)(HSAMPLE);
using AIL3DSAMPLECB = void (AILCALLBACK*)(H3DSAMPLE);
using AILSTREAMCB = void (AILCALLBACK*)(HSTREAM);

using AILFILEOPENCB = U32 (AILCALLBACK*)(const char*, U32*);
using AILFILECLOSECB = void (AILCALLBACK*)(U32);
using AILFILESEEKCB = S32 (AILCALLBACK*)(U32, S32, U32);
using AILFILEREADCB = U32 (AILCALLBACK*)(U32, void*, U32);

void ModernAudio_RegisterMemoryFile(const void* data, std::size_t size);
void ModernAudio_UnregisterMemoryFile(const void* data);
void ModernAudio_Update();
void* ModernAudio_PlayFilePath(const char* path, float volume);
void ModernAudio_StopVoice(void* voice);

void AIL_MSS_version(char* buffer, U32 bufferSize);
S32 AIL_get_timer_highest_delay();
U32 AIL_sample_user_data(HSAMPLE sample, U32 index);
U32 AIL_3D_user_data(H3DSAMPLE sample, U32 index);
void AIL_set_file_callbacks(AILFILEOPENCB openProc, AILFILECLOSECB closeProc,
                            AILFILESEEKCB seekProc, AILFILEREADCB readProc);

void AIL_register_EOS_callback(HSAMPLE sample, AILSAMPLECB callback);
void AIL_register_3D_EOS_callback(H3DSAMPLE sample, AIL3DSAMPLECB callback);
void AIL_register_stream_callback(HSTREAM stream, AILSTREAMCB callback);
void AIL_stop_sample(HSAMPLE sample);
void AIL_stop_3D_sample(H3DSAMPLE sample);
void AIL_pause_stream(HSTREAM stream, S32 pause);
void AIL_resume_sample(HSAMPLE sample);
void AIL_resume_3D_sample(H3DSAMPLE sample);
HSTREAM AIL_open_stream(HDIGDRIVER driver, const char* filename, S32 memPlay);
void AIL_set_stream_volume_pan(HSTREAM stream, float volume, float pan);
void AIL_stream_volume_pan(HSTREAM stream, float* volume, float* pan);
void AIL_close_stream(HSTREAM stream);
void AIL_quick_unload(HAUDIO audio);
void AIL_release_sample_handle(HSAMPLE sample);
void AIL_release_3D_sample_handle(H3DSAMPLE sample);
void AIL_sample_volume_pan(HSAMPLE sample, float* volume, float* pan);
void AIL_set_sample_volume_pan(HSAMPLE sample, float volume, float pan);
void AIL_set_3D_sample_volume(H3DSAMPLE sample, float volume);
S32 AIL_sample_playback_rate(HSAMPLE sample);
void AIL_set_sample_playback_rate(HSAMPLE sample, S32 rate);
S32 AIL_3D_sample_playback_rate(H3DSAMPLE sample);
void AIL_set_3D_sample_playback_rate(H3DSAMPLE sample, S32 rate);
void AIL_set_sample_processor(HSAMPLE sample, S32 type, HPROVIDER provider);
void AIL_set_filter_sample_preference(HSAMPLE sample, const char* name, const void* value);
void AIL_set_3D_sample_occlusion(H3DSAMPLE sample, float occlusion);
S32 AIL_waveOutOpen(HDIGDRIVER* driver, void* window, S32 device, const void* format);
S32 AIL_waveOutClose(HDIGDRIVER driver);
S32 AIL_set_preference(S32 preference, S32 value);
void AIL_lock();
void AIL_unlock();
void AIL_stop_timer(HTIMER timer);
void AIL_release_timer_handle(HTIMER timer);
char* AIL_last_error();
void AIL_set_3D_velocity_vector(H3DSAMPLE sample, float x, float y, float z);
void AIL_set_3D_sample_effects_level(H3DSAMPLE sample, float level);
void AIL_set_3D_speaker_type(HPROVIDER provider, U32 speakerType);
H3DPOBJECT AIL_3D_open_listener(HPROVIDER provider);
U32 AIL_3D_object_user_data(H3DSAMPLE sample, U32 index);
void AIL_set_3D_object_user_data(H3DSAMPLE sample, U32 index, U32 value);
S32 AIL_set_named_sample_file(HSAMPLE sample, const char* filename, void* fileBuffer, U32 fileSize, S32 block);
void AIL_end_sample(HSAMPLE sample);
void AIL_end_3D_sample(H3DSAMPLE sample);
void AIL_set_sample_pan(HSAMPLE sample, S32 pan);
S32 AIL_sample_pan(HSAMPLE sample);
void AIL_set_sample_volume(HSAMPLE sample, S32 volume);
S32 AIL_sample_volume(HSAMPLE sample);
void AIL_set_sample_loop_count(HSAMPLE sample, S32 count);
S32 AIL_sample_loop_count(HSAMPLE sample);
void AIL_set_sample_ms_position(HSAMPLE sample, S32 milliseconds);
void AIL_sample_ms_position(HSAMPLE sample, S32* totalMilliseconds, S32* milliseconds);
void AIL_set_3D_sample_loop_count(H3DSAMPLE sample, S32 count);
S32 AIL_3D_sample_loop_count(H3DSAMPLE sample);
S32 AIL_3D_sample_volume(H3DSAMPLE sample);
void AIL_set_3D_sample_offset(H3DSAMPLE sample, U32 bytes);
U32 AIL_3D_sample_offset(H3DSAMPLE sample);
U32 AIL_3D_sample_length(H3DSAMPLE sample);
HSTREAM AIL_open_stream_by_sample(HDIGDRIVER driver, HSAMPLE sample, const char* filename, S32 memPlay);
void AIL_set_stream_pan(HSTREAM stream, S32 pan);
S32 AIL_stream_pan(HSTREAM stream);
void AIL_set_stream_volume(HSTREAM stream, S32 volume);
S32 AIL_stream_volume(HSTREAM stream);
void AIL_set_stream_loop_block(HSTREAM stream, S32 start, S32 end);
void AIL_set_stream_ms_position(HSTREAM stream, S32 milliseconds);
S32 AIL_stream_playback_rate(HSTREAM stream);
void AIL_set_stream_playback_rate(HSTREAM stream, S32 rate);
S32 AIL_stream_loop_count(HSTREAM stream);
void AIL_set_stream_loop_count(HSTREAM stream, S32 count);
void AIL_set_redist_directory(const char* directory);
void AIL_startup();
S32 AIL_quick_startup(S32 useDigital, S32 useMidi, S32 outputRate,
                      S32 outputBits, S32 outputChannels);
void AIL_quick_handles(HDIGDRIVER* digital, void* midi, void* other);
void AIL_shutdown();
S32 AIL_open_3D_provider(HPROVIDER provider);
void AIL_close_3D_listener(H3DPOBJECT listener);
void AIL_close_3D_provider(HPROVIDER provider);
void AIL_set_3D_speaker_type(HPROVIDER provider, U32 speakerType);
void AIL_set_3D_position(void* object, float x, float y, float z);
void AIL_set_3D_orientation(H3DPOBJECT listener, float fx, float fy, float fz,
                            float ux, float uy, float uz);
S32 AIL_stream_ms_position(HSTREAM stream, long* milliseconds, long* totalMilliseconds);
void AIL_start_stream(HSTREAM stream);
void AIL_init_sample(HSAMPLE sample);
void AIL_set_sample_file(HSAMPLE sample, void* fileBuffer, S32 block);
void AIL_start_sample(HSAMPLE sample);
S32 AIL_set_3D_sample_file(H3DSAMPLE sample, void* fileBuffer);
void AIL_set_3D_sample_distances(H3DSAMPLE sample, float minDistance, float maxDistance);
void AIL_start_3D_sample(H3DSAMPLE sample);
S32 AIL_enumerate_3D_providers(HPROENUM* next, HPROVIDER* provider, char** name);
H3DPOBJECT AIL_open_3D_listener(HPROVIDER provider);
S32 AIL_enumerate_filters(HPROENUM* next, HPROVIDER* provider, char** name);
HSAMPLE AIL_allocate_sample_handle(HDIGDRIVER driver);
H3DSAMPLE AIL_allocate_3D_sample_handle(HPROVIDER provider);
void AIL_set_sample_user_data(HSAMPLE sample, U32 index, U32 value);
void AIL_set_3D_user_data(H3DSAMPLE sample, U32 index, U32 value);
HAUDIO AIL_quick_load_and_play(const char* filename, S32 memory, S32 loop);
void AIL_quick_set_volume(HAUDIO audio, float volume, float pan);
S32 AIL_WAV_info(const void* fileBuffer, AILSOUNDINFO* soundInfo);
S32 AIL_decompress_ADPCM(AILSOUNDINFO* soundInfo, void** output, U32* outputSize);
void AIL_mem_free_lock(void* memory);
void AIL_update();
