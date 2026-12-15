#pragma once

// x64 Direct3D 8 interface compatibility declarations from d3d8to9.
// The implementation is built as d3d8.dll and translates calls to D3D9.
#include <d3d8.hpp>

#ifndef D3D_SDK_VERSION
#define D3D_SDK_VERSION 120
#endif

typedef IDirect3D8 *LPDIRECT3D8;
typedef IDirect3DDevice8 *LPDIRECT3DDEVICE8;
typedef IDirect3DSwapChain8 *LPDIRECT3DSWAPCHAIN8;
typedef IDirect3DResource8 *LPDIRECT3DRESOURCE8;
typedef IDirect3DBaseTexture8 *LPDIRECT3DBASETEXTURE8;
typedef IDirect3DTexture8 *LPDIRECT3DTEXTURE8;
typedef IDirect3DCubeTexture8 *LPDIRECT3DCUBETEXTURE8;
typedef IDirect3DVolumeTexture8 *LPDIRECT3DVOLUMETEXTURE8;
typedef IDirect3DSurface8 *LPDIRECT3DSURFACE8;
typedef IDirect3DVolume8 *LPDIRECT3DVOLUME8;
typedef IDirect3DVertexBuffer8 *LPDIRECT3DVERTEXBUFFER8;
typedef IDirect3DIndexBuffer8 *LPDIRECT3DINDEXBUFFER8;

extern "C" IDirect3D8 *WINAPI Direct3DCreate8(UINT sdkVersion);
