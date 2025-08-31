# wglLoader

This C++14 Windows OpenGL 4.6 application demonstrates how to avoid having to statically link to opengl32.lib by manually loading opengl32.dll at runtime and accessing the WGL API using function pointers.

It is based on \[glLoader])(https://github.com/dhpoware/glLoader) with C++20 modules replaced with include guards.



How to use the OpenGLContext class to create an OpenGL 4.6 rendering context for a window:

```C++

HWND hWnd = ...;    // Handle to a window.



PIXELFORMATDESCRIPTOR pfd = {};

pfd.nSize = sizeof(pfd);

pfd.nVersion = 1;

pfd.dwFlags = PFD\_DRAW\_TO\_WINDOW | PFD\_SUPPORT\_OPENGL | PFD\_DOUBLEBUFFER;

pfd.iPixelType = PFD\_TYPE\_RGBA;

pfd.cColorBits = 24;

pfd.cDepthBits = 16;

pfd.iLayerType = PFD\_MAIN\_PLANE;



auto pContext = OpenGLContext::createForWindow(hWnd, pfd);



int attribList\[]

{

&nbsp;   WGL\_CONTEXT\_MAJOR\_VERSION\_ARB, 4,

&nbsp;   WGL\_CONTEXT\_MINOR\_VERSION\_ARB, 6,

&nbsp;   WGL\_CONTEXT\_FLAGS\_ARB, WGL\_CONTEXT\_FORWARD\_COMPATIBLE\_BIT\_ARB,

&nbsp;   WGL\_CONTEXT\_PROFILE\_MASK\_ARB, WGL\_CONTEXT\_CORE\_PROFILE\_BIT\_ARB,

&nbsp;   0

};



HDC hDC = GetDC(hWnd);

HGLRC hRC = pContext->wglCreateContextAttribsARB(hDC, 0, attribList);



pContext->wglMakeCurrent(hDC, hRC);



OpenGL rendering commands go here...



pContext->SwapBuffers(hDC);



```

