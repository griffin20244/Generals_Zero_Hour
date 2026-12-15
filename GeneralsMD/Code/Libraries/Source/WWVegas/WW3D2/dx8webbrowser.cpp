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
// File Name		: dx8webbrowser.cpp
// Description		: Implementation of D3D Embedded Browser wrapper.
// Author			: Darren Schueller
// Date of Creation	: 6/4/2002
//
//******************************************************************************************
// $Header: $ 
//******************************************************************************************

#include "dx8webbrowser.h"
#include "ww3d.h"
#include "dx8wrapper.h"

#if defined(_WIN64) && defined(GZH_USE_WEBVIEW2)

#include "WebView2.h"
#include <wrl.h>
#include <map>
#include <memory>
#include <string>
#include <stdio.h>

using Microsoft::WRL::Callback;
using Microsoft::WRL::ComPtr;

namespace
{
    struct WebView2Browser
    {
        std::wstring url;
        RECT bounds;
        ComPtr<ICoreWebView2Controller> controller;
        ComPtr<ICoreWebView2> webView;
        bool controllerPending;

        WebView2Browser()
            : controllerPending(false)
        {
            SetRectEmpty(&bounds);
        }
    };

    std::map<std::string, std::shared_ptr<WebView2Browser> > s_browsers;
    ComPtr<ICoreWebView2Environment> s_environment;
    bool s_environmentPending = false;
    bool s_shuttingDown = false;
    unsigned long s_generation = 0;
    HWND s_parentWindow = NULL;

    static std::wstring toWideString(const char* value)
    {
        if (value == NULL || *value == '\0')
            return std::wstring();

        UINT codePage = CP_UTF8;
        int required = MultiByteToWideChar(codePage, 0, value, -1, NULL, 0);
        if (required == 0)
        {
            codePage = CP_ACP;
            required = MultiByteToWideChar(codePage, 0, value, -1, NULL, 0);
        }
        if (required == 0)
            return std::wstring();

        std::wstring converted(static_cast<size_t>(required), L'\0');
        if (MultiByteToWideChar(codePage, 0, value, -1, &converted[0], required) == 0)
            return std::wstring();

        if (!converted.empty() && converted.back() == L'\0')
            converted.pop_back();
        return converted;
    }

    static std::wstring getWebView2UserDataFolder()
    {
        DWORD required = GetEnvironmentVariableW(L"LOCALAPPDATA", NULL, 0);
        if (required == 0)
            return std::wstring();

        std::wstring localAppData(static_cast<size_t>(required), L'\0');
        DWORD written = GetEnvironmentVariableW(L"LOCALAPPDATA", &localAppData[0], required);
        if (written == 0 || written >= required)
            return std::wstring();

        localAppData.resize(static_cast<size_t>(written));
        const std::wstring appFolder = localAppData + L"\\GeneralsZeroHour";
        const std::wstring browserFolder = appFolder + L"\\WebView2";
        CreateDirectoryW(appFolder.c_str(), NULL);
        CreateDirectoryW(browserFolder.c_str(), NULL);
        return browserFolder;
    }

    static void logWebView2Failure(const wchar_t* operation, HRESULT result)
    {
        wchar_t message[256] = {};
        swprintf_s(message, L"Generals WebView2: %s failed (HRESULT=0x%08lX)\n",
                   operation, static_cast<unsigned long>(result));
        OutputDebugStringW(message);
    }

    static void createWebView2Controller(const std::shared_ptr<WebView2Browser>& browser,
                                         HWND parentWindow,
                                         unsigned long generation)
    {
        if (!browser || s_environment.Get() == NULL || !IsWindow(parentWindow) ||
            browser->controller.Get() != NULL || browser->controllerPending)
            return;

        browser->controllerPending = true;
        std::weak_ptr<WebView2Browser> weakBrowser(browser);

        HRESULT result = s_environment->CreateCoreWebView2Controller(
            parentWindow,
            Callback<ICoreWebView2CreateCoreWebView2ControllerCompletedHandler>(
                [weakBrowser, generation](HRESULT callbackResult,
                                          ICoreWebView2Controller* controller) -> HRESULT
                {
                    std::shared_ptr<WebView2Browser> current = weakBrowser.lock();
                    if (generation != s_generation || s_shuttingDown || !current)
                    {
                        if (controller)
                            controller->Close();
                        return S_OK;
                    }

                    current->controllerPending = false;
                    if (FAILED(callbackResult) || controller == NULL)
                    {
                        logWebView2Failure(L"CreateCoreWebView2Controller", callbackResult);
                        return S_OK;
                    }

                    current->controller = controller;
                    ICoreWebView2* webView = NULL;
                    HRESULT viewResult = controller->get_CoreWebView2(&webView);
                    if (FAILED(viewResult) || webView == NULL)
                    {
                        logWebView2Failure(L"get_CoreWebView2", viewResult);
                        current->controller->Close();
                        current->controller.Reset();
                        return S_OK;
                    }

                    current->webView.Attach(webView);
                    current->controller->put_Bounds(current->bounds);
                    current->controller->put_IsVisible(TRUE);
                    if (!current->url.empty())
                        current->webView->Navigate(current->url.c_str());
                    return S_OK;
                }).Get());

        if (FAILED(result))
        {
            browser->controllerPending = false;
            logWebView2Failure(L"CreateCoreWebView2Controller", result);
        }
    }
}

HWND DX8WebBrowser::hWnd = NULL;

bool DX8WebBrowser::Initialize(const char* badpageurl,
                               const char* loadingpageurl,
                               const char* mousefilename,
                               const char* mousebusyfilename)
{
    (void)badpageurl;
    (void)loadingpageurl;
    (void)mousefilename;
    (void)mousebusyfilename;

    if (s_parentWindow == NULL)
        s_parentWindow = (HWND)WW3D::Get_Window();
    hWnd = s_parentWindow;

    if (!IsWindow(s_parentWindow))
        return false;

    if (s_environment.Get() != NULL)
        return true;
    if (s_environmentPending)
        return true;

    s_shuttingDown = false;
    const unsigned long generation = ++s_generation;
    const std::wstring userDataFolder = getWebView2UserDataFolder();
    s_environmentPending = true;

    HRESULT result = CreateCoreWebView2EnvironmentWithOptions(
        NULL,
        userDataFolder.empty() ? NULL : userDataFolder.c_str(),
        NULL,
        Callback<ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler>(
            [generation](HRESULT callbackResult,
                         ICoreWebView2Environment* environment) -> HRESULT
            {
                if (generation != s_generation || s_shuttingDown)
                    return S_OK;

                s_environmentPending = false;
                if (FAILED(callbackResult) || environment == NULL)
                {
                    logWebView2Failure(L"CreateCoreWebView2EnvironmentWithOptions",
                                       callbackResult);
                    return S_OK;
                }

                s_environment = environment;
                for (std::map<std::string, std::shared_ptr<WebView2Browser> >::iterator it =
                         s_browsers.begin(); it != s_browsers.end(); ++it)
                {
                    createWebView2Controller(it->second, s_parentWindow, generation);
                }
                return S_OK;
            }).Get());

    if (FAILED(result))
    {
        s_environmentPending = false;
        logWebView2Failure(L"CreateCoreWebView2EnvironmentWithOptions", result);
        return false;
    }
    return true;
}

void DX8WebBrowser::Shutdown(void)
{
    s_shuttingDown = true;
    ++s_generation;
    s_environmentPending = false;

    for (std::map<std::string, std::shared_ptr<WebView2Browser> >::iterator it =
             s_browsers.begin(); it != s_browsers.end(); ++it)
    {
        if (it->second && it->second->controller.Get() != NULL)
        {
            it->second->controller->Close();
            it->second->controller.Reset();
            it->second->webView.Reset();
        }
    }

    s_browsers.clear();
    s_environment.Reset();
    hWnd = NULL;
    s_parentWindow = NULL;
}

void DX8WebBrowser::Update(void)
{
    // WebView2 is an HWND child overlay and is updated by its own browser process.
}

void DX8WebBrowser::Render(int backbufferindex)
{
    // WebView2 owns its child window; no Direct3D8 surface blit is required.
    (void)backbufferindex;
}

void DX8WebBrowser::CreateBrowser(const char* browsername, const char* url,
                                  int x, int y, int w, int h, int updateticks,
                                  LONG options, LPDISPATCH gamedispatch)
{
    (void)updateticks;
    (void)options;
    (void)gamedispatch;

    if (browsername == NULL || *browsername == '\0' || url == NULL || *url == '\0')
        return;

    if (s_parentWindow == NULL)
        s_parentWindow = (HWND)WW3D::Get_Window();
    hWnd = s_parentWindow;
    if (!IsWindow(s_parentWindow))
        return;

    const std::string name(browsername);
    DestroyBrowser(browsername);

    std::shared_ptr<WebView2Browser> browser = std::make_shared<WebView2Browser>();
    browser->url = toWideString(url);
    browser->bounds.left = x;
    browser->bounds.top = y;
    browser->bounds.right = x + (w > 0 ? w : 1);
    browser->bounds.bottom = y + (h > 0 ? h : 1);
    s_browsers[name] = browser;

    if (!Initialize())
    {
        s_browsers.erase(name);
        return;
    }

    if (s_environment.Get() != NULL)
        createWebView2Controller(browser, s_parentWindow, s_generation);
}

void DX8WebBrowser::DestroyBrowser(const char* browsername)
{
    if (browsername == NULL)
        return;

    std::map<std::string, std::shared_ptr<WebView2Browser> >::iterator it =
        s_browsers.find(std::string(browsername));
    if (it == s_browsers.end())
        return;

    if (it->second && it->second->controller.Get() != NULL)
    {
        it->second->controller->Close();
        it->second->controller.Reset();
        it->second->webView.Reset();
    }
    s_browsers.erase(it);
}

bool DX8WebBrowser::Is_Browser_Open(const char* browsername)
{
    if (browsername == NULL)
        return false;

    std::map<std::string, std::shared_ptr<WebView2Browser> >::const_iterator it =
        s_browsers.find(std::string(browsername));
    return it != s_browsers.end() && it->second != NULL;
}

void DX8WebBrowser::Navigate(const char* browsername, const char* url)
{
    if (browsername == NULL || url == NULL)
        return;

    std::map<std::string, std::shared_ptr<WebView2Browser> >::iterator it =
        s_browsers.find(std::string(browsername));
    if (it == s_browsers.end() || !it->second)
        return;

    it->second->url = toWideString(url);
    if (it->second->webView.Get() != NULL && !it->second->url.empty())
        it->second->webView->Navigate(it->second->url.c_str());
}

#else

#import "..\..\..\..\..\run\BrowserEngine.DLL" no_namespace

static	IFEBrowserEngine2Ptr	pBrowser = 0;

HWND		DX8WebBrowser::hWnd = 0;

bool DX8WebBrowser::Initialize(	const char* badpageurl,
											const char* loadingpageurl,
											const char* mousefilename,
											const char* mousebusyfilename)
{
	if(pBrowser == 0)
	{
		// Initialize COM
		CoInitialize(0);

		// Create an instance of the browser control
		HRESULT hr = pBrowser.CreateInstance(__uuidof(FEBrowserEngine2));

		if(hr == REGDB_E_CLASSNOTREG)
		{
			HMODULE lib = ::LoadLibrary("BrowserEngine.DLL");
			if(lib)
			{
				FARPROC proc = ::GetProcAddress(lib,"DllRegisterServer");
				if(proc)
				{
					proc();
					// Create an instance of the browser control
					hr = pBrowser.CreateInstance(__uuidof(FEBrowserEngine2));
				}
				FreeLibrary(lib);
			}
		}

		// Initialize the browser.
		if(hr == S_OK)
		{
			hWnd = (HWND)WW3D::Get_Window();
			pBrowser->Initialize(reinterpret_cast<long*>(DX8Wrapper::_Get_D3D_Device8()));

			if(badpageurl)
				pBrowser->put_BadPageURL(_bstr_t(badpageurl));

			if(loadingpageurl)
				pBrowser->put_LoadingPageURL(_bstr_t(loadingpageurl));

			if(mousefilename)
				pBrowser->put_MouseFileName(_bstr_t(mousefilename));

			if(mousebusyfilename)
				pBrowser->put_MouseBusyFileName(_bstr_t(mousebusyfilename));
		}
		else
		{
			pBrowser = 0;
			return false;
		}
	}

	return true;
}

void DX8WebBrowser::Shutdown()
{
	if(pBrowser)
	{
		// Shutdown the browser
		pBrowser->Shutdown();

		// Release the smart pointer.
		pBrowser = 0;

		hWnd = 0;

		// Shut down COM
		CoUninitialize();
	}
}


// ******************************************************************************************
// * Function Name: DX8WebBrowser::Update
// ******************************************************************************************
// * Description: 	Updates the browser image surfaces by copying the bits from the browser
// *						DCs to the D3D Image surfaces.
// * 
// * Return Type: 	
// * 
// * Argument:    	void
// * 
// ******************************************************************************************
void	DX8WebBrowser::Update(void)
{
	if(pBrowser) pBrowser->D3DUpdate();
};


// ******************************************************************************************
// * Function Name: DX8WebBrowser::Render
// ******************************************************************************************
// * Description: 	Draws all browsers to the back buffer.
// * 
// * Return Type: 	
// * 
// * Argument:    	int backbufferindex
// * 
// ******************************************************************************************
void	DX8WebBrowser::Render(int backbufferindex)
{
	if(pBrowser) pBrowser->D3DRender(backbufferindex);
};

// ******************************************************************************************
// * Function Name: DX8WebBrowser::CreateBrowser
// ******************************************************************************************
// * Description: 	Creates a browser window.
// * 
// * Return Type: 	
// * 
// * Argument:    	const char* browsername -	This is a "name" used to identify the
// *															browser instance.  Multiple browsers can
// *															be created, and are referenced using this name.
// * Argument:    	const char* url - The url to display.
// * Argument:    	int x - The position and size of the browser (in pixels)
// * Argument:    	int y
// * Argument:    	int w
// * Argument:    	int h
// * Argument:    	int updateticks - When non-zero, this forces the browser image to get updated
// *												at the specified rate (number of milliseconds) regardless
// *												of paint messages.  When this is zero (the default) the browser
// *												image is only updated whenever a paint message is received.
// * 
// ******************************************************************************************
void	DX8WebBrowser::CreateBrowser(const char* browsername, const char* url, int x, int y, int w, int h, int updateticks, LONG options, LPDISPATCH gamedispatch)
{
	WWDEBUG_SAY(("DX8WebBrowser::CreateBrowser - Creating browser with the name %s, url = %s, (x, y, w, h) = (%d, %d, %d, %d), update ticks = %d\n", browsername, url, x, y, h, w, updateticks));
	if(pBrowser)
	{
		_bstr_t brsname(browsername);
		pBrowser->CreateBrowser(brsname, _bstr_t(url), reinterpret_cast<long>(hWnd), x, y, w, h, options, gamedispatch);
		pBrowser->SetUpdateRate(brsname, updateticks);
	}
}


// ******************************************************************************************
// * Function Name: DX8WebBrowser::DestroyBrowser
// ******************************************************************************************
// * Description: 	Destroys the specified browser.  This closes the window and releases
// *						the browser instance.
// * 
// * Return Type: 	
// * 
// * Argument:    	const char* browsername - The name of the browser to destroy.
// * 
// ******************************************************************************************
void	DX8WebBrowser::DestroyBrowser(const char* browsername)
{
	WWDEBUG_SAY(("DX8WebBrowser::DestroyBrowser - destroying browser %s\n", browsername));
	if(pBrowser)
		pBrowser->DestroyBrowser(_bstr_t(browsername));
}


// ******************************************************************************************
// * Function Name: DX8WebBrowser::Is_Browser_Open
// ******************************************************************************************
// * Description: 	This function checks to see if a browser of the specified name exists and
// *						is currently open.
// * 
// * Return Type: 	
// * 
// * Argument:    	const char* browsername - The name of the browser to test.
// * 
// ******************************************************************************************
bool	DX8WebBrowser::Is_Browser_Open(const char* browsername)
{
	if(pBrowser == 0) return false;
	return (pBrowser->IsOpen(_bstr_t(browsername)) != 0);
}

// ******************************************************************************************
// * Function Name: DX8WebBrowser::Navigate
// ******************************************************************************************
// * Description: 	This function causes the browser to navigate to the specified page.
// * 
// * Return Type: 	
// * 
// * Argument:    	const char* browsername - The name of the browser to test.
// *						const char* url - The url to navigate to.
// * 
// ******************************************************************************************
void	DX8WebBrowser::Navigate(const char* browsername, const char* url)
{
	if(pBrowser == 0) return;
	pBrowser->Navigate(_bstr_t(browsername),_bstr_t(url));
}


#endif // _WIN64 && GZH_USE_WEBVIEW2
