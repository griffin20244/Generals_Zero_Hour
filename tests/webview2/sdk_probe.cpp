#include <windows.h>
#include <WebView2.h>

// Compile/link smoke test for the pinned native x64 WebView2 SDK and its
// statically linked loader. This deliberately does not create a browser
// instance, so CI does not depend on an installed Evergreen Runtime.
using CreateEnvironmentFunction = decltype(&CreateCoreWebView2EnvironmentWithOptions);
CreateEnvironmentFunction volatile g_createEnvironment =
    &CreateCoreWebView2EnvironmentWithOptions;

int main()
{
    return g_createEnvironment != nullptr ? 0 : 1;
}
