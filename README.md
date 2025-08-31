# wglLoader

This C++14 Windows OpenGL 4.6 application demonstrates how to avoid having to statically link to opengl32.lib by manually loading opengl32.dll at runtime and accessing the WGL API using function pointers.

It is based on [glLoader](https://github.com/dhpoware/glLoader) with C++20 modules replaced with include guards.

How to use the OpenGLContext class to create an OpenGL 4.6 rendering context for a window:

```C++
HWND hWnd = ...;    // Handle to a window.

PIXELFORMATDESCRIPTOR pfd = {};
pfd.nSize = sizeof(pfd);
pfd.nVersion = 1;
pfd.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
pfd.iPixelType = PFD_TYPE_RGBA;
pfd.cColorBits = 24;
pfd.cDepthBits = 16;
pfd.iLayerType = PFD_MAIN_PLANE;

auto pContext = OpenGLContext::createForWindow(hWnd, pfd);

int attribList[]
{
  WGL_CONTEXT_MAJOR_VERSION_ARB, 4,
  WGL_CONTEXT_MINOR_VERSION_ARB, 6,
  WGL_CONTEXT_FLAGS_ARB, WGL_CONTEXT_FORWARD_COMPATIBLE_BIT_ARB,
  WGL_CONTEXT_PROFILE_MASK_ARB, WGL_CONTEXT_CORE_PROFILE_BIT_ARB,
  0
};

HDC hDC = GetDC(hWnd);
HGLRC hRC = pContext->wglCreateContextAttribsARB(hDC, 0, attribList);

pContext->wglMakeCurrent(hDC, hRC);
OpenGL rendering commands go here...
pContext->SwapBuffers(hDC);
```
