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

//******************************************************************************************
//
// Earth And Beyond
// Copyright (c) 2002 Electronic Arts , Inc.  -  Westwood Studios
//
// File Name		: dx8webbrowser.h
// Description		: Implementation of D3D Embedded Browser Wrapper
// Author			: Darren Schueller
// Date of Creation	: 6/4/2002
//
//******************************************************************************************
// $Header: $ 
//******************************************************************************************

#ifndef DX8_WEBBROWSER_H
#define DX8_WEBBROWSER_H

#include <windows.h>
#include "d3d8.h"

// The active CMake build is Windows x64. On x64 the old in-process
// BrowserEngine.DLL is replaced by the native WebView2 host in dx8webbrowser.cpp.
#define ENABLE_EMBEDDED_BROWSER		1

#define BROWSEROPTION_SCROLLBARS		0x0001
#define BROWSEROPTION_3DBORDER		0x0002

struct IDirect3DDevice8;

class DX8WebBrowser
{
public:
	static bool Initialize(const char* badpageurl = 0,
	                       const char* loadingpageurl = 0,
	                       const char* mousefilename = 0,
	                       const char* mousebusyfilename = 0);

	static void Shutdown(void);
	static void Update(void);
	static void Render(int backbufferindex);

	static void CreateBrowser(const char* browsername, const char* url,
	                          int x, int y, int w, int h,
	                          int updateticks = 0,
	                          LONG options = BROWSEROPTION_SCROLLBARS | BROWSEROPTION_3DBORDER,
	                          LPDISPATCH gamedispatch = 0);

	static void DestroyBrowser(const char* browsername);
	static bool Is_Browser_Open(const char* browsername);
	static void Navigate(const char* browsername, const char* url);

private:
	static HWND hWnd;
};

#endif
