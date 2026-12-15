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

// ***********************************
// Set this to 0 to remove all embedded browser code.
//
// The checked-in BrowserEngine.DLL is an x86 in-process COM server. An x64
// process cannot load it, and its legacy COM contract carries HWND through
// 32-bit LONG values. Keep the wrapper API available but use safe no-op
// methods until a native x64 BrowserEngine replacement is supplied.
#if defined(_WIN64)
#define ENABLE_EMBEDDED_BROWSER		0
#else
#define ENABLE_EMBEDDED_BROWSER		1
#endif
//
// ***********************************

// These option bits must match the legacy BrowserEngine contract. Keep them
// available to callers even when the x64 build uses the no-op wrapper below.
#define BROWSEROPTION_SCROLLBARS		0x0001
#define BROWSEROPTION_3DBORDER		0x0002

#if ENABLE_EMBEDDED_BROWSER

struct IDirect3DDevice8;

/**
** DX8WebBrowser
**
** DX8 interface wrapper class.  This encapsulates the BrowserEngine interface.
*/
class DX8WebBrowser
{
public:

	static bool			Initialize(	const char* badpageurl = 0,
											const char* loadingpageurl = 0,
											const char* mousefilename = 0,
											const char* mousebusyfilename = 0);			//Initialize the Embedded Browser

	static void			Shutdown(void);			// Shutdown the embedded browser.  Will close any open browsers.

	static void			Update(void);				// Copies all browser contexts to D3D Image surfaces.
	static void			Render(int backbufferindex);	//Draws all browsers to the backbuffer.

	// Creates a browser with the specified name
	static void			CreateBrowser(const char* browsername, const char* url, int x, int y, int w, int h, int updateticks = 0, LONG options = BROWSEROPTION_SCROLLBARS | BROWSEROPTION_3DBORDER, LPDISPATCH gamedispatch = 0);

	// Destroys the browser with the specified name
	static void			DestroyBrowser(const char* browsername);

	// Returns true if a browser with the specified name is open.
	static bool			Is_Browser_Open(const char* browsername);

	// Navigates the specified browser to the specified page.
	static void			Navigate(const char* browsername, const char* url);

private:
	// The window handle of the application.  This is initialized by Initialize().
	static				HWND						hWnd;
};

#else

// Safe x64 stubs: keep legacy call sites linkable without loading the
// incompatible x86 BrowserEngine in the game process.
class DX8WebBrowser
{
public:
	static bool Initialize(const char* = 0, const char* = 0,
	                       const char* = 0, const char* = 0) { return false; }
	static void Shutdown(void) {}
	static void Update(void) {}
	static void Render(int) {}
	static void CreateBrowser(const char*, const char*, int, int, int, int,
	                          int = 0, LONG = 0, LPDISPATCH = 0) {}
	static void DestroyBrowser(const char*) {}
	static bool Is_Browser_Open(const char*) { return false; }
	static void Navigate(const char*, const char*) {}
};

#endif

#endif