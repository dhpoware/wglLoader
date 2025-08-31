// Copyright (c) 2024-2025 dhpoware. All Rights Reserved.
//
// Permission is hereby granted, free of charge, to any person obtaining a
// copy of this software and associated documentation files (the "Software"),
// to deal in the Software without restriction, including without limitation
// the rights to use, copy, modify, merge, publish, distribute, sublicense,
// and/or sell copies of the Software, and to permit persons to whom the
// Software is furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in
// all copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS
// OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
// FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS
// IN THE SOFTWARE.
//
// OpenGL 4.6 API Core Profile.
// https://registry.khronos.org/OpenGL/api/GL/glcorearb.h
//
// <GL/glcorearb.h> depends on the Khronos Shared Platform Header (<KHR/khrplatform.h>) from the EGL Registry.
// https://www.khronos.org/registry/EGL/api/KHR/khrplatform.h
//
// This is a new dependency introduced in OpenGL Registry pull request 183 for increased compatibility between OpenGL and OpenGL ES headers.
//
// Copy <GL/glcorearb.h> to the same directory where <GL/gl.h> is located.
// Copy <KHR/khrplatform.h> to the same directory where <GL/glcorearb.h> is located.
//
// The following WGL extensions are supported:
//  WGL_ARB_create_context
//  WGL_EXT_swap_control

#if defined(_MSC_VER)
#pragma once
#endif

#if !defined(OPENGL_H)
#define OPENGL_H

#include <windows.h>
#include <GL/glcorearb.h>
#include <memory>
#include <string>

// The OpenGLContext class is a wrapper around the WGL API in opengl32.dll.
// It provides a way to create an OpenGL rendering context for a window.
// The class contains replacements for all the WGL functions in opengl32.dll.
// These methods have the same signatures as the WGL functions as defined in wingdi.h.
// They even have the same spelling as the WGL functions.
// These methods forward the calls to the real WGL functions in opengl32.dll at runtime.
// This means that the OpenGLContext class can be used as a drop-in replacement for the WGL API.
// Since the real WGL functions are loaded dynamically at runtime, there is no need to statically link to opengl32.lib.
//
// How to use the OpenGLContext class to create an OpenGL 4.6 rendering context for a window:
//  HWND hWnd = ...;    // Handle to a window.
//
//  PIXELFORMATDESCRIPTOR pfd = {};
//  pfd.nSize = sizeof(pfd);
//  pfd.nVersion = 1;
//  pfd.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
//  pfd.iPixelType = PFD_TYPE_RGBA;
//  pfd.cColorBits = 24;
//  pfd.cDepthBits = 16;
//  pfd.iLayerType = PFD_MAIN_PLANE;
//
//  auto pContext = OpenGLContext::createForWindow(hWnd, pfd);
//
//  int attribList[]
//  {
//      WGL_CONTEXT_MAJOR_VERSION_ARB, 4,
//      WGL_CONTEXT_MINOR_VERSION_ARB, 6,
//      WGL_CONTEXT_FLAGS_ARB, WGL_CONTEXT_FORWARD_COMPATIBLE_BIT_ARB,
//      WGL_CONTEXT_PROFILE_MASK_ARB, WGL_CONTEXT_CORE_PROFILE_BIT_ARB,
//      0
//  };
//
//  HDC hDC = GetDC(hWnd);
//  HGLRC hRC = pContext->wglCreateContextAttribsARB(hDC, 0, attribList);
//  pContext->wglMakeCurrent(hDC, hRC);
//
//  OpenGL rendering commands go here...
//
//  pContext->SwapBuffers(hDC);

class OpenGLContext
{
public:
    // Create an OpenGL rendering context for a window.
    static std::shared_ptr<OpenGLContext> createForWindow(HWND hWnd, PIXELFORMATDESCRIPTOR &pfd);

    // Determines whether an OpenGL extension is supported.
    bool extensionSupported(const std::wstring extensionName);

    //
    // The following methods are replacements for the WGL functions in opengl32.dll:
    //

    BOOL wglCopyContext(HGLRC hglrcSource, HGLRC hglrcDest, UINT mask);
    HGLRC wglCreateContext(HDC hdc);
    HGLRC wglCreateLayerContext(HDC hdc, int iLayerPlane);
    BOOL wglDeleteContext(HGLRC hglrc);
    BOOL wglDescribeLayerPlane(HDC hdc, int iPixelFormat, int iLayerPlane, UINT nBytes, LPLAYERPLANEDESCRIPTOR plpd);
    HGLRC wglGetCurrentContext();
    HDC wglGetCurrentDC();
    int wglGetLayerPaletteEntries(HDC hdc, int iLayerPlane, int iStart, int cEntries, const COLORREF *pcr);
    PROC wglGetProcAddress(LPCSTR lpszProc);
    BOOL wglMakeCurrent(HDC hdc, HGLRC hglrc);
    BOOL wglRealizeLayerPalette(HDC hdc, int iLayerPlane, BOOL bRealize);
    int wglSetLayerPaletteEntries(HDC hdc, int iLayerPlane, int iStart, int cEntries, const COLORREF *pcr);
    BOOL wglShareLists(HGLRC hglrc1, HGLRC hglrc2);
    BOOL SwapBuffers(HDC hdc);
    BOOL wglSwapLayerBuffers(HDC hdc, UINT fuPlanes);
    DWORD wglSwapMultipleBuffers(UINT count, const WGLSWAP *toSwap);
    BOOL wglUseFontBitmapsA(HDC hdc, DWORD first, DWORD count, DWORD listBase);
    BOOL wglUseFontBitmapsW(HDC hdc, DWORD first, DWORD count, DWORD listBase);
    BOOL wglUseFontOutlinesA(HDC hdc, DWORD first, DWORD count, DWORD listBase, FLOAT deviation, FLOAT extrusion, int format, LPGLYPHMETRICSFLOAT lpgmf);
    BOOL wglUseFontOutlinesW(HDC hdc, DWORD first, DWORD count, DWORD listBase, FLOAT deviation, FLOAT extrusion, int format, LPGLYPHMETRICSFLOAT lpgmf);

    //
    // WGL_ARB_create_context
    //

    HGLRC wglCreateContextAttribsARB(HDC hDC, HGLRC hShareContext, const int *attribList);

    //
    // WGL_ARB_extensions_string
    //

    const char *wglGetExtensionsStringARB(HDC hDC);

    //
    // WGL_EXT_swap_control
    //

    BOOL wglSwapIntervalEXT(int interval);
    int wglGetSwapIntervalEXT(void);

private:
    OpenGLContext();

    static LRESULT CALLBACK dummyGLWndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

    LRESULT CALLBACK dummyGLWndProcImpl(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
    bool createDummyGLWindow();
    void destroyDummyGLWindow() const;
    std::wstring toWideString(const char *pszStr) const;

    using PFNWGLCOPYCONTEXTPROC = BOOL(WINAPI*)(HGLRC hglrcSource, HGLRC hglrcDest, UINT mask);
    using PFNWGLCREATECONTEXTPROC = HGLRC(WINAPI*)(HDC hdc);
    using PFNWGLCREATELAYERCONTEXTPROC = HGLRC(WINAPI*)(HDC hdc, int iLayerPlane);
    using PFNWGLDELETECONTEXTPROC = BOOL(WINAPI*)(HGLRC hglrc);
    using PFNWGLDESCRIBELAYERPLANEPROC = BOOL(WINAPI*)(HDC hdc, int iPixelFormat, int iLayerPlane, UINT nBytes, LPLAYERPLANEDESCRIPTOR plpd);
    using PFNWGLGETCURRENTCONTEXTPROC = HGLRC(WINAPI*)(VOID);
    using PFNWGLGETCURRENTDCPROC = HDC(WINAPI*)(VOID);
    using PFNWGLGETLAYERPALETTEENTRIESPROC = int(WINAPI*)(HDC hdc, int iLayerPlane, int iStart, int cEntries, const COLORREF* pcr);
    using PFNWGLMAKECURRENTPROC = BOOL(WINAPI*)(HDC hdc, HGLRC hglrc);
    using PFNWGLREALIZELAYERPALETTEPROC = BOOL(WINAPI*)(HDC hdc, int iLayerPlane, BOOL bRealize);
    using PFNWGLSETLAYERPALETTEENTRIESPROC = int(WINAPI*)(HDC hdc, int iLayerPlane, int iStart, int cEntries, const COLORREF* pcr);
    using PFNWGLSHARELISTSPROC = BOOL(WINAPI*)(HGLRC hglrc1, HGLRC hglrc2);
    using PFNWGLSWAPLAYERBUFFERSPROC = BOOL(WINAPI*)(HDC hdc, UINT fuPlanes);
    using PFNWGLSWAPMULTIPLEBUFFERSPROC = DWORD(WINAPI*)(UINT count, const WGLSWAP* toSwap);
    using PFNWGLUSEFONTBITMAPSPROC = BOOL(WINAPI*)(HDC hdc, DWORD first, DWORD count, DWORD listBase);
    using PFNWGLUSEFONTOUTLINESPROC = BOOL(WINAPI*)(HDC hdc, DWORD first, DWORD count, DWORD listBase, FLOAT deviation, FLOAT extrusion, int format, LPGLYPHMETRICSFLOAT lpgmf);
    using PFNWGLCREATECONTEXTATTRIBSARBPROC = HGLRC(WINAPI*)(HDC hDC, HGLRC hShareContext, const int *attribList);
    using PFNWGLGETEXTENSIONSSTRINGARBPROC = const char *(WINAPI*)(HDC);
    using PFNWGLSWAPINTERVALEXTPROC = BOOL(WINAPI*)(int interval);
    using PFNWGLGETSWAPINTERVALEXTPROC = int(WINAPI*)(void);

    PFNWGLCOPYCONTEXTPROC m_pfnWglCopyContext{nullptr};
    PFNWGLCREATECONTEXTPROC m_pfnWglCreateContext{nullptr};
    PFNWGLCREATELAYERCONTEXTPROC m_pfnWglCreateLayerContext{nullptr};
    PFNWGLDELETECONTEXTPROC m_pfnWglDeleteContext{nullptr};
    PFNWGLDESCRIBELAYERPLANEPROC m_pfnWglDescribeLayerPlane{nullptr};
    PFNWGLGETCURRENTCONTEXTPROC m_pfnWglGetCurrentContext{nullptr};
    PFNWGLGETCURRENTDCPROC m_pfnWglGetCurrentDC{nullptr};
    PFNWGLGETLAYERPALETTEENTRIESPROC m_pfnWglGetLayerPaletteEntries{nullptr};
    PFNWGLMAKECURRENTPROC m_pfnWglMakeCurrent{nullptr};
    PFNWGLREALIZELAYERPALETTEPROC m_pfnWglRealizeLayerPalette{nullptr};
    PFNWGLSETLAYERPALETTEENTRIESPROC m_pfnWglSetLayerPaletteEntries{nullptr};
    PFNWGLSHARELISTSPROC m_pfnWglShareLists{nullptr};
    PFNWGLSWAPLAYERBUFFERSPROC m_pfnWglSwapLayerBuffers{nullptr};
    PFNWGLSWAPMULTIPLEBUFFERSPROC m_pfnWglSwapMultipleBuffers{nullptr};
    PFNWGLUSEFONTBITMAPSPROC m_pfnWglUseFontBitmapsA{nullptr};
    PFNWGLUSEFONTBITMAPSPROC m_pfnWglUseFontBitmapsW{nullptr};
    PFNWGLUSEFONTOUTLINESPROC m_pfnWglUseFontOutlinesA{nullptr};
    PFNWGLUSEFONTOUTLINESPROC m_pfnWglUseFontOutlinesW{nullptr};
    PFNWGLCREATECONTEXTATTRIBSARBPROC m_pfnWglCreateContextAttribsARB{nullptr};
    PFNWGLGETEXTENSIONSSTRINGARBPROC m_pfnWglGetExtensionsStringARB{nullptr};
    PFNWGLSWAPINTERVALEXTPROC m_pfnWglSwapIntervalEXT{nullptr};
    PFNWGLGETSWAPINTERVALEXTPROC m_pfnWglGetSwapIntervalEXT{nullptr};

    WNDCLASSEXW m_wcl{};
    HWND m_hWnd{nullptr};
    HDC m_hDC{nullptr};
    HGLRC m_hRC{nullptr};
    std::wstring m_extensions{};
};

extern "C"
{
    // This macro returns the byte offset into a buffer object in machine units. Used primarily for Buffer Objects.
    constexpr GLubyte *BUFFER_OFFSET(size_t bytes) { return reinterpret_cast<GLubyte *>(0) + bytes; }

    //
    // WGL_ARB_create_context
    //

    constexpr auto ERROR_INVALID_PROFILE_ARB                    {0x2096};
    constexpr auto ERROR_INVALID_VERSION_ARB                    {0x2095};
    constexpr auto WGL_CONTEXT_COMPATIBILITY_PROFILE_BIT_ARB    {0x00000002};
    constexpr auto WGL_CONTEXT_CORE_PROFILE_BIT_ARB             {0x00000001};
    constexpr auto WGL_CONTEXT_DEBUG_BIT_ARB                    {0x0001};
    constexpr auto WGL_CONTEXT_FLAGS_ARB                        {0x2094};
    constexpr auto WGL_CONTEXT_FORWARD_COMPATIBLE_BIT_ARB       {0x0002};
    constexpr auto WGL_CONTEXT_LAYER_PLANE_ARB                  {0x2093};
    constexpr auto WGL_CONTEXT_MAJOR_VERSION_ARB                {0x2091};
    constexpr auto WGL_CONTEXT_MINOR_VERSION_ARB                {0x2092};
    constexpr auto WGL_CONTEXT_PROFILE_MASK_ARB                 {0x9126};

    //
    // GL_VERSION_1_0
    //

    void glBlendFunc(GLenum sfactor, GLenum dfactor);
    void glClear(GLbitfield mask);
    void glClearColor(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha);
    void glClearDepth(GLdouble depth);
    void glClearStencil(GLint s);
    void glColorMask(GLboolean red, GLboolean green, GLboolean blue, GLboolean alpha);
    void glCullFace(GLenum mode);
    void glDepthFunc(GLenum func);
    void glDepthMask(GLboolean flag);
    void glDepthRange(GLdouble n, GLdouble f);
    void glDisable(GLenum cap);
    void glDrawBuffer(GLenum buf);
    void glEnable(GLenum cap);
    void glFinish(void);
    void glFlush(void);
    void glFrontFace(GLenum mode);
    void glGetBooleanv(GLenum pname, GLboolean* data);
    void glGetDoublev(GLenum pname, GLdouble* data);
    GLenum glGetError(void);
    void glGetFloatv(GLenum pname, GLfloat* data);
    void glGetIntegerv(GLenum pname, GLint* data);
    const GLubyte* glGetString(GLenum name);
    void glGetTexImage(GLenum target, GLint level, GLenum format, GLenum type, void* pixels);
    void glGetTexLevelParameterfv(GLenum target, GLint level, GLenum pname, GLfloat* params);
    void glGetTexLevelParameteriv(GLenum target, GLint level, GLenum pname, GLint* params);
    void glGetTexParameterfv(GLenum target, GLenum pname, GLfloat* params);
    void glGetTexParameteriv(GLenum target, GLenum pname, GLint* params);
    void glHint(GLenum target, GLenum mode);
    GLboolean glIsEnabled(GLenum cap);
    void glLineWidth(GLfloat width);
    void glLogicOp(GLenum opcode);
    void glPixelStoref(GLenum pname, GLfloat param);
    void glPixelStorei(GLenum pname, GLint param);
    void glPointSize(GLfloat size);
    void glPolygonMode(GLenum face, GLenum mode);
    void glReadBuffer(GLenum src);
    void glReadPixels(GLint x, GLint y, GLsizei width, GLsizei height, GLenum format, GLenum type, void* pixels);
    void glScissor(GLint x, GLint y, GLsizei width, GLsizei height);
    void glStencilFunc(GLenum func, GLint ref, GLuint mask);
    void glStencilMask(GLuint mask);
    void glStencilOp(GLenum fail, GLenum zfail, GLenum zpass);
    void glTexImage1D(GLenum target, GLint level, GLint internalformat, GLsizei width, GLint border, GLenum format, GLenum type, const void* pixels);
    void glTexImage2D(GLenum target, GLint level, GLint internalformat, GLsizei width, GLsizei height, GLint border, GLenum format, GLenum type, const void* pixels);
    void glTexParameterf(GLenum target, GLenum pname, GLfloat param);
    void glTexParameterfv(GLenum target, GLenum pname, const GLfloat* params);
    void glTexParameteri(GLenum target, GLenum pname, GLint param);
    void glTexParameteriv(GLenum target, GLenum pname, const GLint* params);
    void glViewport(GLint x, GLint y, GLsizei width, GLsizei height);

    //
    // GL_VERSION_1_1
    //

    void glBindTexture(GLenum target, GLuint texture);
    void glCopyTexImage1D(GLenum target, GLint level, GLenum internalformat, GLint x, GLint y, GLsizei width, GLint border);
    void glCopyTexImage2D(GLenum target, GLint level, GLenum internalformat, GLint x, GLint y, GLsizei width, GLsizei height, GLint border);
    void glCopyTexSubImage1D(GLenum target, GLint level, GLint xoffset, GLint x, GLint y, GLsizei width);
    void glCopyTexSubImage2D(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint x, GLint y, GLsizei width, GLsizei height);
    void glDeleteTextures(GLsizei n, const GLuint* textures);
    void glDrawArrays(GLenum mode, GLint first, GLsizei count);
    void glDrawElements(GLenum mode, GLsizei count, GLenum type, const void* indices);
    void glGenTextures(GLsizei n, GLuint* textures);
    void glGetPointerv(GLenum pname, void** params);
    GLboolean glIsTexture(GLuint texture);
    void glPolygonOffset(GLfloat factor, GLfloat units);
    void glTexSubImage1D(GLenum target, GLint level, GLint xoffset, GLsizei width, GLenum format, GLenum type, const void* pixels);
    void glTexSubImage2D(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLsizei width, GLsizei height, GLenum format, GLenum type, const void* pixels);

    //
    // GL_VERSION_1_2
    //

    void glDrawRangeElements(GLenum mode, GLuint start, GLuint end, GLsizei count, GLenum type, const void* indices);
    void glTexImage3D(GLenum target, GLint level, GLint internalformat, GLsizei width, GLsizei height, GLsizei depth, GLint border, GLenum format, GLenum type, const void* pixels);
    void glTexSubImage3D(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLsizei width, GLsizei height, GLsizei depth, GLenum format, GLenum type, const void* pixels);
    void glCopyTexSubImage3D(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLint x, GLint y, GLsizei width, GLsizei height);

    //
    // GL_VERSION_1_3
    //

    void glActiveTexture(GLenum texture);
    void glSampleCoverage(GLfloat value, GLboolean invert);
    void glCompressedTexImage3D(GLenum target, GLint level, GLenum internalformat, GLsizei width, GLsizei height, GLsizei depth, GLint border, GLsizei imageSize, const void* data);
    void glCompressedTexImage2D(GLenum target, GLint level, GLenum internalformat, GLsizei width, GLsizei height, GLint border, GLsizei imageSize, const void* data);
    void glCompressedTexImage1D(GLenum target, GLint level, GLenum internalformat, GLsizei width, GLint border, GLsizei imageSize, const void* data);
    void glCompressedTexSubImage3D(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLsizei width, GLsizei height, GLsizei depth, GLenum format, GLsizei imageSize, const void* data);
    void glCompressedTexSubImage2D(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLsizei width, GLsizei height, GLenum format, GLsizei imageSize, const void* data);
    void glCompressedTexSubImage1D(GLenum target, GLint level, GLint xoffset, GLsizei width, GLenum format, GLsizei imageSize, const void* data);
    void glGetCompressedTexImage(GLenum target, GLint level, void* img);

    //
    // GL_VERSION_1_4
    //

    void glBlendFuncSeparate(GLenum sfactorRGB, GLenum dfactorRGB, GLenum sfactorAlpha, GLenum dfactorAlpha);
    void glMultiDrawArrays(GLenum mode, const GLint* first, const GLsizei* count, GLsizei drawcount);
    void glMultiDrawElements(GLenum mode, const GLsizei* count, GLenum type, const void* const* indices, GLsizei drawcount);
    void glPointParameterf(GLenum pname, GLfloat param);
    void glPointParameterfv(GLenum pname, const GLfloat* params);
    void glPointParameteri(GLenum pname, GLint param);
    void glPointParameteriv(GLenum pname, const GLint* params);
    void glBlendColor(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha);
    void glBlendEquation(GLenum mode);

    //
    // GL_VERSION_1_5
    //

    void glGenQueries(GLsizei n, GLuint* ids);
    void glDeleteQueries(GLsizei n, const GLuint* ids);
    GLboolean glIsQuery(GLuint id);
    void glBeginQuery(GLenum target, GLuint id);
    void glEndQuery(GLenum target);
    void glGetQueryiv(GLenum target, GLenum pname, GLint* params);
    void glGetQueryObjectiv(GLuint id, GLenum pname, GLint* params);
    void glGetQueryObjectuiv(GLuint id, GLenum pname, GLuint* params);
    void glBindBuffer(GLenum target, GLuint buffer);
    void glDeleteBuffers(GLsizei n, const GLuint* buffers);
    void glGenBuffers(GLsizei n, GLuint* buffers);
    GLboolean glIsBuffer(GLuint buffer);
    void glBufferData(GLenum target, GLsizeiptr size, const void* data, GLenum usage);
    void glBufferSubData(GLenum target, GLintptr offset, GLsizeiptr size, const void* data);
    void glGetBufferSubData(GLenum target, GLintptr offset, GLsizeiptr size, void* data);
    void* glMapBuffer(GLenum target, GLenum access);
    GLboolean glUnmapBuffer(GLenum target);
    void glGetBufferParameteriv(GLenum target, GLenum pname, GLint* params);
    void glGetBufferPointerv(GLenum target, GLenum pname, void** params);

    //
    // GL_VERSION_2_0
    //

    void glBlendEquationSeparate(GLenum modeRGB, GLenum modeAlpha);
    void glDrawBuffers(GLsizei n, const GLenum* bufs);
    void glStencilOpSeparate(GLenum face, GLenum sfail, GLenum dpfail, GLenum dppass);
    void glStencilFuncSeparate(GLenum face, GLenum func, GLint ref, GLuint mask);
    void glStencilMaskSeparate(GLenum face, GLuint mask);
    void glAttachShader(GLuint program, GLuint shader);
    void glBindAttribLocation(GLuint program, GLuint index, const GLchar* name);
    void glCompileShader(GLuint shader);
    GLuint glCreateProgram(void);
    GLuint glCreateShader(GLenum type);
    void glDeleteProgram(GLuint program);
    void glDeleteShader(GLuint shader);
    void glDetachShader(GLuint program, GLuint shader);
    void glDisableVertexAttribArray(GLuint index);
    void glEnableVertexAttribArray(GLuint index);
    void glGetActiveAttrib(GLuint program, GLuint index, GLsizei bufSize, GLsizei* length, GLint* size, GLenum* type, GLchar* name);
    void glGetActiveUniform(GLuint program, GLuint index, GLsizei bufSize, GLsizei* length, GLint* size, GLenum* type, GLchar* name);
    void glGetAttachedShaders(GLuint program, GLsizei maxCount, GLsizei* count, GLuint* shaders);
    GLint glGetAttribLocation(GLuint program, const GLchar* name);
    void glGetProgramiv(GLuint program, GLenum pname, GLint* params);
    void glGetProgramInfoLog(GLuint program, GLsizei bufSize, GLsizei* length, GLchar* infoLog);
    void glGetShaderiv(GLuint shader, GLenum pname, GLint* params);
    void glGetShaderInfoLog(GLuint shader, GLsizei bufSize, GLsizei* length, GLchar* infoLog);
    void glGetShaderSource(GLuint shader, GLsizei bufSize, GLsizei* length, GLchar* source);
    GLint glGetUniformLocation(GLuint program, const GLchar* name);
    void glGetUniformfv(GLuint program, GLint location, GLfloat* params);
    void glGetUniformiv(GLuint program, GLint location, GLint* params);
    void glGetVertexAttribdv(GLuint index, GLenum pname, GLdouble* params);
    void glGetVertexAttribfv(GLuint index, GLenum pname, GLfloat* params);
    void glGetVertexAttribiv(GLuint index, GLenum pname, GLint* params);
    void glGetVertexAttribPointerv(GLuint index, GLenum pname, void** pointer);
    GLboolean glIsProgram(GLuint program);
    GLboolean glIsShader(GLuint shader);
    void glLinkProgram(GLuint program);
    void glShaderSource(GLuint shader, GLsizei count, const GLchar* const* string, const GLint* length);
    void glUseProgram(GLuint program);
    void glUniform1f(GLint location, GLfloat v0);
    void glUniform2f(GLint location, GLfloat v0, GLfloat v1);
    void glUniform3f(GLint location, GLfloat v0, GLfloat v1, GLfloat v2);
    void glUniform4f(GLint location, GLfloat v0, GLfloat v1, GLfloat v2, GLfloat v3);
    void glUniform1i(GLint location, GLint v0);
    void glUniform2i(GLint location, GLint v0, GLint v1);
    void glUniform3i(GLint location, GLint v0, GLint v1, GLint v2);
    void glUniform4i(GLint location, GLint v0, GLint v1, GLint v2, GLint v3);
    void glUniform1fv(GLint location, GLsizei count, const GLfloat* value);
    void glUniform2fv(GLint location, GLsizei count, const GLfloat* value);
    void glUniform3fv(GLint location, GLsizei count, const GLfloat* value);
    void glUniform4fv(GLint location, GLsizei count, const GLfloat* value);
    void glUniform1iv(GLint location, GLsizei count, const GLint* value);
    void glUniform2iv(GLint location, GLsizei count, const GLint* value);
    void glUniform3iv(GLint location, GLsizei count, const GLint* value);
    void glUniform4iv(GLint location, GLsizei count, const GLint* value);
    void glUniformMatrix2fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat* value);
    void glUniformMatrix3fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat* value);
    void glUniformMatrix4fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat* value);
    void glValidateProgram(GLuint program);
    void glVertexAttrib1d(GLuint index, GLdouble x);
    void glVertexAttrib1dv(GLuint index, const GLdouble* v);
    void glVertexAttrib1f(GLuint index, GLfloat x);
    void glVertexAttrib1fv(GLuint index, const GLfloat* v);
    void glVertexAttrib1s(GLuint index, GLshort x);
    void glVertexAttrib1sv(GLuint index, const GLshort* v);
    void glVertexAttrib2d(GLuint index, GLdouble x, GLdouble y);
    void glVertexAttrib2dv(GLuint index, const GLdouble* v);
    void glVertexAttrib2f(GLuint index, GLfloat x, GLfloat y);
    void glVertexAttrib2fv(GLuint index, const GLfloat* v);
    void glVertexAttrib2s(GLuint index, GLshort x, GLshort y);
    void glVertexAttrib2sv(GLuint index, const GLshort* v);
    void glVertexAttrib3d(GLuint index, GLdouble x, GLdouble y, GLdouble z);
    void glVertexAttrib3dv(GLuint index, const GLdouble* v);
    void glVertexAttrib3f(GLuint index, GLfloat x, GLfloat y, GLfloat z);
    void glVertexAttrib3fv(GLuint index, const GLfloat* v);
    void glVertexAttrib3s(GLuint index, GLshort x, GLshort y, GLshort z);
    void glVertexAttrib3sv(GLuint index, const GLshort* v);
    void glVertexAttrib4Nbv(GLuint index, const GLbyte* v);
    void glVertexAttrib4Niv(GLuint index, const GLint* v);
    void glVertexAttrib4Nsv(GLuint index, const GLshort* v);
    void glVertexAttrib4Nub(GLuint index, GLubyte x, GLubyte y, GLubyte z, GLubyte w);
    void glVertexAttrib4Nubv(GLuint index, const GLubyte* v);
    void glVertexAttrib4Nuiv(GLuint index, const GLuint* v);
    void glVertexAttrib4Nusv(GLuint index, const GLushort* v);
    void glVertexAttrib4bv(GLuint index, const GLbyte* v);
    void glVertexAttrib4d(GLuint index, GLdouble x, GLdouble y, GLdouble z, GLdouble w);
    void glVertexAttrib4dv(GLuint index, const GLdouble* v);
    void glVertexAttrib4f(GLuint index, GLfloat x, GLfloat y, GLfloat z, GLfloat w);
    void glVertexAttrib4fv(GLuint index, const GLfloat* v);
    void glVertexAttrib4iv(GLuint index, const GLint* v);
    void glVertexAttrib4s(GLuint index, GLshort x, GLshort y, GLshort z, GLshort w);
    void glVertexAttrib4sv(GLuint index, const GLshort* v);
    void glVertexAttrib4ubv(GLuint index, const GLubyte* v);
    void glVertexAttrib4uiv(GLuint index, const GLuint* v);
    void glVertexAttrib4usv(GLuint index, const GLushort* v);
    void glVertexAttribPointer(GLuint index, GLint size, GLenum type, GLboolean normalized, GLsizei stride, const void* pointer);

    //
    // GL_VERSION_2_1
    //

    void glUniformMatrix2x3fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat* value);
    void glUniformMatrix3x2fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat* value);
    void glUniformMatrix2x4fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat* value);
    void glUniformMatrix4x2fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat* value);
    void glUniformMatrix3x4fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat* value);
    void glUniformMatrix4x3fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat* value);

    //
    // GL_VERSION_3_0
    //

    void glColorMaski(GLuint index, GLboolean r, GLboolean g, GLboolean b, GLboolean a);
    void glGetBooleani_v(GLenum target, GLuint index, GLboolean* data);
    void glGetIntegeri_v(GLenum target, GLuint index, GLint* data);
    void glEnablei(GLenum target, GLuint index);
    void glDisablei(GLenum target, GLuint index);
    GLboolean glIsEnabledi(GLenum target, GLuint index);
    void glBeginTransformFeedback(GLenum primitiveMode);
    void glEndTransformFeedback(void);
    void glBindBufferRange(GLenum target, GLuint index, GLuint buffer, GLintptr offset, GLsizeiptr size);
    void glBindBufferBase(GLenum target, GLuint index, GLuint buffer);
    void glTransformFeedbackVaryings(GLuint program, GLsizei count, const GLchar* const* varyings, GLenum bufferMode);
    void glGetTransformFeedbackVarying(GLuint program, GLuint index, GLsizei bufSize, GLsizei* length, GLsizei* size, GLenum* type, GLchar* name);
    void glClampColor(GLenum target, GLenum clamp);
    void glBeginConditionalRender(GLuint id, GLenum mode);
    void glEndConditionalRender(void);
    void glVertexAttribIPointer(GLuint index, GLint size, GLenum type, GLsizei stride, const void* pointer);
    void glGetVertexAttribIiv(GLuint index, GLenum pname, GLint* params);
    void glGetVertexAttribIuiv(GLuint index, GLenum pname, GLuint* params);
    void glVertexAttribI1i(GLuint index, GLint x);
    void glVertexAttribI2i(GLuint index, GLint x, GLint y);
    void glVertexAttribI3i(GLuint index, GLint x, GLint y, GLint z);
    void glVertexAttribI4i(GLuint index, GLint x, GLint y, GLint z, GLint w);
    void glVertexAttribI1ui(GLuint index, GLuint x);
    void glVertexAttribI2ui(GLuint index, GLuint x, GLuint y);
    void glVertexAttribI3ui(GLuint index, GLuint x, GLuint y, GLuint z);
    void glVertexAttribI4ui(GLuint index, GLuint x, GLuint y, GLuint z, GLuint w);
    void glVertexAttribI1iv(GLuint index, const GLint* v);
    void glVertexAttribI2iv(GLuint index, const GLint* v);
    void glVertexAttribI3iv(GLuint index, const GLint* v);
    void glVertexAttribI4iv(GLuint index, const GLint* v);
    void glVertexAttribI1uiv(GLuint index, const GLuint* v);
    void glVertexAttribI2uiv(GLuint index, const GLuint* v);
    void glVertexAttribI3uiv(GLuint index, const GLuint* v);
    void glVertexAttribI4uiv(GLuint index, const GLuint* v);
    void glVertexAttribI4bv(GLuint index, const GLbyte* v);
    void glVertexAttribI4sv(GLuint index, const GLshort* v);
    void glVertexAttribI4ubv(GLuint index, const GLubyte* v);
    void glVertexAttribI4usv(GLuint index, const GLushort* v);
    void glGetUniformuiv(GLuint program, GLint location, GLuint* params);
    void glBindFragDataLocation(GLuint program, GLuint color, const GLchar* name);
    GLint glGetFragDataLocation(GLuint program, const GLchar* name);
    void glUniform1ui(GLint location, GLuint v0);
    void glUniform2ui(GLint location, GLuint v0, GLuint v1);
    void glUniform3ui(GLint location, GLuint v0, GLuint v1, GLuint v2);
    void glUniform4ui(GLint location, GLuint v0, GLuint v1, GLuint v2, GLuint v3);
    void glUniform1uiv(GLint location, GLsizei count, const GLuint* value);
    void glUniform2uiv(GLint location, GLsizei count, const GLuint* value);
    void glUniform3uiv(GLint location, GLsizei count, const GLuint* value);
    void glUniform4uiv(GLint location, GLsizei count, const GLuint* value);
    void glTexParameterIiv(GLenum target, GLenum pname, const GLint* params);
    void glTexParameterIuiv(GLenum target, GLenum pname, const GLuint* params);
    void glGetTexParameterIiv(GLenum target, GLenum pname, GLint* params);
    void glGetTexParameterIuiv(GLenum target, GLenum pname, GLuint* params);
    void glClearBufferiv(GLenum buffer, GLint drawbuffer, const GLint* value);
    void glClearBufferuiv(GLenum buffer, GLint drawbuffer, const GLuint* value);
    void glClearBufferfv(GLenum buffer, GLint drawbuffer, const GLfloat* value);
    void glClearBufferfi(GLenum buffer, GLint drawbuffer, GLfloat depth, GLint stencil);
    const GLubyte* glGetStringi(GLenum name, GLuint index);
    GLboolean glIsRenderbuffer(GLuint renderbuffer);
    void glBindRenderbuffer(GLenum target, GLuint renderbuffer);
    void glDeleteRenderbuffers(GLsizei n, const GLuint* renderbuffers);
    void glGenRenderbuffers(GLsizei n, GLuint* renderbuffers);
    void glRenderbufferStorage(GLenum target, GLenum internalformat, GLsizei width, GLsizei height);
    void glGetRenderbufferParameteriv(GLenum target, GLenum pname, GLint* params);
    GLboolean glIsFramebuffer(GLuint framebuffer);
    void glBindFramebuffer(GLenum target, GLuint framebuffer);
    void glDeleteFramebuffers(GLsizei n, const GLuint* framebuffers);
    void glGenFramebuffers(GLsizei n, GLuint* framebuffers);
    GLenum glCheckFramebufferStatus(GLenum target);
    void glFramebufferTexture1D(GLenum target, GLenum attachment, GLenum textarget, GLuint texture, GLint level);
    void glFramebufferTexture2D(GLenum target, GLenum attachment, GLenum textarget, GLuint texture, GLint level);
    void glFramebufferTexture3D(GLenum target, GLenum attachment, GLenum textarget, GLuint texture, GLint level, GLint zoffset);
    void glFramebufferRenderbuffer(GLenum target, GLenum attachment, GLenum renderbuffertarget, GLuint renderbuffer);
    void glGetFramebufferAttachmentParameteriv(GLenum target, GLenum attachment, GLenum pname, GLint* params);
    void glGenerateMipmap(GLenum target);
    void glBlitFramebuffer(GLint srcX0, GLint srcY0, GLint srcX1, GLint srcY1, GLint dstX0, GLint dstY0, GLint dstX1, GLint dstY1, GLbitfield mask, GLenum filter);
    void glRenderbufferStorageMultisample(GLenum target, GLsizei samples, GLenum internalformat, GLsizei width, GLsizei height);
    void glFramebufferTextureLayer(GLenum target, GLenum attachment, GLuint texture, GLint level, GLint layer);
    void* glMapBufferRange(GLenum target, GLintptr offset, GLsizeiptr length, GLbitfield access);
    void glFlushMappedBufferRange(GLenum target, GLintptr offset, GLsizeiptr length);
    void glBindVertexArray(GLuint array);
    void glDeleteVertexArrays(GLsizei n, const GLuint* arrays);
    void glGenVertexArrays(GLsizei n, GLuint* arrays);
    GLboolean glIsVertexArray(GLuint array);

    //
    // GL_VERSION_3_1
    //

    void glDrawArraysInstanced(GLenum mode, GLint first, GLsizei count, GLsizei instancecount);
    void glDrawElementsInstanced(GLenum mode, GLsizei count, GLenum type, const void* indices, GLsizei instancecount);
    void glTexBuffer(GLenum target, GLenum internalformat, GLuint buffer);
    void glPrimitiveRestartIndex(GLuint index);
    void glCopyBufferSubData(GLenum readTarget, GLenum writeTarget, GLintptr readOffset, GLintptr writeOffset, GLsizeiptr size);
    void glGetUniformIndices(GLuint program, GLsizei uniformCount, const GLchar* const* uniformNames, GLuint* uniformIndices);
    void glGetActiveUniformsiv(GLuint program, GLsizei uniformCount, const GLuint* uniformIndices, GLenum pname, GLint* params);
    void glGetActiveUniformName(GLuint program, GLuint uniformIndex, GLsizei bufSize, GLsizei* length, GLchar* uniformName);
    GLuint glGetUniformBlockIndex(GLuint program, const GLchar* uniformBlockName);
    void glGetActiveUniformBlockiv(GLuint program, GLuint uniformBlockIndex, GLenum pname, GLint* params);
    void glGetActiveUniformBlockName(GLuint program, GLuint uniformBlockIndex, GLsizei bufSize, GLsizei* length, GLchar* uniformBlockName);
    void glUniformBlockBinding(GLuint program, GLuint uniformBlockIndex, GLuint uniformBlockBinding);

    //
    // GL_VERSION_3_2
    //

    void glDrawElementsBaseVertex(GLenum mode, GLsizei count, GLenum type, const void* indices, GLint basevertex);
    void glDrawRangeElementsBaseVertex(GLenum mode, GLuint start, GLuint end, GLsizei count, GLenum type, const void* indices, GLint basevertex);
    void glDrawElementsInstancedBaseVertex(GLenum mode, GLsizei count, GLenum type, const void* indices, GLsizei instancecount, GLint basevertex);
    void glMultiDrawElementsBaseVertex(GLenum mode, const GLsizei* count, GLenum type, const void* const* indices, GLsizei drawcount, const GLint* basevertex);
    void glProvokingVertex(GLenum mode);
    GLsync glFenceSync(GLenum condition, GLbitfield flags);
    GLboolean glIsSync(GLsync sync);
    void glDeleteSync(GLsync sync);
    GLenum glClientWaitSync(GLsync sync, GLbitfield flags, GLuint64 timeout);
    void glWaitSync(GLsync sync, GLbitfield flags, GLuint64 timeout);
    void glGetInteger64v(GLenum pname, GLint64* data);
    void glGetSynciv(GLsync sync, GLenum pname, GLsizei count, GLsizei* length, GLint* values);
    void glGetInteger64i_v(GLenum target, GLuint index, GLint64* data);
    void glGetBufferParameteri64v(GLenum target, GLenum pname, GLint64* params);
    void glFramebufferTexture(GLenum target, GLenum attachment, GLuint texture, GLint level);
    void glTexImage2DMultisample(GLenum target, GLsizei samples, GLenum internalformat, GLsizei width, GLsizei height, GLboolean fixedsamplelocations);
    void glTexImage3DMultisample(GLenum target, GLsizei samples, GLenum internalformat, GLsizei width, GLsizei height, GLsizei depth, GLboolean fixedsamplelocations);
    void glGetMultisamplefv(GLenum pname, GLuint index, GLfloat* val);
    void glSampleMaski(GLuint maskNumber, GLbitfield mask);

    //
    // GL_VERSION_3_3
    //

    void glBindFragDataLocationIndexed(GLuint program, GLuint colorNumber, GLuint index, const GLchar* name);
    GLint glGetFragDataIndex(GLuint program, const GLchar* name);
    void glGenSamplers(GLsizei count, GLuint* samplers);
    void glDeleteSamplers(GLsizei count, const GLuint* samplers);
    GLboolean glIsSampler(GLuint sampler);
    void glBindSampler(GLuint unit, GLuint sampler);
    void glSamplerParameteri(GLuint sampler, GLenum pname, GLint param);
    void glSamplerParameteriv(GLuint sampler, GLenum pname, const GLint* param);
    void glSamplerParameterf(GLuint sampler, GLenum pname, GLfloat param);
    void glSamplerParameterfv(GLuint sampler, GLenum pname, const GLfloat* param);
    void glSamplerParameterIiv(GLuint sampler, GLenum pname, const GLint* param);
    void glSamplerParameterIuiv(GLuint sampler, GLenum pname, const GLuint* param);
    void glGetSamplerParameteriv(GLuint sampler, GLenum pname, GLint* params);
    void glGetSamplerParameterIiv(GLuint sampler, GLenum pname, GLint* params);
    void glGetSamplerParameterfv(GLuint sampler, GLenum pname, GLfloat* params);
    void glGetSamplerParameterIuiv(GLuint sampler, GLenum pname, GLuint* params);
    void glQueryCounter(GLuint id, GLenum target);
    void glGetQueryObjecti64v(GLuint id, GLenum pname, GLint64* params);
    void glGetQueryObjectui64v(GLuint id, GLenum pname, GLuint64* params);
    void glVertexAttribDivisor(GLuint index, GLuint divisor);
    void glVertexAttribP1ui(GLuint index, GLenum type, GLboolean normalized, GLuint value);
    void glVertexAttribP1uiv(GLuint index, GLenum type, GLboolean normalized, const GLuint* value);
    void glVertexAttribP2ui(GLuint index, GLenum type, GLboolean normalized, GLuint value);
    void glVertexAttribP2uiv(GLuint index, GLenum type, GLboolean normalized, const GLuint* value);
    void glVertexAttribP3ui(GLuint index, GLenum type, GLboolean normalized, GLuint value);
    void glVertexAttribP3uiv(GLuint index, GLenum type, GLboolean normalized, const GLuint* value);
    void glVertexAttribP4ui(GLuint index, GLenum type, GLboolean normalized, GLuint value);
    void glVertexAttribP4uiv(GLuint index, GLenum type, GLboolean normalized, const GLuint* value);

    //
    // GL_VERSION_4_0
    //

    void glMinSampleShading(GLfloat value);
    void glBlendEquationi(GLuint buf, GLenum mode);
    void glBlendEquationSeparatei(GLuint buf, GLenum modeRGB, GLenum modeAlpha);
    void glBlendFunci(GLuint buf, GLenum src, GLenum dst);
    void glBlendFuncSeparatei(GLuint buf, GLenum srcRGB, GLenum dstRGB, GLenum srcAlpha, GLenum dstAlpha);
    void glDrawArraysIndirect(GLenum mode, const void* indirect);
    void glDrawElementsIndirect(GLenum mode, GLenum type, const void* indirect);
    void glUniform1d(GLint location, GLdouble x);
    void glUniform2d(GLint location, GLdouble x, GLdouble y);
    void glUniform3d(GLint location, GLdouble x, GLdouble y, GLdouble z);
    void glUniform4d(GLint location, GLdouble x, GLdouble y, GLdouble z, GLdouble w);
    void glUniform1dv(GLint location, GLsizei count, const GLdouble* value);
    void glUniform2dv(GLint location, GLsizei count, const GLdouble* value);
    void glUniform3dv(GLint location, GLsizei count, const GLdouble* value);
    void glUniform4dv(GLint location, GLsizei count, const GLdouble* value);
    void glUniformMatrix2dv(GLint location, GLsizei count, GLboolean transpose, const GLdouble* value);
    void glUniformMatrix3dv(GLint location, GLsizei count, GLboolean transpose, const GLdouble* value);
    void glUniformMatrix4dv(GLint location, GLsizei count, GLboolean transpose, const GLdouble* value);
    void glUniformMatrix2x3dv(GLint location, GLsizei count, GLboolean transpose, const GLdouble* value);
    void glUniformMatrix2x4dv(GLint location, GLsizei count, GLboolean transpose, const GLdouble* value);
    void glUniformMatrix3x2dv(GLint location, GLsizei count, GLboolean transpose, const GLdouble* value);
    void glUniformMatrix3x4dv(GLint location, GLsizei count, GLboolean transpose, const GLdouble* value);
    void glUniformMatrix4x2dv(GLint location, GLsizei count, GLboolean transpose, const GLdouble* value);
    void glUniformMatrix4x3dv(GLint location, GLsizei count, GLboolean transpose, const GLdouble* value);
    void glGetUniformdv(GLuint program, GLint location, GLdouble* params);
    GLint glGetSubroutineUniformLocation(GLuint program, GLenum shadertype, const GLchar* name);
    GLuint glGetSubroutineIndex(GLuint program, GLenum shadertype, const GLchar* name);
    void glGetActiveSubroutineUniformiv(GLuint program, GLenum shadertype, GLuint index, GLenum pname, GLint* values);
    void glGetActiveSubroutineUniformName(GLuint program, GLenum shadertype, GLuint index, GLsizei bufSize, GLsizei* length, GLchar* name);
    void glGetActiveSubroutineName(GLuint program, GLenum shadertype, GLuint index, GLsizei bufSize, GLsizei* length, GLchar* name);
    void glUniformSubroutinesuiv(GLenum shadertype, GLsizei count, const GLuint* indices);
    void glGetUniformSubroutineuiv(GLenum shadertype, GLint location, GLuint* params);
    void glGetProgramStageiv(GLuint program, GLenum shadertype, GLenum pname, GLint* values);
    void glPatchParameteri(GLenum pname, GLint value);
    void glPatchParameterfv(GLenum pname, const GLfloat* values);
    void glBindTransformFeedback(GLenum target, GLuint id);
    void glDeleteTransformFeedbacks(GLsizei n, const GLuint* ids);
    void glGenTransformFeedbacks(GLsizei n, GLuint* ids);
    GLboolean glIsTransformFeedback(GLuint id);
    void glPauseTransformFeedback(void);
    void glResumeTransformFeedback(void);
    void glDrawTransformFeedback(GLenum mode, GLuint id);
    void glDrawTransformFeedbackStream(GLenum mode, GLuint id, GLuint stream);
    void glBeginQueryIndexed(GLenum target, GLuint index, GLuint id);
    void glEndQueryIndexed(GLenum target, GLuint index);
    void glGetQueryIndexediv(GLenum target, GLuint index, GLenum pname, GLint* params);

    //
    // GL_VERSION_4_1
    //

    void glReleaseShaderCompiler(void);
    void glShaderBinary(GLsizei count, const GLuint* shaders, GLenum binaryFormat, const void* binary, GLsizei length);
    void glGetShaderPrecisionFormat(GLenum shadertype, GLenum precisiontype, GLint* range, GLint* precision);
    void glDepthRangef(GLfloat n, GLfloat f);
    void glClearDepthf(GLfloat d);
    void glGetProgramBinary(GLuint program, GLsizei bufSize, GLsizei* length, GLenum* binaryFormat, void* binary);
    void glProgramBinary(GLuint program, GLenum binaryFormat, const void* binary, GLsizei length);
    void glProgramParameteri(GLuint program, GLenum pname, GLint value);
    void glUseProgramStages(GLuint pipeline, GLbitfield stages, GLuint program);
    void glActiveShaderProgram(GLuint pipeline, GLuint program);
    GLuint glCreateShaderProgramv(GLenum type, GLsizei count, const GLchar* const* strings);
    void glBindProgramPipeline(GLuint pipeline);
    void glDeleteProgramPipelines(GLsizei n, const GLuint* pipelines);
    void glGenProgramPipelines(GLsizei n, GLuint* pipelines);
    GLboolean glIsProgramPipeline(GLuint pipeline);
    void glGetProgramPipelineiv(GLuint pipeline, GLenum pname, GLint* params);
    void glProgramUniform1i(GLuint program, GLint location, GLint v0);
    void glProgramUniform1iv(GLuint program, GLint location, GLsizei count, const GLint* value);
    void glProgramUniform1f(GLuint program, GLint location, GLfloat v0);
    void glProgramUniform1fv(GLuint program, GLint location, GLsizei count, const GLfloat* value);
    void glProgramUniform1d(GLuint program, GLint location, GLdouble v0);
    void glProgramUniform1dv(GLuint program, GLint location, GLsizei count, const GLdouble* value);
    void glProgramUniform1ui(GLuint program, GLint location, GLuint v0);
    void glProgramUniform1uiv(GLuint program, GLint location, GLsizei count, const GLuint* value);
    void glProgramUniform2i(GLuint program, GLint location, GLint v0, GLint v1);
    void glProgramUniform2iv(GLuint program, GLint location, GLsizei count, const GLint* value);
    void glProgramUniform2f(GLuint program, GLint location, GLfloat v0, GLfloat v1);
    void glProgramUniform2fv(GLuint program, GLint location, GLsizei count, const GLfloat* value);
    void glProgramUniform2d(GLuint program, GLint location, GLdouble v0, GLdouble v1);
    void glProgramUniform2dv(GLuint program, GLint location, GLsizei count, const GLdouble* value);
    void glProgramUniform2ui(GLuint program, GLint location, GLuint v0, GLuint v1);
    void glProgramUniform2uiv(GLuint program, GLint location, GLsizei count, const GLuint* value);
    void glProgramUniform3i(GLuint program, GLint location, GLint v0, GLint v1, GLint v2);
    void glProgramUniform3iv(GLuint program, GLint location, GLsizei count, const GLint* value);
    void glProgramUniform3f(GLuint program, GLint location, GLfloat v0, GLfloat v1, GLfloat v2);
    void glProgramUniform3fv(GLuint program, GLint location, GLsizei count, const GLfloat* value);
    void glProgramUniform3d(GLuint program, GLint location, GLdouble v0, GLdouble v1, GLdouble v2);
    void glProgramUniform3dv(GLuint program, GLint location, GLsizei count, const GLdouble* value);
    void glProgramUniform3ui(GLuint program, GLint location, GLuint v0, GLuint v1, GLuint v2);
    void glProgramUniform3uiv(GLuint program, GLint location, GLsizei count, const GLuint* value);
    void glProgramUniform4i(GLuint program, GLint location, GLint v0, GLint v1, GLint v2, GLint v3);
    void glProgramUniform4iv(GLuint program, GLint location, GLsizei count, const GLint* value);
    void glProgramUniform4f(GLuint program, GLint location, GLfloat v0, GLfloat v1, GLfloat v2, GLfloat v3);
    void glProgramUniform4fv(GLuint program, GLint location, GLsizei count, const GLfloat* value);
    void glProgramUniform4d(GLuint program, GLint location, GLdouble v0, GLdouble v1, GLdouble v2, GLdouble v3);
    void glProgramUniform4dv(GLuint program, GLint location, GLsizei count, const GLdouble* value);
    void glProgramUniform4ui(GLuint program, GLint location, GLuint v0, GLuint v1, GLuint v2, GLuint v3);
    void glProgramUniform4uiv(GLuint program, GLint location, GLsizei count, const GLuint* value);
    void glProgramUniformMatrix2fv(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat* value);
    void glProgramUniformMatrix3fv(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat* value);
    void glProgramUniformMatrix4fv(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat* value);
    void glProgramUniformMatrix2dv(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLdouble* value);
    void glProgramUniformMatrix3dv(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLdouble* value);
    void glProgramUniformMatrix4dv(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLdouble* value);
    void glProgramUniformMatrix2x3fv(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat* value);
    void glProgramUniformMatrix3x2fv(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat* value);
    void glProgramUniformMatrix2x4fv(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat* value);
    void glProgramUniformMatrix4x2fv(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat* value);
    void glProgramUniformMatrix3x4fv(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat* value);
    void glProgramUniformMatrix4x3fv(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat* value);
    void glProgramUniformMatrix2x3dv(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLdouble* value);
    void glProgramUniformMatrix3x2dv(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLdouble* value);
    void glProgramUniformMatrix2x4dv(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLdouble* value);
    void glProgramUniformMatrix4x2dv(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLdouble* value);
    void glProgramUniformMatrix3x4dv(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLdouble* value);
    void glProgramUniformMatrix4x3dv(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLdouble* value);
    void glValidateProgramPipeline(GLuint pipeline);
    void glGetProgramPipelineInfoLog(GLuint pipeline, GLsizei bufSize, GLsizei* length, GLchar* infoLog);
    void glVertexAttribL1d(GLuint index, GLdouble x);
    void glVertexAttribL2d(GLuint index, GLdouble x, GLdouble y);
    void glVertexAttribL3d(GLuint index, GLdouble x, GLdouble y, GLdouble z);
    void glVertexAttribL4d(GLuint index, GLdouble x, GLdouble y, GLdouble z, GLdouble w);
    void glVertexAttribL1dv(GLuint index, const GLdouble* v);
    void glVertexAttribL2dv(GLuint index, const GLdouble* v);
    void glVertexAttribL3dv(GLuint index, const GLdouble* v);
    void glVertexAttribL4dv(GLuint index, const GLdouble* v);
    void glVertexAttribLPointer(GLuint index, GLint size, GLenum type, GLsizei stride, const void* pointer);
    void glGetVertexAttribLdv(GLuint index, GLenum pname, GLdouble* params);
    void glViewportArrayv(GLuint first, GLsizei count, const GLfloat* v);
    void glViewportIndexedf(GLuint index, GLfloat x, GLfloat y, GLfloat w, GLfloat h);
    void glViewportIndexedfv(GLuint index, const GLfloat* v);
    void glScissorArrayv(GLuint first, GLsizei count, const GLint* v);
    void glScissorIndexed(GLuint index, GLint left, GLint bottom, GLsizei width, GLsizei height);
    void glScissorIndexedv(GLuint index, const GLint* v);
    void glDepthRangeArrayv(GLuint first, GLsizei count, const GLdouble* v);
    void glDepthRangeIndexed(GLuint index, GLdouble n, GLdouble f);
    void glGetFloati_v(GLenum target, GLuint index, GLfloat* data);
    void glGetDoublei_v(GLenum target, GLuint index, GLdouble* data);

    //
    // GL_VERSION_4_2
    //

    void glDrawArraysInstancedBaseInstance(GLenum mode, GLint first, GLsizei count, GLsizei instancecount, GLuint baseinstance);
    void glDrawElementsInstancedBaseInstance(GLenum mode, GLsizei count, GLenum type, const void* indices, GLsizei instancecount, GLuint baseinstance);
    void glDrawElementsInstancedBaseVertexBaseInstance(GLenum mode, GLsizei count, GLenum type, const void* indices, GLsizei instancecount, GLint basevertex, GLuint baseinstance);
    void glGetInternalformativ(GLenum target, GLenum internalformat, GLenum pname, GLsizei count, GLint* params);
    void glGetActiveAtomicCounterBufferiv(GLuint program, GLuint bufferIndex, GLenum pname, GLint* params);
    void glBindImageTexture(GLuint unit, GLuint texture, GLint level, GLboolean layered, GLint layer, GLenum access, GLenum format);
    void glMemoryBarrier(GLbitfield barriers);
    void glTexStorage1D(GLenum target, GLsizei levels, GLenum internalformat, GLsizei width);
    void glTexStorage2D(GLenum target, GLsizei levels, GLenum internalformat, GLsizei width, GLsizei height);
    void glTexStorage3D(GLenum target, GLsizei levels, GLenum internalformat, GLsizei width, GLsizei height, GLsizei depth);
    void glDrawTransformFeedbackInstanced(GLenum mode, GLuint id, GLsizei instancecount);
    void glDrawTransformFeedbackStreamInstanced(GLenum mode, GLuint id, GLuint stream, GLsizei instancecount);

    //
    // GL_VERSION_4_3
    //

    void glClearBufferData(GLenum target, GLenum internalformat, GLenum format, GLenum type, const void* data);
    void glClearBufferSubData(GLenum target, GLenum internalformat, GLintptr offset, GLsizeiptr size, GLenum format, GLenum type, const void* data);
    void glDispatchCompute(GLuint num_groups_x, GLuint num_groups_y, GLuint num_groups_z);
    void glDispatchComputeIndirect(GLintptr indirect);
    void glCopyImageSubData(GLuint srcName, GLenum srcTarget, GLint srcLevel, GLint srcX, GLint srcY, GLint srcZ, GLuint dstName, GLenum dstTarget, GLint dstLevel, GLint dstX, GLint dstY, GLint dstZ, GLsizei srcWidth, GLsizei srcHeight, GLsizei srcDepth);
    void glFramebufferParameteri(GLenum target, GLenum pname, GLint param);
    void glGetFramebufferParameteriv(GLenum target, GLenum pname, GLint* params);
    void glGetInternalformati64v(GLenum target, GLenum internalformat, GLenum pname, GLsizei count, GLint64* params);
    void glInvalidateTexSubImage(GLuint texture, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLsizei width, GLsizei height, GLsizei depth);
    void glInvalidateTexImage(GLuint texture, GLint level);
    void glInvalidateBufferSubData(GLuint buffer, GLintptr offset, GLsizeiptr length);
    void glInvalidateBufferData(GLuint buffer);
    void glInvalidateFramebuffer(GLenum target, GLsizei numAttachments, const GLenum* attachments);
    void glInvalidateSubFramebuffer(GLenum target, GLsizei numAttachments, const GLenum* attachments, GLint x, GLint y, GLsizei width, GLsizei height);
    void glMultiDrawArraysIndirect(GLenum mode, const void* indirect, GLsizei drawcount, GLsizei stride);
    void glMultiDrawElementsIndirect(GLenum mode, GLenum type, const void* indirect, GLsizei drawcount, GLsizei stride);
    void glGetProgramInterfaceiv(GLuint program, GLenum programInterface, GLenum pname, GLint* params);
    GLuint glGetProgramResourceIndex(GLuint program, GLenum programInterface, const GLchar* name);
    void glGetProgramResourceName(GLuint program, GLenum programInterface, GLuint index, GLsizei bufSize, GLsizei* length, GLchar* name);
    void glGetProgramResourceiv(GLuint program, GLenum programInterface, GLuint index, GLsizei propCount, const GLenum* props, GLsizei count, GLsizei* length, GLint* params);
    GLint glGetProgramResourceLocation(GLuint program, GLenum programInterface, const GLchar* name);
    GLint glGetProgramResourceLocationIndex(GLuint program, GLenum programInterface, const GLchar* name);
    void glShaderStorageBlockBinding(GLuint program, GLuint storageBlockIndex, GLuint storageBlockBinding);
    void glTexBufferRange(GLenum target, GLenum internalformat, GLuint buffer, GLintptr offset, GLsizeiptr size);
    void glTexStorage2DMultisample(GLenum target, GLsizei samples, GLenum internalformat, GLsizei width, GLsizei height, GLboolean fixedsamplelocations);
    void glTexStorage3DMultisample(GLenum target, GLsizei samples, GLenum internalformat, GLsizei width, GLsizei height, GLsizei depth, GLboolean fixedsamplelocations);
    void glTextureView(GLuint texture, GLenum target, GLuint origtexture, GLenum internalformat, GLuint minlevel, GLuint numlevels, GLuint minlayer, GLuint numlayers);
    void glBindVertexBuffer(GLuint bindingindex, GLuint buffer, GLintptr offset, GLsizei stride);
    void glVertexAttribFormat(GLuint attribindex, GLint size, GLenum type, GLboolean normalized, GLuint relativeoffset);
    void glVertexAttribIFormat(GLuint attribindex, GLint size, GLenum type, GLuint relativeoffset);
    void glVertexAttribLFormat(GLuint attribindex, GLint size, GLenum type, GLuint relativeoffset);
    void glVertexAttribBinding(GLuint attribindex, GLuint bindingindex);
    void glVertexBindingDivisor(GLuint bindingindex, GLuint divisor);
    void glDebugMessageControl(GLenum source, GLenum type, GLenum severity, GLsizei count, const GLuint* ids, GLboolean enabled);
    void glDebugMessageInsert(GLenum source, GLenum type, GLuint id, GLenum severity, GLsizei length, const GLchar* buf);
    void glDebugMessageCallback(GLDEBUGPROC callback, const void* userParam);
    GLuint glGetDebugMessageLog(GLuint count, GLsizei bufSize, GLenum* sources, GLenum* types, GLuint* ids, GLenum* severities, GLsizei* lengths, GLchar* messageLog);
    void glPushDebugGroup(GLenum source, GLuint id, GLsizei length, const GLchar* message);
    void glPopDebugGroup(void);
    void glObjectLabel(GLenum identifier, GLuint name, GLsizei length, const GLchar* label);
    void glGetObjectLabel(GLenum identifier, GLuint name, GLsizei bufSize, GLsizei* length, GLchar* label);
    void glObjectPtrLabel(const void* ptr, GLsizei length, const GLchar* label);
    void glGetObjectPtrLabel(const void* ptr, GLsizei bufSize, GLsizei* length, GLchar* label);

    //
    // GL_VERSION_4_4
    //

    void glBufferStorage(GLenum target, GLsizeiptr size, const void* data, GLbitfield flags);
    void glClearTexImage(GLuint texture, GLint level, GLenum format, GLenum type, const void* data);
    void glClearTexSubImage(GLuint texture, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLsizei width, GLsizei height, GLsizei depth, GLenum format, GLenum type, const void* data);
    void glBindBuffersBase(GLenum target, GLuint first, GLsizei count, const GLuint* buffers);
    void glBindBuffersRange(GLenum target, GLuint first, GLsizei count, const GLuint* buffers, const GLintptr* offsets, const GLsizeiptr* sizes);
    void glBindTextures(GLuint first, GLsizei count, const GLuint* textures);
    void glBindSamplers(GLuint first, GLsizei count, const GLuint* samplers);
    void glBindImageTextures(GLuint first, GLsizei count, const GLuint* textures);
    void glBindVertexBuffers(GLuint first, GLsizei count, const GLuint* buffers, const GLintptr* offsets, const GLsizei* strides);

    //
    // GL_VERSION_4_5
    //

    void glClipControl(GLenum origin, GLenum depth);
    void glCreateTransformFeedbacks(GLsizei n, GLuint* ids);
    void glTransformFeedbackBufferBase(GLuint xfb, GLuint index, GLuint buffer);
    void glTransformFeedbackBufferRange(GLuint xfb, GLuint index, GLuint buffer, GLintptr offset, GLsizeiptr size);
    void glGetTransformFeedbackiv(GLuint xfb, GLenum pname, GLint* param);
    void glGetTransformFeedbacki_v(GLuint xfb, GLenum pname, GLuint index, GLint* param);
    void glGetTransformFeedbacki64_v(GLuint xfb, GLenum pname, GLuint index, GLint64* param);
    void glCreateBuffers(GLsizei n, GLuint* buffers);
    void glNamedBufferStorage(GLuint buffer, GLsizeiptr size, const void* data, GLbitfield flags);
    void glNamedBufferData(GLuint buffer, GLsizeiptr size, const void* data, GLenum usage);
    void glNamedBufferSubData(GLuint buffer, GLintptr offset, GLsizeiptr size, const void* data);
    void glCopyNamedBufferSubData(GLuint readBuffer, GLuint writeBuffer, GLintptr readOffset, GLintptr writeOffset, GLsizeiptr size);
    void glClearNamedBufferData(GLuint buffer, GLenum internalformat, GLenum format, GLenum type, const void* data);
    void glClearNamedBufferSubData(GLuint buffer, GLenum internalformat, GLintptr offset, GLsizeiptr size, GLenum format, GLenum type, const void* data);
    void* glMapNamedBuffer(GLuint buffer, GLenum access);
    void* glMapNamedBufferRange(GLuint buffer, GLintptr offset, GLsizeiptr length, GLbitfield access);
    GLboolean glUnmapNamedBuffer(GLuint buffer);
    void glFlushMappedNamedBufferRange(GLuint buffer, GLintptr offset, GLsizeiptr length);
    void glGetNamedBufferParameteriv(GLuint buffer, GLenum pname, GLint* params);
    void glGetNamedBufferParameteri64v(GLuint buffer, GLenum pname, GLint64* params);
    void glGetNamedBufferPointerv(GLuint buffer, GLenum pname, void** params);
    void glGetNamedBufferSubData(GLuint buffer, GLintptr offset, GLsizeiptr size, void* data);
    void glCreateFramebuffers(GLsizei n, GLuint* framebuffers);
    void glNamedFramebufferRenderbuffer(GLuint framebuffer, GLenum attachment, GLenum renderbuffertarget, GLuint renderbuffer);
    void glNamedFramebufferParameteri(GLuint framebuffer, GLenum pname, GLint param);
    void glNamedFramebufferTexture(GLuint framebuffer, GLenum attachment, GLuint texture, GLint level);
    void glNamedFramebufferTextureLayer(GLuint framebuffer, GLenum attachment, GLuint texture, GLint level, GLint layer);
    void glNamedFramebufferDrawBuffer(GLuint framebuffer, GLenum buf);
    void glNamedFramebufferDrawBuffers(GLuint framebuffer, GLsizei n, const GLenum* bufs);
    void glNamedFramebufferReadBuffer(GLuint framebuffer, GLenum src);
    void glInvalidateNamedFramebufferData(GLuint framebuffer, GLsizei numAttachments, const GLenum* attachments);
    void glInvalidateNamedFramebufferSubData(GLuint framebuffer, GLsizei numAttachments, const GLenum* attachments, GLint x, GLint y, GLsizei width, GLsizei height);
    void glClearNamedFramebufferiv(GLuint framebuffer, GLenum buffer, GLint drawbuffer, const GLint* value);
    void glClearNamedFramebufferuiv(GLuint framebuffer, GLenum buffer, GLint drawbuffer, const GLuint* value);
    void glClearNamedFramebufferfv(GLuint framebuffer, GLenum buffer, GLint drawbuffer, const GLfloat* value);
    void glClearNamedFramebufferfi(GLuint framebuffer, GLenum buffer, GLint drawbuffer, GLfloat depth, GLint stencil);
    void glBlitNamedFramebuffer(GLuint readFramebuffer, GLuint drawFramebuffer, GLint srcX0, GLint srcY0, GLint srcX1, GLint srcY1, GLint dstX0, GLint dstY0, GLint dstX1, GLint dstY1, GLbitfield mask, GLenum filter);
    GLenum glCheckNamedFramebufferStatus(GLuint framebuffer, GLenum target);
    void glGetNamedFramebufferParameteriv(GLuint framebuffer, GLenum pname, GLint* param);
    void glGetNamedFramebufferAttachmentParameteriv(GLuint framebuffer, GLenum attachment, GLenum pname, GLint* params);
    void glCreateRenderbuffers(GLsizei n, GLuint* renderbuffers);
    void glNamedRenderbufferStorage(GLuint renderbuffer, GLenum internalformat, GLsizei width, GLsizei height);
    void glNamedRenderbufferStorageMultisample(GLuint renderbuffer, GLsizei samples, GLenum internalformat, GLsizei width, GLsizei height);
    void glGetNamedRenderbufferParameteriv(GLuint renderbuffer, GLenum pname, GLint* params);
    void glCreateTextures(GLenum target, GLsizei n, GLuint* textures);
    void glTextureBuffer(GLuint texture, GLenum internalformat, GLuint buffer);
    void glTextureBufferRange(GLuint texture, GLenum internalformat, GLuint buffer, GLintptr offset, GLsizeiptr size);
    void glTextureStorage1D(GLuint texture, GLsizei levels, GLenum internalformat, GLsizei width);
    void glTextureStorage2D(GLuint texture, GLsizei levels, GLenum internalformat, GLsizei width, GLsizei height);
    void glTextureStorage3D(GLuint texture, GLsizei levels, GLenum internalformat, GLsizei width, GLsizei height, GLsizei depth);
    void glTextureStorage2DMultisample(GLuint texture, GLsizei samples, GLenum internalformat, GLsizei width, GLsizei height, GLboolean fixedsamplelocations);
    void glTextureStorage3DMultisample(GLuint texture, GLsizei samples, GLenum internalformat, GLsizei width, GLsizei height, GLsizei depth, GLboolean fixedsamplelocations);
    void glTextureSubImage1D(GLuint texture, GLint level, GLint xoffset, GLsizei width, GLenum format, GLenum type, const void* pixels);
    void glTextureSubImage2D(GLuint texture, GLint level, GLint xoffset, GLint yoffset, GLsizei width, GLsizei height, GLenum format, GLenum type, const void* pixels);
    void glTextureSubImage3D(GLuint texture, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLsizei width, GLsizei height, GLsizei depth, GLenum format, GLenum type, const void* pixels);
    void glCompressedTextureSubImage1D(GLuint texture, GLint level, GLint xoffset, GLsizei width, GLenum format, GLsizei imageSize, const void* data);
    void glCompressedTextureSubImage2D(GLuint texture, GLint level, GLint xoffset, GLint yoffset, GLsizei width, GLsizei height, GLenum format, GLsizei imageSize, const void* data);
    void glCompressedTextureSubImage3D(GLuint texture, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLsizei width, GLsizei height, GLsizei depth, GLenum format, GLsizei imageSize, const void* data);
    void glCopyTextureSubImage1D(GLuint texture, GLint level, GLint xoffset, GLint x, GLint y, GLsizei width);
    void glCopyTextureSubImage2D(GLuint texture, GLint level, GLint xoffset, GLint yoffset, GLint x, GLint y, GLsizei width, GLsizei height);
    void glCopyTextureSubImage3D(GLuint texture, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLint x, GLint y, GLsizei width, GLsizei height);
    void glTextureParameterf(GLuint texture, GLenum pname, GLfloat param);
    void glTextureParameterfv(GLuint texture, GLenum pname, const GLfloat* param);
    void glTextureParameteri(GLuint texture, GLenum pname, GLint param);
    void glTextureParameterIiv(GLuint texture, GLenum pname, const GLint* params);
    void glTextureParameterIuiv(GLuint texture, GLenum pname, const GLuint* params);
    void glTextureParameteriv(GLuint texture, GLenum pname, const GLint* param);
    void glGenerateTextureMipmap(GLuint texture);
    void glBindTextureUnit(GLuint unit, GLuint texture);
    void glGetTextureImage(GLuint texture, GLint level, GLenum format, GLenum type, GLsizei bufSize, void* pixels);
    void glGetCompressedTextureImage(GLuint texture, GLint level, GLsizei bufSize, void* pixels);
    void glGetTextureLevelParameterfv(GLuint texture, GLint level, GLenum pname, GLfloat* params);
    void glGetTextureLevelParameteriv(GLuint texture, GLint level, GLenum pname, GLint* params);
    void glGetTextureParameterfv(GLuint texture, GLenum pname, GLfloat* params);
    void glGetTextureParameterIiv(GLuint texture, GLenum pname, GLint* params);
    void glGetTextureParameterIuiv(GLuint texture, GLenum pname, GLuint* params);
    void glGetTextureParameteriv(GLuint texture, GLenum pname, GLint* params);
    void glCreateVertexArrays(GLsizei n, GLuint* arrays);
    void glDisableVertexArrayAttrib(GLuint vaobj, GLuint index);
    void glEnableVertexArrayAttrib(GLuint vaobj, GLuint index);
    void glVertexArrayElementBuffer(GLuint vaobj, GLuint buffer);
    void glVertexArrayVertexBuffer(GLuint vaobj, GLuint bindingindex, GLuint buffer, GLintptr offset, GLsizei stride);
    void glVertexArrayVertexBuffers(GLuint vaobj, GLuint first, GLsizei count, const GLuint* buffers, const GLintptr* offsets, const GLsizei* strides);
    void glVertexArrayAttribBinding(GLuint vaobj, GLuint attribindex, GLuint bindingindex);
    void glVertexArrayAttribFormat(GLuint vaobj, GLuint attribindex, GLint size, GLenum type, GLboolean normalized, GLuint relativeoffset);
    void glVertexArrayAttribIFormat(GLuint vaobj, GLuint attribindex, GLint size, GLenum type, GLuint relativeoffset);
    void glVertexArrayAttribLFormat(GLuint vaobj, GLuint attribindex, GLint size, GLenum type, GLuint relativeoffset);
    void glVertexArrayBindingDivisor(GLuint vaobj, GLuint bindingindex, GLuint divisor);
    void glGetVertexArrayiv(GLuint vaobj, GLenum pname, GLint* param);
    void glGetVertexArrayIndexediv(GLuint vaobj, GLuint index, GLenum pname, GLint* param);
    void glGetVertexArrayIndexed64iv(GLuint vaobj, GLuint index, GLenum pname, GLint64* param);
    void glCreateSamplers(GLsizei n, GLuint* samplers);
    void glCreateProgramPipelines(GLsizei n, GLuint* pipelines);
    void glCreateQueries(GLenum target, GLsizei n, GLuint* ids);
    void glGetQueryBufferObjecti64v(GLuint id, GLuint buffer, GLenum pname, GLintptr offset);
    void glGetQueryBufferObjectiv(GLuint id, GLuint buffer, GLenum pname, GLintptr offset);
    void glGetQueryBufferObjectui64v(GLuint id, GLuint buffer, GLenum pname, GLintptr offset);
    void glGetQueryBufferObjectuiv(GLuint id, GLuint buffer, GLenum pname, GLintptr offset);
    void glMemoryBarrierByRegion(GLbitfield barriers);
    void glGetTextureSubImage(GLuint texture, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLsizei width, GLsizei height, GLsizei depth, GLenum format, GLenum type, GLsizei bufSize, void* pixels);
    void glGetCompressedTextureSubImage(GLuint texture, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLsizei width, GLsizei height, GLsizei depth, GLsizei bufSize, void* pixels);
    GLenum glGetGraphicsResetStatus(void);
    void glGetnCompressedTexImage(GLenum target, GLint lod, GLsizei bufSize, void* pixels);
    void glGetnTexImage(GLenum target, GLint level, GLenum format, GLenum type, GLsizei bufSize, void* pixels);
    void glGetnUniformdv(GLuint program, GLint location, GLsizei bufSize, GLdouble* params);
    void glGetnUniformfv(GLuint program, GLint location, GLsizei bufSize, GLfloat* params);
    void glGetnUniformiv(GLuint program, GLint location, GLsizei bufSize, GLint* params);
    void glGetnUniformuiv(GLuint program, GLint location, GLsizei bufSize, GLuint* params);
    void glReadnPixels(GLint x, GLint y, GLsizei width, GLsizei height, GLenum format, GLenum type, GLsizei bufSize, void* data);
    void glTextureBarrier(void);

    //
    // GL_VERSION_4_6
    //

    void glSpecializeShader(GLuint shader, const GLchar* pEntryPoint, GLuint numSpecializationConstants, const GLuint* pConstantIndex, const GLuint* pConstantValue);
    void glMultiDrawArraysIndirectCount(GLenum mode, const void* indirect, GLintptr drawcount, GLsizei maxdrawcount, GLsizei stride);
    void glMultiDrawElementsIndirectCount(GLenum mode, GLenum type, const void* indirect, GLintptr drawcount, GLsizei maxdrawcount, GLsizei stride);
    void glPolygonOffsetClamp(GLfloat factor, GLfloat units, GLfloat clamp);

    //
    // GL_ARB_ES3_2_compatibility
    //

    void glPrimitiveBoundingBoxARB(GLfloat minX, GLfloat minY, GLfloat minZ, GLfloat minW, GLfloat maxX, GLfloat maxY, GLfloat maxZ, GLfloat maxW);

    //
    // GL_ARB_bindless_texture
    //

    GLuint64 glGetTextureHandleARB(GLuint texture);
    GLuint64 glGetTextureSamplerHandleARB(GLuint texture, GLuint sampler);
    void glMakeTextureHandleResidentARB(GLuint64 handle);
    void glMakeTextureHandleNonResidentARB(GLuint64 handle);
    GLuint64 glGetImageHandleARB(GLuint texture, GLint level, GLboolean layered, GLint layer, GLenum format);
    void glMakeImageHandleResidentARB(GLuint64 handle, GLenum access);
    void glMakeImageHandleNonResidentARB(GLuint64 handle);
    void glUniformHandleui64ARB(GLint location, GLuint64 value);
    void glUniformHandleui64vARB(GLint location, GLsizei count, const GLuint64* value);
    void glProgramUniformHandleui64ARB(GLuint program, GLint location, GLuint64 value);
    void glProgramUniformHandleui64vARB(GLuint program, GLint location, GLsizei count, const GLuint64* values);
    GLboolean glIsTextureHandleResidentARB(GLuint64 handle);
    GLboolean glIsImageHandleResidentARB(GLuint64 handle);
    void glVertexAttribL1ui64ARB(GLuint index, GLuint64EXT x);
    void glVertexAttribL1ui64vARB(GLuint index, const GLuint64EXT* v);
    void glGetVertexAttribLui64vARB(GLuint index, GLenum pname, GLuint64EXT* params);

    //
    // GL_ARB_cl_event
    //

    GLsync glCreateSyncFromCLeventARB(struct _cl_context* context, struct _cl_event* event, GLbitfield flags);

    //
    // GL_ARB_compute_variable_group_size
    //

    void glDispatchComputeGroupSizeARB(GLuint num_groups_x, GLuint num_groups_y, GLuint num_groups_z, GLuint group_size_x, GLuint group_size_y, GLuint group_size_z);

    //
    // GL_ARB_debug_output
    //

    void glDebugMessageControlARB(GLenum source, GLenum type, GLenum severity, GLsizei count, const GLuint* ids, GLboolean enabled);
    void glDebugMessageInsertARB(GLenum source, GLenum type, GLuint id, GLenum severity, GLsizei length, const GLchar* buf);
    void glDebugMessageCallbackARB(GLDEBUGPROCARB callback, const void* userParam);
    GLuint glGetDebugMessageLogARB(GLuint count, GLsizei bufSize, GLenum* sources, GLenum* types, GLuint* ids, GLenum* severities, GLsizei* lengths, GLchar* messageLog);

    //
    // GL_ARB_draw_buffers_blend
    //

    void glBlendEquationiARB(GLuint buf, GLenum mode);
    void glBlendEquationSeparateiARB(GLuint buf, GLenum modeRGB, GLenum modeAlpha);
    void glBlendFunciARB(GLuint buf, GLenum src, GLenum dst);
    void glBlendFuncSeparateiARB(GLuint buf, GLenum srcRGB, GLenum dstRGB, GLenum srcAlpha, GLenum dstAlpha);

    //
    // GL_ARB_draw_instanced
    //

    void glDrawArraysInstancedARB(GLenum mode, GLint first, GLsizei count, GLsizei primcount);
    void glDrawElementsInstancedARB(GLenum mode, GLsizei count, GLenum type, const void* indices, GLsizei primcount);

    //
    // GL_ARB_geometry_shader4
    //

    void glProgramParameteriARB(GLuint program, GLenum pname, GLint value);
    void glFramebufferTextureARB(GLenum target, GLenum attachment, GLuint texture, GLint level);
    void glFramebufferTextureLayerARB(GLenum target, GLenum attachment, GLuint texture, GLint level, GLint layer);
    void glFramebufferTextureFaceARB(GLenum target, GLenum attachment, GLuint texture, GLint level, GLenum face);

    //
    // GL_ARB_gl_spirv
    //

    void glSpecializeShaderARB(GLuint shader, const GLchar* pEntryPoint, GLuint numSpecializationConstants, const GLuint* pConstantIndex, const GLuint* pConstantValue);

    //
    // GL_ARB_gpu_shader_int64
    //

    void glUniform1i64ARB(GLint location, GLint64 x);
    void glUniform2i64ARB(GLint location, GLint64 x, GLint64 y);
    void glUniform3i64ARB(GLint location, GLint64 x, GLint64 y, GLint64 z);
    void glUniform4i64ARB(GLint location, GLint64 x, GLint64 y, GLint64 z, GLint64 w);
    void glUniform1i64vARB(GLint location, GLsizei count, const GLint64* value);
    void glUniform2i64vARB(GLint location, GLsizei count, const GLint64* value);
    void glUniform3i64vARB(GLint location, GLsizei count, const GLint64* value);
    void glUniform4i64vARB(GLint location, GLsizei count, const GLint64* value);
    void glUniform1ui64ARB(GLint location, GLuint64 x);
    void glUniform2ui64ARB(GLint location, GLuint64 x, GLuint64 y);
    void glUniform3ui64ARB(GLint location, GLuint64 x, GLuint64 y, GLuint64 z);
    void glUniform4ui64ARB(GLint location, GLuint64 x, GLuint64 y, GLuint64 z, GLuint64 w);
    void glUniform1ui64vARB(GLint location, GLsizei count, const GLuint64* value);
    void glUniform2ui64vARB(GLint location, GLsizei count, const GLuint64* value);
    void glUniform3ui64vARB(GLint location, GLsizei count, const GLuint64* value);
    void glUniform4ui64vARB(GLint location, GLsizei count, const GLuint64* value);
    void glGetUniformi64vARB(GLuint program, GLint location, GLint64* params);
    void glGetUniformui64vARB(GLuint program, GLint location, GLuint64* params);
    void glGetnUniformi64vARB(GLuint program, GLint location, GLsizei bufSize, GLint64* params);
    void glGetnUniformui64vARB(GLuint program, GLint location, GLsizei bufSize, GLuint64* params);
    void glProgramUniform1i64ARB(GLuint program, GLint location, GLint64 x);
    void glProgramUniform2i64ARB(GLuint program, GLint location, GLint64 x, GLint64 y);
    void glProgramUniform3i64ARB(GLuint program, GLint location, GLint64 x, GLint64 y, GLint64 z);
    void glProgramUniform4i64ARB(GLuint program, GLint location, GLint64 x, GLint64 y, GLint64 z, GLint64 w);
    void glProgramUniform1i64vARB(GLuint program, GLint location, GLsizei count, const GLint64* value);
    void glProgramUniform2i64vARB(GLuint program, GLint location, GLsizei count, const GLint64* value);
    void glProgramUniform3i64vARB(GLuint program, GLint location, GLsizei count, const GLint64* value);
    void glProgramUniform4i64vARB(GLuint program, GLint location, GLsizei count, const GLint64* value);
    void glProgramUniform1ui64ARB(GLuint program, GLint location, GLuint64 x);
    void glProgramUniform2ui64ARB(GLuint program, GLint location, GLuint64 x, GLuint64 y);
    void glProgramUniform3ui64ARB(GLuint program, GLint location, GLuint64 x, GLuint64 y, GLuint64 z);
    void glProgramUniform4ui64ARB(GLuint program, GLint location, GLuint64 x, GLuint64 y, GLuint64 z, GLuint64 w);
    void glProgramUniform1ui64vARB(GLuint program, GLint location, GLsizei count, const GLuint64* value);
    void glProgramUniform2ui64vARB(GLuint program, GLint location, GLsizei count, const GLuint64* value);
    void glProgramUniform3ui64vARB(GLuint program, GLint location, GLsizei count, const GLuint64* value);
    void glProgramUniform4ui64vARB(GLuint program, GLint location, GLsizei count, const GLuint64* value);

    //
    // GL_ARB_indirect_parameters
    //

    void glMultiDrawArraysIndirectCountARB(GLenum mode, const void* indirect, GLintptr drawcount, GLsizei maxdrawcount, GLsizei stride);
    void glMultiDrawElementsIndirectCountARB(GLenum mode, GLenum type, const void* indirect, GLintptr drawcount, GLsizei maxdrawcount, GLsizei stride);

    //
    // GL_ARB_instanced_arrays
    //

    void glVertexAttribDivisorARB(GLuint index, GLuint divisor);

    //
    // GL_ARB_parallel_shader_compile
    //

    void glMaxShaderCompilerThreadsARB(GLuint count);

    //
    // GL_ARB_robustness
    //

    GLenum glGetGraphicsResetStatusARB(void);
    void glGetnTexImageARB(GLenum target, GLint level, GLenum format, GLenum type, GLsizei bufSize, void* img);
    void glReadnPixelsARB(GLint x, GLint y, GLsizei width, GLsizei height, GLenum format, GLenum type, GLsizei bufSize, void* data);
    void glGetnCompressedTexImageARB(GLenum target, GLint lod, GLsizei bufSize, void* img);
    void glGetnUniformfvARB(GLuint program, GLint location, GLsizei bufSize, GLfloat* params);
    void glGetnUniformivARB(GLuint program, GLint location, GLsizei bufSize, GLint* params);
    void glGetnUniformuivARB(GLuint program, GLint location, GLsizei bufSize, GLuint* params);
    void glGetnUniformdvARB(GLuint program, GLint location, GLsizei bufSize, GLdouble* params);

    //
    // GL_ARB_sample_locations
    //

    void glFramebufferSampleLocationsfvARB(GLenum target, GLuint start, GLsizei count, const GLfloat* v);
    void glNamedFramebufferSampleLocationsfvARB(GLuint framebuffer, GLuint start, GLsizei count, const GLfloat* v);
    void glEvaluateDepthValuesARB(void);

    //
    // GL_ARB_sample_shading
    //

    void glMinSampleShadingARB(GLfloat value);

    //
    // GL_ARB_shading_language_include
    //

    void glNamedStringARB(GLenum type, GLint namelen, const GLchar* name, GLint stringlen, const GLchar* string);
    void glDeleteNamedStringARB(GLint namelen, const GLchar* name);
    void glCompileShaderIncludeARB(GLuint shader, GLsizei count, const GLchar* const* path, const GLint* length);
    GLboolean glIsNamedStringARB(GLint namelen, const GLchar* name);
    void glGetNamedStringARB(GLint namelen, const GLchar* name, GLsizei bufSize, GLint* stringlen, GLchar* string);
    void glGetNamedStringivARB(GLint namelen, const GLchar* name, GLenum pname, GLint* params);

    //
    // GL_ARB_sparse_buffer
    //

    void glBufferPageCommitmentARB(GLenum target, GLintptr offset, GLsizeiptr size, GLboolean commit);
    void glNamedBufferPageCommitmentEXT(GLuint buffer, GLintptr offset, GLsizeiptr size, GLboolean commit);
    void glNamedBufferPageCommitmentARB(GLuint buffer, GLintptr offset, GLsizeiptr size, GLboolean commit);

    //
    // GL_ARB_sparse_texture
    //

    void glTexPageCommitmentARB(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLsizei width, GLsizei height, GLsizei depth, GLboolean commit);

    //
    // GL_ARB_texture_buffer_object
    //

    void glTexBufferARB(GLenum target, GLenum internalformat, GLuint buffer);

    //
    // GL_ARB_viewport_array
    //

    void glDepthRangeArraydvNV(GLuint first, GLsizei count, const GLdouble* v);
    void glDepthRangeIndexeddNV(GLuint index, GLdouble n, GLdouble f);

    //
    // GL_KHR_blend_equation_advanced
    //

    void glBlendBarrierKHR(void);

    //
    // GL_KHR_parallel_shader_compile
    //

    void glMaxShaderCompilerThreadsKHR(GLuint count);

    //
    // GL_AMD_framebuffer_multisample_advanced
    //

    void glRenderbufferStorageMultisampleAdvancedAMD(GLenum target, GLsizei samples, GLsizei storageSamples, GLenum internalformat, GLsizei width, GLsizei height);
    void glNamedRenderbufferStorageMultisampleAdvancedAMD(GLuint renderbuffer, GLsizei samples, GLsizei storageSamples, GLenum internalformat, GLsizei width, GLsizei height);

    //
    // GL_AMD_performance_monitor
    //

    void glGetPerfMonitorGroupsAMD(GLint* numGroups, GLsizei groupsSize, GLuint* groups);
    void glGetPerfMonitorCountersAMD(GLuint group, GLint* numCounters, GLint* maxActiveCounters, GLsizei counterSize, GLuint* counters);
    void glGetPerfMonitorGroupStringAMD(GLuint group, GLsizei bufSize, GLsizei* length, GLchar* groupString);
    void glGetPerfMonitorCounterStringAMD(GLuint group, GLuint counter, GLsizei bufSize, GLsizei* length, GLchar* counterString);
    void glGetPerfMonitorCounterInfoAMD(GLuint group, GLuint counter, GLenum pname, void* data);
    void glGenPerfMonitorsAMD(GLsizei n, GLuint* monitors);
    void glDeletePerfMonitorsAMD(GLsizei n, GLuint* monitors);
    void glSelectPerfMonitorCountersAMD(GLuint monitor, GLboolean enable, GLuint group, GLint numCounters, GLuint* counterList);
    void glBeginPerfMonitorAMD(GLuint monitor);
    void glEndPerfMonitorAMD(GLuint monitor);
    void glGetPerfMonitorCounterDataAMD(GLuint monitor, GLenum pname, GLsizei dataSize, GLuint* data, GLint* bytesWritten);

    //
    // GL_EXT_EGL_image_storage
    //

    void glEGLImageTargetTexStorageEXT(GLenum target, GLeglImageOES image, const GLint* attrib_list);
    void glEGLImageTargetTextureStorageEXT(GLuint texture, GLeglImageOES image, const GLint* attrib_list);

    //
    // GL_EXT_debug_label
    //

    void glLabelObjectEXT(GLenum type, GLuint object, GLsizei length, const GLchar* label);
    void glGetObjectLabelEXT(GLenum type, GLuint object, GLsizei bufSize, GLsizei* length, GLchar* label);

    //
    // GL_EXT_debug_marker
    //

    void glInsertEventMarkerEXT(GLsizei length, const GLchar* marker);
    void glPushGroupMarkerEXT(GLsizei length, const GLchar* marker);
    void glPopGroupMarkerEXT(void);

    //
    // GL_EXT_direct_state_access
    //

    void glMatrixLoadfEXT(GLenum mode, const GLfloat* m);
    void glMatrixLoaddEXT(GLenum mode, const GLdouble* m);
    void glMatrixMultfEXT(GLenum mode, const GLfloat* m);
    void glMatrixMultdEXT(GLenum mode, const GLdouble* m);
    void glMatrixLoadIdentityEXT(GLenum mode);
    void glMatrixRotatefEXT(GLenum mode, GLfloat angle, GLfloat x, GLfloat y, GLfloat z);
    void glMatrixRotatedEXT(GLenum mode, GLdouble angle, GLdouble x, GLdouble y, GLdouble z);
    void glMatrixScalefEXT(GLenum mode, GLfloat x, GLfloat y, GLfloat z);
    void glMatrixScaledEXT(GLenum mode, GLdouble x, GLdouble y, GLdouble z);
    void glMatrixTranslatefEXT(GLenum mode, GLfloat x, GLfloat y, GLfloat z);
    void glMatrixTranslatedEXT(GLenum mode, GLdouble x, GLdouble y, GLdouble z);
    void glMatrixFrustumEXT(GLenum mode, GLdouble left, GLdouble right, GLdouble bottom, GLdouble top, GLdouble zNear, GLdouble zFar);
    void glMatrixOrthoEXT(GLenum mode, GLdouble left, GLdouble right, GLdouble bottom, GLdouble top, GLdouble zNear, GLdouble zFar);
    void glMatrixPopEXT(GLenum mode);
    void glMatrixPushEXT(GLenum mode);
    void glClientAttribDefaultEXT(GLbitfield mask);
    void glPushClientAttribDefaultEXT(GLbitfield mask);
    void glTextureParameterfEXT(GLuint texture, GLenum target, GLenum pname, GLfloat param);
    void glTextureParameterfvEXT(GLuint texture, GLenum target, GLenum pname, const GLfloat* params);
    void glTextureParameteriEXT(GLuint texture, GLenum target, GLenum pname, GLint param);
    void glTextureParameterivEXT(GLuint texture, GLenum target, GLenum pname, const GLint* params);
    void glTextureImage1DEXT(GLuint texture, GLenum target, GLint level, GLint internalformat, GLsizei width, GLint border, GLenum format, GLenum type, const void* pixels);
    void glTextureImage2DEXT(GLuint texture, GLenum target, GLint level, GLint internalformat, GLsizei width, GLsizei height, GLint border, GLenum format, GLenum type, const void* pixels);
    void glTextureSubImage1DEXT(GLuint texture, GLenum target, GLint level, GLint xoffset, GLsizei width, GLenum format, GLenum type, const void* pixels);
    void glTextureSubImage2DEXT(GLuint texture, GLenum target, GLint level, GLint xoffset, GLint yoffset, GLsizei width, GLsizei height, GLenum format, GLenum type, const void* pixels);
    void glCopyTextureImage1DEXT(GLuint texture, GLenum target, GLint level, GLenum internalformat, GLint x, GLint y, GLsizei width, GLint border);
    void glCopyTextureImage2DEXT(GLuint texture, GLenum target, GLint level, GLenum internalformat, GLint x, GLint y, GLsizei width, GLsizei height, GLint border);
    void glCopyTextureSubImage1DEXT(GLuint texture, GLenum target, GLint level, GLint xoffset, GLint x, GLint y, GLsizei width);
    void glCopyTextureSubImage2DEXT(GLuint texture, GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint x, GLint y, GLsizei width, GLsizei height);
    void glGetTextureImageEXT(GLuint texture, GLenum target, GLint level, GLenum format, GLenum type, void* pixels);
    void glGetTextureParameterfvEXT(GLuint texture, GLenum target, GLenum pname, GLfloat* params);
    void glGetTextureParameterivEXT(GLuint texture, GLenum target, GLenum pname, GLint* params);
    void glGetTextureLevelParameterfvEXT(GLuint texture, GLenum target, GLint level, GLenum pname, GLfloat* params);
    void glGetTextureLevelParameterivEXT(GLuint texture, GLenum target, GLint level, GLenum pname, GLint* params);
    void glTextureImage3DEXT(GLuint texture, GLenum target, GLint level, GLint internalformat, GLsizei width, GLsizei height, GLsizei depth, GLint border, GLenum format, GLenum type, const void* pixels);
    void glTextureSubImage3DEXT(GLuint texture, GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLsizei width, GLsizei height, GLsizei depth, GLenum format, GLenum type, const void* pixels);
    void glCopyTextureSubImage3DEXT(GLuint texture, GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLint x, GLint y, GLsizei width, GLsizei height);
    void glBindMultiTextureEXT(GLenum texunit, GLenum target, GLuint texture);
    void glMultiTexCoordPointerEXT(GLenum texunit, GLint size, GLenum type, GLsizei stride, const void* pointer);
    void glMultiTexEnvfEXT(GLenum texunit, GLenum target, GLenum pname, GLfloat param);
    void glMultiTexEnvfvEXT(GLenum texunit, GLenum target, GLenum pname, const GLfloat* params);
    void glMultiTexEnviEXT(GLenum texunit, GLenum target, GLenum pname, GLint param);
    void glMultiTexEnvivEXT(GLenum texunit, GLenum target, GLenum pname, const GLint* params);
    void glMultiTexGendEXT(GLenum texunit, GLenum coord, GLenum pname, GLdouble param);
    void glMultiTexGendvEXT(GLenum texunit, GLenum coord, GLenum pname, const GLdouble* params);
    void glMultiTexGenfEXT(GLenum texunit, GLenum coord, GLenum pname, GLfloat param);
    void glMultiTexGenfvEXT(GLenum texunit, GLenum coord, GLenum pname, const GLfloat* params);
    void glMultiTexGeniEXT(GLenum texunit, GLenum coord, GLenum pname, GLint param);
    void glMultiTexGenivEXT(GLenum texunit, GLenum coord, GLenum pname, const GLint* params);
    void glGetMultiTexEnvfvEXT(GLenum texunit, GLenum target, GLenum pname, GLfloat* params);
    void glGetMultiTexEnvivEXT(GLenum texunit, GLenum target, GLenum pname, GLint* params);
    void glGetMultiTexGendvEXT(GLenum texunit, GLenum coord, GLenum pname, GLdouble* params);
    void glGetMultiTexGenfvEXT(GLenum texunit, GLenum coord, GLenum pname, GLfloat* params);
    void glGetMultiTexGenivEXT(GLenum texunit, GLenum coord, GLenum pname, GLint* params);
    void glMultiTexParameteriEXT(GLenum texunit, GLenum target, GLenum pname, GLint param);
    void glMultiTexParameterivEXT(GLenum texunit, GLenum target, GLenum pname, const GLint* params);
    void glMultiTexParameterfEXT(GLenum texunit, GLenum target, GLenum pname, GLfloat param);
    void glMultiTexParameterfvEXT(GLenum texunit, GLenum target, GLenum pname, const GLfloat* params);
    void glMultiTexImage1DEXT(GLenum texunit, GLenum target, GLint level, GLint internalformat, GLsizei width, GLint border, GLenum format, GLenum type, const void* pixels);
    void glMultiTexImage2DEXT(GLenum texunit, GLenum target, GLint level, GLint internalformat, GLsizei width, GLsizei height, GLint border, GLenum format, GLenum type, const void* pixels);
    void glMultiTexSubImage1DEXT(GLenum texunit, GLenum target, GLint level, GLint xoffset, GLsizei width, GLenum format, GLenum type, const void* pixels);
    void glMultiTexSubImage2DEXT(GLenum texunit, GLenum target, GLint level, GLint xoffset, GLint yoffset, GLsizei width, GLsizei height, GLenum format, GLenum type, const void* pixels);
    void glCopyMultiTexImage1DEXT(GLenum texunit, GLenum target, GLint level, GLenum internalformat, GLint x, GLint y, GLsizei width, GLint border);
    void glCopyMultiTexImage2DEXT(GLenum texunit, GLenum target, GLint level, GLenum internalformat, GLint x, GLint y, GLsizei width, GLsizei height, GLint border);
    void glCopyMultiTexSubImage1DEXT(GLenum texunit, GLenum target, GLint level, GLint xoffset, GLint x, GLint y, GLsizei width);
    void glCopyMultiTexSubImage2DEXT(GLenum texunit, GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint x, GLint y, GLsizei width, GLsizei height);
    void glGetMultiTexImageEXT(GLenum texunit, GLenum target, GLint level, GLenum format, GLenum type, void* pixels);
    void glGetMultiTexParameterfvEXT(GLenum texunit, GLenum target, GLenum pname, GLfloat* params);
    void glGetMultiTexParameterivEXT(GLenum texunit, GLenum target, GLenum pname, GLint* params);
    void glGetMultiTexLevelParameterfvEXT(GLenum texunit, GLenum target, GLint level, GLenum pname, GLfloat* params);
    void glGetMultiTexLevelParameterivEXT(GLenum texunit, GLenum target, GLint level, GLenum pname, GLint* params);
    void glMultiTexImage3DEXT(GLenum texunit, GLenum target, GLint level, GLint internalformat, GLsizei width, GLsizei height, GLsizei depth, GLint border, GLenum format, GLenum type, const void* pixels);
    void glMultiTexSubImage3DEXT(GLenum texunit, GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLsizei width, GLsizei height, GLsizei depth, GLenum format, GLenum type, const void* pixels);
    void glCopyMultiTexSubImage3DEXT(GLenum texunit, GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLint x, GLint y, GLsizei width, GLsizei height);
    void glEnableClientStateIndexedEXT(GLenum array, GLuint index);
    void glDisableClientStateIndexedEXT(GLenum array, GLuint index);
    void glGetFloatIndexedvEXT(GLenum target, GLuint index, GLfloat* data);
    void glGetDoubleIndexedvEXT(GLenum target, GLuint index, GLdouble* data);
    void glGetPointerIndexedvEXT(GLenum target, GLuint index, void** data);
    void glEnableIndexedEXT(GLenum target, GLuint index);
    void glDisableIndexedEXT(GLenum target, GLuint index);
    GLboolean glIsEnabledIndexedEXT(GLenum target, GLuint index);
    void glGetIntegerIndexedvEXT(GLenum target, GLuint index, GLint* data);
    void glGetBooleanIndexedvEXT(GLenum target, GLuint index, GLboolean* data);
    void glCompressedTextureImage3DEXT(GLuint texture, GLenum target, GLint level, GLenum internalformat, GLsizei width, GLsizei height, GLsizei depth, GLint border, GLsizei imageSize, const void* bits);
    void glCompressedTextureImage2DEXT(GLuint texture, GLenum target, GLint level, GLenum internalformat, GLsizei width, GLsizei height, GLint border, GLsizei imageSize, const void* bits);
    void glCompressedTextureImage1DEXT(GLuint texture, GLenum target, GLint level, GLenum internalformat, GLsizei width, GLint border, GLsizei imageSize, const void* bits);
    void glCompressedTextureSubImage3DEXT(GLuint texture, GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLsizei width, GLsizei height, GLsizei depth, GLenum format, GLsizei imageSize, const void* bits);
    void glCompressedTextureSubImage2DEXT(GLuint texture, GLenum target, GLint level, GLint xoffset, GLint yoffset, GLsizei width, GLsizei height, GLenum format, GLsizei imageSize, const void* bits);
    void glCompressedTextureSubImage1DEXT(GLuint texture, GLenum target, GLint level, GLint xoffset, GLsizei width, GLenum format, GLsizei imageSize, const void* bits);
    void glGetCompressedTextureImageEXT(GLuint texture, GLenum target, GLint lod, void* img);
    void glCompressedMultiTexImage3DEXT(GLenum texunit, GLenum target, GLint level, GLenum internalformat, GLsizei width, GLsizei height, GLsizei depth, GLint border, GLsizei imageSize, const void* bits);
    void glCompressedMultiTexImage2DEXT(GLenum texunit, GLenum target, GLint level, GLenum internalformat, GLsizei width, GLsizei height, GLint border, GLsizei imageSize, const void* bits);
    void glCompressedMultiTexImage1DEXT(GLenum texunit, GLenum target, GLint level, GLenum internalformat, GLsizei width, GLint border, GLsizei imageSize, const void* bits);
    void glCompressedMultiTexSubImage3DEXT(GLenum texunit, GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLsizei width, GLsizei height, GLsizei depth, GLenum format, GLsizei imageSize, const void* bits);
    void glCompressedMultiTexSubImage2DEXT(GLenum texunit, GLenum target, GLint level, GLint xoffset, GLint yoffset, GLsizei width, GLsizei height, GLenum format, GLsizei imageSize, const void* bits);
    void glCompressedMultiTexSubImage1DEXT(GLenum texunit, GLenum target, GLint level, GLint xoffset, GLsizei width, GLenum format, GLsizei imageSize, const void* bits);
    void glGetCompressedMultiTexImageEXT(GLenum texunit, GLenum target, GLint lod, void* img);
    void glMatrixLoadTransposefEXT(GLenum mode, const GLfloat* m);
    void glMatrixLoadTransposedEXT(GLenum mode, const GLdouble* m);
    void glMatrixMultTransposefEXT(GLenum mode, const GLfloat* m);
    void glMatrixMultTransposedEXT(GLenum mode, const GLdouble* m);
    void glNamedBufferDataEXT(GLuint buffer, GLsizeiptr size, const void* data, GLenum usage);
    void glNamedBufferSubDataEXT(GLuint buffer, GLintptr offset, GLsizeiptr size, const void* data);
    void* glMapNamedBufferEXT(GLuint buffer, GLenum access);
    GLboolean glUnmapNamedBufferEXT(GLuint buffer);
    void glGetNamedBufferParameterivEXT(GLuint buffer, GLenum pname, GLint* params);
    void glGetNamedBufferPointervEXT(GLuint buffer, GLenum pname, void** params);
    void glGetNamedBufferSubDataEXT(GLuint buffer, GLintptr offset, GLsizeiptr size, void* data);
    void glProgramUniform1fEXT(GLuint program, GLint location, GLfloat v0);
    void glProgramUniform2fEXT(GLuint program, GLint location, GLfloat v0, GLfloat v1);
    void glProgramUniform3fEXT(GLuint program, GLint location, GLfloat v0, GLfloat v1, GLfloat v2);
    void glProgramUniform4fEXT(GLuint program, GLint location, GLfloat v0, GLfloat v1, GLfloat v2, GLfloat v3);
    void glProgramUniform1iEXT(GLuint program, GLint location, GLint v0);
    void glProgramUniform2iEXT(GLuint program, GLint location, GLint v0, GLint v1);
    void glProgramUniform3iEXT(GLuint program, GLint location, GLint v0, GLint v1, GLint v2);
    void glProgramUniform4iEXT(GLuint program, GLint location, GLint v0, GLint v1, GLint v2, GLint v3);
    void glProgramUniform1fvEXT(GLuint program, GLint location, GLsizei count, const GLfloat* value);
    void glProgramUniform2fvEXT(GLuint program, GLint location, GLsizei count, const GLfloat* value);
    void glProgramUniform3fvEXT(GLuint program, GLint location, GLsizei count, const GLfloat* value);
    void glProgramUniform4fvEXT(GLuint program, GLint location, GLsizei count, const GLfloat* value);
    void glProgramUniform1ivEXT(GLuint program, GLint location, GLsizei count, const GLint* value);
    void glProgramUniform2ivEXT(GLuint program, GLint location, GLsizei count, const GLint* value);
    void glProgramUniform3ivEXT(GLuint program, GLint location, GLsizei count, const GLint* value);
    void glProgramUniform4ivEXT(GLuint program, GLint location, GLsizei count, const GLint* value);
    void glProgramUniformMatrix2fvEXT(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat* value);
    void glProgramUniformMatrix3fvEXT(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat* value);
    void glProgramUniformMatrix4fvEXT(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat* value);
    void glProgramUniformMatrix2x3fvEXT(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat* value);
    void glProgramUniformMatrix3x2fvEXT(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat* value);
    void glProgramUniformMatrix2x4fvEXT(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat* value);
    void glProgramUniformMatrix4x2fvEXT(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat* value);
    void glProgramUniformMatrix3x4fvEXT(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat* value);
    void glProgramUniformMatrix4x3fvEXT(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat* value);
    void glTextureBufferEXT(GLuint texture, GLenum target, GLenum internalformat, GLuint buffer);
    void glMultiTexBufferEXT(GLenum texunit, GLenum target, GLenum internalformat, GLuint buffer);
    void glTextureParameterIivEXT(GLuint texture, GLenum target, GLenum pname, const GLint* params);
    void glTextureParameterIuivEXT(GLuint texture, GLenum target, GLenum pname, const GLuint* params);
    void glGetTextureParameterIivEXT(GLuint texture, GLenum target, GLenum pname, GLint* params);
    void glGetTextureParameterIuivEXT(GLuint texture, GLenum target, GLenum pname, GLuint* params);
    void glMultiTexParameterIivEXT(GLenum texunit, GLenum target, GLenum pname, const GLint* params);
    void glMultiTexParameterIuivEXT(GLenum texunit, GLenum target, GLenum pname, const GLuint* params);
    void glGetMultiTexParameterIivEXT(GLenum texunit, GLenum target, GLenum pname, GLint* params);
    void glGetMultiTexParameterIuivEXT(GLenum texunit, GLenum target, GLenum pname, GLuint* params);
    void glProgramUniform1uiEXT(GLuint program, GLint location, GLuint v0);
    void glProgramUniform2uiEXT(GLuint program, GLint location, GLuint v0, GLuint v1);
    void glProgramUniform3uiEXT(GLuint program, GLint location, GLuint v0, GLuint v1, GLuint v2);
    void glProgramUniform4uiEXT(GLuint program, GLint location, GLuint v0, GLuint v1, GLuint v2, GLuint v3);
    void glProgramUniform1uivEXT(GLuint program, GLint location, GLsizei count, const GLuint* value);
    void glProgramUniform2uivEXT(GLuint program, GLint location, GLsizei count, const GLuint* value);
    void glProgramUniform3uivEXT(GLuint program, GLint location, GLsizei count, const GLuint* value);
    void glProgramUniform4uivEXT(GLuint program, GLint location, GLsizei count, const GLuint* value);
    void glNamedProgramLocalParameters4fvEXT(GLuint program, GLenum target, GLuint index, GLsizei count, const GLfloat* params);
    void glNamedProgramLocalParameterI4iEXT(GLuint program, GLenum target, GLuint index, GLint x, GLint y, GLint z, GLint w);
    void glNamedProgramLocalParameterI4ivEXT(GLuint program, GLenum target, GLuint index, const GLint* params);
    void glNamedProgramLocalParametersI4ivEXT(GLuint program, GLenum target, GLuint index, GLsizei count, const GLint* params);
    void glNamedProgramLocalParameterI4uiEXT(GLuint program, GLenum target, GLuint index, GLuint x, GLuint y, GLuint z, GLuint w);
    void glNamedProgramLocalParameterI4uivEXT(GLuint program, GLenum target, GLuint index, const GLuint* params);
    void glNamedProgramLocalParametersI4uivEXT(GLuint program, GLenum target, GLuint index, GLsizei count, const GLuint* params);
    void glGetNamedProgramLocalParameterIivEXT(GLuint program, GLenum target, GLuint index, GLint* params);
    void glGetNamedProgramLocalParameterIuivEXT(GLuint program, GLenum target, GLuint index, GLuint* params);
    void glEnableClientStateiEXT(GLenum array, GLuint index);
    void glDisableClientStateiEXT(GLenum array, GLuint index);
    void glGetFloati_vEXT(GLenum pname, GLuint index, GLfloat* params);
    void glGetDoublei_vEXT(GLenum pname, GLuint index, GLdouble* params);
    void glGetPointeri_vEXT(GLenum pname, GLuint index, void** params);
    void glNamedProgramStringEXT(GLuint program, GLenum target, GLenum format, GLsizei len, const void* string);
    void glNamedProgramLocalParameter4dEXT(GLuint program, GLenum target, GLuint index, GLdouble x, GLdouble y, GLdouble z, GLdouble w);
    void glNamedProgramLocalParameter4dvEXT(GLuint program, GLenum target, GLuint index, const GLdouble* params);
    void glNamedProgramLocalParameter4fEXT(GLuint program, GLenum target, GLuint index, GLfloat x, GLfloat y, GLfloat z, GLfloat w);
    void glNamedProgramLocalParameter4fvEXT(GLuint program, GLenum target, GLuint index, const GLfloat* params);
    void glGetNamedProgramLocalParameterdvEXT(GLuint program, GLenum target, GLuint index, GLdouble* params);
    void glGetNamedProgramLocalParameterfvEXT(GLuint program, GLenum target, GLuint index, GLfloat* params);
    void glGetNamedProgramivEXT(GLuint program, GLenum target, GLenum pname, GLint* params);
    void glGetNamedProgramStringEXT(GLuint program, GLenum target, GLenum pname, void* string);
    void glNamedRenderbufferStorageEXT(GLuint renderbuffer, GLenum internalformat, GLsizei width, GLsizei height);
    void glGetNamedRenderbufferParameterivEXT(GLuint renderbuffer, GLenum pname, GLint* params);
    void glNamedRenderbufferStorageMultisampleEXT(GLuint renderbuffer, GLsizei samples, GLenum internalformat, GLsizei width, GLsizei height);
    void glNamedRenderbufferStorageMultisampleCoverageEXT(GLuint renderbuffer, GLsizei coverageSamples, GLsizei colorSamples, GLenum internalformat, GLsizei width, GLsizei height);
    GLenum glCheckNamedFramebufferStatusEXT(GLuint framebuffer, GLenum target);
    void glNamedFramebufferTexture1DEXT(GLuint framebuffer, GLenum attachment, GLenum textarget, GLuint texture, GLint level);
    void glNamedFramebufferTexture2DEXT(GLuint framebuffer, GLenum attachment, GLenum textarget, GLuint texture, GLint level);
    void glNamedFramebufferTexture3DEXT(GLuint framebuffer, GLenum attachment, GLenum textarget, GLuint texture, GLint level, GLint zoffset);
    void glNamedFramebufferRenderbufferEXT(GLuint framebuffer, GLenum attachment, GLenum renderbuffertarget, GLuint renderbuffer);
    void glGetNamedFramebufferAttachmentParameterivEXT(GLuint framebuffer, GLenum attachment, GLenum pname, GLint* params);
    void glGenerateTextureMipmapEXT(GLuint texture, GLenum target);
    void glGenerateMultiTexMipmapEXT(GLenum texunit, GLenum target);
    void glFramebufferDrawBufferEXT(GLuint framebuffer, GLenum mode);
    void glFramebufferDrawBuffersEXT(GLuint framebuffer, GLsizei n, const GLenum* bufs);
    void glFramebufferReadBufferEXT(GLuint framebuffer, GLenum mode);
    void glGetFramebufferParameterivEXT(GLuint framebuffer, GLenum pname, GLint* params);
    void glNamedCopyBufferSubDataEXT(GLuint readBuffer, GLuint writeBuffer, GLintptr readOffset, GLintptr writeOffset, GLsizeiptr size);
    void glNamedFramebufferTextureEXT(GLuint framebuffer, GLenum attachment, GLuint texture, GLint level);
    void glNamedFramebufferTextureLayerEXT(GLuint framebuffer, GLenum attachment, GLuint texture, GLint level, GLint layer);
    void glNamedFramebufferTextureFaceEXT(GLuint framebuffer, GLenum attachment, GLuint texture, GLint level, GLenum face);
    void glTextureRenderbufferEXT(GLuint texture, GLenum target, GLuint renderbuffer);
    void glMultiTexRenderbufferEXT(GLenum texunit, GLenum target, GLuint renderbuffer);
    void glVertexArrayVertexOffsetEXT(GLuint vaobj, GLuint buffer, GLint size, GLenum type, GLsizei stride, GLintptr offset);
    void glVertexArrayColorOffsetEXT(GLuint vaobj, GLuint buffer, GLint size, GLenum type, GLsizei stride, GLintptr offset);
    void glVertexArrayEdgeFlagOffsetEXT(GLuint vaobj, GLuint buffer, GLsizei stride, GLintptr offset);
    void glVertexArrayIndexOffsetEXT(GLuint vaobj, GLuint buffer, GLenum type, GLsizei stride, GLintptr offset);
    void glVertexArrayNormalOffsetEXT(GLuint vaobj, GLuint buffer, GLenum type, GLsizei stride, GLintptr offset);
    void glVertexArrayTexCoordOffsetEXT(GLuint vaobj, GLuint buffer, GLint size, GLenum type, GLsizei stride, GLintptr offset);
    void glVertexArrayMultiTexCoordOffsetEXT(GLuint vaobj, GLuint buffer, GLenum texunit, GLint size, GLenum type, GLsizei stride, GLintptr offset);
    void glVertexArrayFogCoordOffsetEXT(GLuint vaobj, GLuint buffer, GLenum type, GLsizei stride, GLintptr offset);
    void glVertexArraySecondaryColorOffsetEXT(GLuint vaobj, GLuint buffer, GLint size, GLenum type, GLsizei stride, GLintptr offset);
    void glVertexArrayVertexAttribOffsetEXT(GLuint vaobj, GLuint buffer, GLuint index, GLint size, GLenum type, GLboolean normalized, GLsizei stride, GLintptr offset);
    void glVertexArrayVertexAttribIOffsetEXT(GLuint vaobj, GLuint buffer, GLuint index, GLint size, GLenum type, GLsizei stride, GLintptr offset);
    void glEnableVertexArrayEXT(GLuint vaobj, GLenum array);
    void glDisableVertexArrayEXT(GLuint vaobj, GLenum array);
    void glEnableVertexArrayAttribEXT(GLuint vaobj, GLuint index);
    void glDisableVertexArrayAttribEXT(GLuint vaobj, GLuint index);
    void glGetVertexArrayIntegervEXT(GLuint vaobj, GLenum pname, GLint* param);
    void glGetVertexArrayPointervEXT(GLuint vaobj, GLenum pname, void** param);
    void glGetVertexArrayIntegeri_vEXT(GLuint vaobj, GLuint index, GLenum pname, GLint* param);
    void glGetVertexArrayPointeri_vEXT(GLuint vaobj, GLuint index, GLenum pname, void** param);
    void* glMapNamedBufferRangeEXT(GLuint buffer, GLintptr offset, GLsizeiptr length, GLbitfield access);
    void glFlushMappedNamedBufferRangeEXT(GLuint buffer, GLintptr offset, GLsizeiptr length);
    void glNamedBufferStorageEXT(GLuint buffer, GLsizeiptr size, const void* data, GLbitfield flags);
    void glClearNamedBufferDataEXT(GLuint buffer, GLenum internalformat, GLenum format, GLenum type, const void* data);
    void glClearNamedBufferSubDataEXT(GLuint buffer, GLenum internalformat, GLsizeiptr offset, GLsizeiptr size, GLenum format, GLenum type, const void* data);
    void glNamedFramebufferParameteriEXT(GLuint framebuffer, GLenum pname, GLint param);
    void glGetNamedFramebufferParameterivEXT(GLuint framebuffer, GLenum pname, GLint* params);
    void glProgramUniform1dEXT(GLuint program, GLint location, GLdouble x);
    void glProgramUniform2dEXT(GLuint program, GLint location, GLdouble x, GLdouble y);
    void glProgramUniform3dEXT(GLuint program, GLint location, GLdouble x, GLdouble y, GLdouble z);
    void glProgramUniform4dEXT(GLuint program, GLint location, GLdouble x, GLdouble y, GLdouble z, GLdouble w);
    void glProgramUniform1dvEXT(GLuint program, GLint location, GLsizei count, const GLdouble* value);
    void glProgramUniform2dvEXT(GLuint program, GLint location, GLsizei count, const GLdouble* value);
    void glProgramUniform3dvEXT(GLuint program, GLint location, GLsizei count, const GLdouble* value);
    void glProgramUniform4dvEXT(GLuint program, GLint location, GLsizei count, const GLdouble* value);
    void glProgramUniformMatrix2dvEXT(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLdouble* value);
    void glProgramUniformMatrix3dvEXT(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLdouble* value);
    void glProgramUniformMatrix4dvEXT(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLdouble* value);
    void glProgramUniformMatrix2x3dvEXT(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLdouble* value);
    void glProgramUniformMatrix2x4dvEXT(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLdouble* value);
    void glProgramUniformMatrix3x2dvEXT(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLdouble* value);
    void glProgramUniformMatrix3x4dvEXT(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLdouble* value);
    void glProgramUniformMatrix4x2dvEXT(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLdouble* value);
    void glProgramUniformMatrix4x3dvEXT(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLdouble* value);
    void glTextureBufferRangeEXT(GLuint texture, GLenum target, GLenum internalformat, GLuint buffer, GLintptr offset, GLsizeiptr size);
    void glTextureStorage1DEXT(GLuint texture, GLenum target, GLsizei levels, GLenum internalformat, GLsizei width);
    void glTextureStorage2DEXT(GLuint texture, GLenum target, GLsizei levels, GLenum internalformat, GLsizei width, GLsizei height);
    void glTextureStorage3DEXT(GLuint texture, GLenum target, GLsizei levels, GLenum internalformat, GLsizei width, GLsizei height, GLsizei depth);
    void glTextureStorage2DMultisampleEXT(GLuint texture, GLenum target, GLsizei samples, GLenum internalformat, GLsizei width, GLsizei height, GLboolean fixedsamplelocations);
    void glTextureStorage3DMultisampleEXT(GLuint texture, GLenum target, GLsizei samples, GLenum internalformat, GLsizei width, GLsizei height, GLsizei depth, GLboolean fixedsamplelocations);
    void glVertexArrayBindVertexBufferEXT(GLuint vaobj, GLuint bindingindex, GLuint buffer, GLintptr offset, GLsizei stride);
    void glVertexArrayVertexAttribFormatEXT(GLuint vaobj, GLuint attribindex, GLint size, GLenum type, GLboolean normalized, GLuint relativeoffset);
    void glVertexArrayVertexAttribIFormatEXT(GLuint vaobj, GLuint attribindex, GLint size, GLenum type, GLuint relativeoffset);
    void glVertexArrayVertexAttribLFormatEXT(GLuint vaobj, GLuint attribindex, GLint size, GLenum type, GLuint relativeoffset);
    void glVertexArrayVertexAttribBindingEXT(GLuint vaobj, GLuint attribindex, GLuint bindingindex);
    void glVertexArrayVertexBindingDivisorEXT(GLuint vaobj, GLuint bindingindex, GLuint divisor);
    void glVertexArrayVertexAttribLOffsetEXT(GLuint vaobj, GLuint buffer, GLuint index, GLint size, GLenum type, GLsizei stride, GLintptr offset);
    void glTexturePageCommitmentEXT(GLuint texture, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLsizei width, GLsizei height, GLsizei depth, GLboolean commit);
    void glVertexArrayVertexAttribDivisorEXT(GLuint vaobj, GLuint index, GLuint divisor);

    //
    // GL_EXT_draw_instanced
    //

    void glDrawArraysInstancedEXT(GLenum mode, GLint start, GLsizei count, GLsizei primcount);
    void glDrawElementsInstancedEXT(GLenum mode, GLsizei count, GLenum type, const void* indices, GLsizei primcount);

    //
    // GL_EXT_polygon_offset_clamp
    //

    void glPolygonOffsetClampEXT(GLfloat factor, GLfloat units, GLfloat clamp);

    //
    // GL_EXT_raster_multisample
    //

    void glRasterSamplesEXT(GLuint samples, GLboolean fixedsamplelocations);

    //
    // GL_EXT_separate_shader_objects
    //

    void glUseShaderProgramEXT(GLenum type, GLuint program);
    void glActiveProgramEXT(GLuint program);
    GLuint glCreateShaderProgramEXT(GLenum type, const GLchar* string);

    //
    // GL_EXT_shader_framebuffer_fetch_non_coherent
    //

    void glFramebufferFetchBarrierEXT(void);

    //
    // GL_EXT_texture_storage
    //

    void glTexStorage1DEXT(GLenum target, GLsizei levels, GLenum internalformat, GLsizei width);
    void glTexStorage2DEXT(GLenum target, GLsizei levels, GLenum internalformat, GLsizei width, GLsizei height);
    void glTexStorage3DEXT(GLenum target, GLsizei levels, GLenum internalformat, GLsizei width, GLsizei height, GLsizei depth);

    //
    // GL_EXT_window_rectangles
    //

    void glWindowRectanglesEXT(GLenum mode, GLsizei count, const GLint* box);

    //
    // GL_INTEL_framebuffer_CMAA
    //

    void glApplyFramebufferAttachmentCMAAINTEL(void);

    //
    // GL_INTEL_performance_query
    //

    void glBeginPerfQueryINTEL(GLuint queryHandle);
    void glCreatePerfQueryINTEL(GLuint queryId, GLuint* queryHandle);
    void glDeletePerfQueryINTEL(GLuint queryHandle);
    void glEndPerfQueryINTEL(GLuint queryHandle);
    void glGetFirstPerfQueryIdINTEL(GLuint* queryId);
    void glGetNextPerfQueryIdINTEL(GLuint queryId, GLuint* nextQueryId);
    void glGetPerfCounterInfoINTEL(GLuint queryId, GLuint counterId, GLuint counterNameLength, GLchar* counterName, GLuint counterDescLength, GLchar* counterDesc, GLuint* counterOffset, GLuint* counterDataSize, GLuint* counterTypeEnum, GLuint* counterDataTypeEnum, GLuint64* rawCounterMaxValue);
    void glGetPerfQueryDataINTEL(GLuint queryHandle, GLuint flags, GLsizei dataSize, void* data, GLuint* bytesWritten);
    void glGetPerfQueryIdByNameINTEL(GLchar* queryName, GLuint* queryId);
    void glGetPerfQueryInfoINTEL(GLuint queryId, GLuint queryNameLength, GLchar* queryName, GLuint* dataSize, GLuint* noCounters, GLuint* noInstances, GLuint* capsMask);

    //
    // GL_MESA_framebuffer_flip_y
    //

    void glFramebufferParameteriMESA(GLenum target, GLenum pname, GLint param);
    void glGetFramebufferParameterivMESA(GLenum target, GLenum pname, GLint* params);

    //
    // GL_NV_bindless_multi_draw_indirect
    //

    void glMultiDrawArraysIndirectBindlessNV(GLenum mode, const void* indirect, GLsizei drawCount, GLsizei stride, GLint vertexBufferCount);
    void glMultiDrawElementsIndirectBindlessNV(GLenum mode, GLenum type, const void* indirect, GLsizei drawCount, GLsizei stride, GLint vertexBufferCount);

    //
    // GL_NV_bindless_multi_draw_indirect_count
    //

    void glMultiDrawArraysIndirectBindlessCountNV(GLenum mode, const void* indirect, GLsizei drawCount, GLsizei maxDrawCount, GLsizei stride, GLint vertexBufferCount);
    void glMultiDrawElementsIndirectBindlessCountNV(GLenum mode, GLenum type, const void* indirect, GLsizei drawCount, GLsizei maxDrawCount, GLsizei stride, GLint vertexBufferCount);

    //
    // GL_NV_bindless_texture
    //

    GLuint64 glGetTextureHandleNV(GLuint texture);
    GLuint64 glGetTextureSamplerHandleNV(GLuint texture, GLuint sampler);
    void glMakeTextureHandleResidentNV(GLuint64 handle);
    void glMakeTextureHandleNonResidentNV(GLuint64 handle);
    GLuint64 glGetImageHandleNV(GLuint texture, GLint level, GLboolean layered, GLint layer, GLenum format);
    void glMakeImageHandleResidentNV(GLuint64 handle, GLenum access);
    void glMakeImageHandleNonResidentNV(GLuint64 handle);
    void glUniformHandleui64NV(GLint location, GLuint64 value);
    void glUniformHandleui64vNV(GLint location, GLsizei count, const GLuint64* value);
    void glProgramUniformHandleui64NV(GLuint program, GLint location, GLuint64 value);
    void glProgramUniformHandleui64vNV(GLuint program, GLint location, GLsizei count, const GLuint64* values);
    GLboolean glIsTextureHandleResidentNV(GLuint64 handle);
    GLboolean glIsImageHandleResidentNV(GLuint64 handle);

    //
    // GL_NV_blend_equation_advanced
    //

    void glBlendParameteriNV(GLenum pname, GLint value);
    void glBlendBarrierNV(void);

    //
    // GL_NV_clip_space_w_scaling
    //

    void glViewportPositionWScaleNV(GLuint index, GLfloat xcoeff, GLfloat ycoeff);

    //
    // GL_NV_command_list
    //

    void glCreateStatesNV(GLsizei n, GLuint* states);
    void glDeleteStatesNV(GLsizei n, const GLuint* states);
    GLboolean glIsStateNV(GLuint state);
    void glStateCaptureNV(GLuint state, GLenum mode);
    GLuint glGetCommandHeaderNV(GLenum tokenID, GLuint size);
    GLushort glGetStageIndexNV(GLenum shadertype);
    void glDrawCommandsNV(GLenum primitiveMode, GLuint buffer, const GLintptr* indirects, const GLsizei* sizes, GLuint count);
    void glDrawCommandsAddressNV(GLenum primitiveMode, const GLuint64* indirects, const GLsizei* sizes, GLuint count);
    void glDrawCommandsStatesNV(GLuint buffer, const GLintptr* indirects, const GLsizei* sizes, const GLuint* states, const GLuint* fbos, GLuint count);
    void glDrawCommandsStatesAddressNV(const GLuint64* indirects, const GLsizei* sizes, const GLuint* states, const GLuint* fbos, GLuint count);
    void glCreateCommandListsNV(GLsizei n, GLuint* lists);
    void glDeleteCommandListsNV(GLsizei n, const GLuint* lists);
    GLboolean glIsCommandListNV(GLuint list);
    void glListDrawCommandsStatesClientNV(GLuint list, GLuint segment, const void** indirects, const GLsizei* sizes, const GLuint* states, const GLuint* fbos, GLuint count);
    void glCommandListSegmentsNV(GLuint list, GLuint segments);
    void glCompileCommandListNV(GLuint list);
    void glCallCommandListNV(GLuint list);

    //
    // GL_NV_conditional_render
    //

    void glBeginConditionalRenderNV(GLuint id, GLenum mode);
    void glEndConditionalRenderNV(void);

    //
    // GL_NV_conservative_raster
    //

    void glSubpixelPrecisionBiasNV(GLuint xbits, GLuint ybits);

    //
    // GL_NV_conservative_raster_dilate
    //

    void glConservativeRasterParameterfNV(GLenum pname, GLfloat value);

    //
    // GL_NV_conservative_raster_pre_snap_triangles
    //

    void glConservativeRasterParameteriNV(GLenum pname, GLint param);

    //
    // GL_NV_depth_buffer_float
    //

    void glDepthRangedNV(GLdouble zNear, GLdouble zFar);
    void glClearDepthdNV(GLdouble depth);
    void glDepthBoundsdNV(GLdouble zmin, GLdouble zmax);

    //
    // GL_NV_draw_vulkan_image
    //

    void glDrawVkImageNV(GLuint64 vkImage, GLuint sampler, GLfloat x0, GLfloat y0, GLfloat x1, GLfloat y1, GLfloat z, GLfloat s0, GLfloat t0, GLfloat s1, GLfloat t1);
    GLVULKANPROCNV glGetVkProcAddrNV(const GLchar* name);
    void glWaitVkSemaphoreNV(GLuint64 vkSemaphore);
    void glSignalVkSemaphoreNV(GLuint64 vkSemaphore);
    void glSignalVkFenceNV(GLuint64 vkFence);

    //
    // GL_NV_fragment_coverage_to_color
    //

    void glFragmentCoverageColorNV(GLuint color);

    //
    // GL_NV_framebuffer_mixed_samples
    //

    void glCoverageModulationTableNV(GLsizei n, const GLfloat* v);
    void glGetCoverageModulationTableNV(GLsizei bufSize, GLfloat* v);
    void glCoverageModulationNV(GLenum components);

    //
    // GL_NV_framebuffer_multisample_coverage
    //

    void glRenderbufferStorageMultisampleCoverageNV(GLenum target, GLsizei coverageSamples, GLsizei colorSamples, GLenum internalformat, GLsizei width, GLsizei height);

    //
    // GL_NV_gpu_shader5
    //

    void glUniform1i64NV(GLint location, GLint64EXT x);
    void glUniform2i64NV(GLint location, GLint64EXT x, GLint64EXT y);
    void glUniform3i64NV(GLint location, GLint64EXT x, GLint64EXT y, GLint64EXT z);
    void glUniform4i64NV(GLint location, GLint64EXT x, GLint64EXT y, GLint64EXT z, GLint64EXT w);
    void glUniform1i64vNV(GLint location, GLsizei count, const GLint64EXT* value);
    void glUniform2i64vNV(GLint location, GLsizei count, const GLint64EXT* value);
    void glUniform3i64vNV(GLint location, GLsizei count, const GLint64EXT* value);
    void glUniform4i64vNV(GLint location, GLsizei count, const GLint64EXT* value);
    void glUniform1ui64NV(GLint location, GLuint64EXT x);
    void glUniform2ui64NV(GLint location, GLuint64EXT x, GLuint64EXT y);
    void glUniform3ui64NV(GLint location, GLuint64EXT x, GLuint64EXT y, GLuint64EXT z);
    void glUniform4ui64NV(GLint location, GLuint64EXT x, GLuint64EXT y, GLuint64EXT z, GLuint64EXT w);
    void glUniform1ui64vNV(GLint location, GLsizei count, const GLuint64EXT* value);
    void glUniform2ui64vNV(GLint location, GLsizei count, const GLuint64EXT* value);
    void glUniform3ui64vNV(GLint location, GLsizei count, const GLuint64EXT* value);
    void glUniform4ui64vNV(GLint location, GLsizei count, const GLuint64EXT* value);
    void glGetUniformi64vNV(GLuint program, GLint location, GLint64EXT* params);
    void glProgramUniform1i64NV(GLuint program, GLint location, GLint64EXT x);
    void glProgramUniform2i64NV(GLuint program, GLint location, GLint64EXT x, GLint64EXT y);
    void glProgramUniform3i64NV(GLuint program, GLint location, GLint64EXT x, GLint64EXT y, GLint64EXT z);
    void glProgramUniform4i64NV(GLuint program, GLint location, GLint64EXT x, GLint64EXT y, GLint64EXT z, GLint64EXT w);
    void glProgramUniform1i64vNV(GLuint program, GLint location, GLsizei count, const GLint64EXT* value);
    void glProgramUniform2i64vNV(GLuint program, GLint location, GLsizei count, const GLint64EXT* value);
    void glProgramUniform3i64vNV(GLuint program, GLint location, GLsizei count, const GLint64EXT* value);
    void glProgramUniform4i64vNV(GLuint program, GLint location, GLsizei count, const GLint64EXT* value);
    void glProgramUniform1ui64NV(GLuint program, GLint location, GLuint64EXT x);
    void glProgramUniform2ui64NV(GLuint program, GLint location, GLuint64EXT x, GLuint64EXT y);
    void glProgramUniform3ui64NV(GLuint program, GLint location, GLuint64EXT x, GLuint64EXT y, GLuint64EXT z);
    void glProgramUniform4ui64NV(GLuint program, GLint location, GLuint64EXT x, GLuint64EXT y, GLuint64EXT z, GLuint64EXT w);
    void glProgramUniform1ui64vNV(GLuint program, GLint location, GLsizei count, const GLuint64EXT* value);
    void glProgramUniform2ui64vNV(GLuint program, GLint location, GLsizei count, const GLuint64EXT* value);
    void glProgramUniform3ui64vNV(GLuint program, GLint location, GLsizei count, const GLuint64EXT* value);
    void glProgramUniform4ui64vNV(GLuint program, GLint location, GLsizei count, const GLuint64EXT* value);

    //
    // GL_NV_internalformat_sample_query
    //

    void glGetInternalformatSampleivNV(GLenum target, GLenum internalformat, GLsizei samples, GLenum pname, GLsizei count, GLint* params);

    //
    // GL_NV_memory_attachment
    //

    void glGetMemoryObjectDetachedResourcesuivNV(GLuint memory, GLenum pname, GLint first, GLsizei count, GLuint* params);
    void glResetMemoryObjectParameterNV(GLuint memory, GLenum pname);
    void glTexAttachMemoryNV(GLenum target, GLuint memory, GLuint64 offset);
    void glBufferAttachMemoryNV(GLenum target, GLuint memory, GLuint64 offset);
    void glTextureAttachMemoryNV(GLuint texture, GLuint memory, GLuint64 offset);
    void glNamedBufferAttachMemoryNV(GLuint buffer, GLuint memory, GLuint64 offset);

    //
    // GL_NV_memory_object_sparse
    //

    void glBufferPageCommitmentMemNV(GLenum target, GLintptr offset, GLsizeiptr size, GLuint memory, GLuint64 memOffset, GLboolean commit);
    void glTexPageCommitmentMemNV(GLenum target, GLint layer, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLsizei width, GLsizei height, GLsizei depth, GLuint memory, GLuint64 offset, GLboolean commit);
    void glNamedBufferPageCommitmentMemNV(GLuint buffer, GLintptr offset, GLsizeiptr size, GLuint memory, GLuint64 memOffset, GLboolean commit);
    void glTexturePageCommitmentMemNV(GLuint texture, GLint layer, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLsizei width, GLsizei height, GLsizei depth, GLuint memory, GLuint64 offset, GLboolean commit);

    //
    // GL_NV_mesh_shader
    //

    void glDrawMeshTasksNV(GLuint first, GLuint count);
    void glDrawMeshTasksIndirectNV(GLintptr indirect);
    void glMultiDrawMeshTasksIndirectNV(GLintptr indirect, GLsizei drawcount, GLsizei stride);
    void glMultiDrawMeshTasksIndirectCountNV(GLintptr indirect, GLintptr drawcount, GLsizei maxdrawcount, GLsizei stride);

    //
    // GL_NV_path_rendering
    //

    GLuint glGenPathsNV(GLsizei range);
    void glDeletePathsNV(GLuint path, GLsizei range);
    GLboolean glIsPathNV(GLuint path);
    void glPathCommandsNV(GLuint path, GLsizei numCommands, const GLubyte* commands, GLsizei numCoords, GLenum coordType, const void* coords);
    void glPathCoordsNV(GLuint path, GLsizei numCoords, GLenum coordType, const void* coords);
    void glPathSubCommandsNV(GLuint path, GLsizei commandStart, GLsizei commandsToDelete, GLsizei numCommands, const GLubyte* commands, GLsizei numCoords, GLenum coordType, const void* coords);
    void glPathSubCoordsNV(GLuint path, GLsizei coordStart, GLsizei numCoords, GLenum coordType, const void* coords);
    void glPathStringNV(GLuint path, GLenum format, GLsizei length, const void* pathString);
    void glPathGlyphsNV(GLuint firstPathName, GLenum fontTarget, const void* fontName, GLbitfield fontStyle, GLsizei numGlyphs, GLenum type, const void* charcodes, GLenum handleMissingGlyphs, GLuint pathParameterTemplate, GLfloat emScale);
    void glPathGlyphRangeNV(GLuint firstPathName, GLenum fontTarget, const void* fontName, GLbitfield fontStyle, GLuint firstGlyph, GLsizei numGlyphs, GLenum handleMissingGlyphs, GLuint pathParameterTemplate, GLfloat emScale);
    void glWeightPathsNV(GLuint resultPath, GLsizei numPaths, const GLuint* paths, const GLfloat* weights);
    void glCopyPathNV(GLuint resultPath, GLuint srcPath);
    void glInterpolatePathsNV(GLuint resultPath, GLuint pathA, GLuint pathB, GLfloat weight);
    void glTransformPathNV(GLuint resultPath, GLuint srcPath, GLenum transformType, const GLfloat* transformValues);
    void glPathParameterivNV(GLuint path, GLenum pname, const GLint* value);
    void glPathParameteriNV(GLuint path, GLenum pname, GLint value);
    void glPathParameterfvNV(GLuint path, GLenum pname, const GLfloat* value);
    void glPathParameterfNV(GLuint path, GLenum pname, GLfloat value);
    void glPathDashArrayNV(GLuint path, GLsizei dashCount, const GLfloat* dashArray);
    void glPathStencilFuncNV(GLenum func, GLint ref, GLuint mask);
    void glPathStencilDepthOffsetNV(GLfloat factor, GLfloat units);
    void glStencilFillPathNV(GLuint path, GLenum fillMode, GLuint mask);
    void glStencilStrokePathNV(GLuint path, GLint reference, GLuint mask);
    void glStencilFillPathInstancedNV(GLsizei numPaths, GLenum pathNameType, const void* paths, GLuint pathBase, GLenum fillMode, GLuint mask, GLenum transformType, const GLfloat* transformValues);
    void glStencilStrokePathInstancedNV(GLsizei numPaths, GLenum pathNameType, const void* paths, GLuint pathBase, GLint reference, GLuint mask, GLenum transformType, const GLfloat* transformValues);
    void glPathCoverDepthFuncNV(GLenum func);
    void glCoverFillPathNV(GLuint path, GLenum coverMode);
    void glCoverStrokePathNV(GLuint path, GLenum coverMode);
    void glCoverFillPathInstancedNV(GLsizei numPaths, GLenum pathNameType, const void* paths, GLuint pathBase, GLenum coverMode, GLenum transformType, const GLfloat* transformValues);
    void glCoverStrokePathInstancedNV(GLsizei numPaths, GLenum pathNameType, const void* paths, GLuint pathBase, GLenum coverMode, GLenum transformType, const GLfloat* transformValues);
    void glGetPathParameterivNV(GLuint path, GLenum pname, GLint* value);
    void glGetPathParameterfvNV(GLuint path, GLenum pname, GLfloat* value);
    void glGetPathCommandsNV(GLuint path, GLubyte* commands);
    void glGetPathCoordsNV(GLuint path, GLfloat* coords);
    void glGetPathDashArrayNV(GLuint path, GLfloat* dashArray);
    void glGetPathMetricsNV(GLbitfield metricQueryMask, GLsizei numPaths, GLenum pathNameType, const void* paths, GLuint pathBase, GLsizei stride, GLfloat* metrics);
    void glGetPathMetricRangeNV(GLbitfield metricQueryMask, GLuint firstPathName, GLsizei numPaths, GLsizei stride, GLfloat* metrics);
    void glGetPathSpacingNV(GLenum pathListMode, GLsizei numPaths, GLenum pathNameType, const void* paths, GLuint pathBase, GLfloat advanceScale, GLfloat kerningScale, GLenum transformType, GLfloat* returnedSpacing);
    GLboolean glIsPointInFillPathNV(GLuint path, GLuint mask, GLfloat x, GLfloat y);
    GLboolean glIsPointInStrokePathNV(GLuint path, GLfloat x, GLfloat y);
    GLfloat glGetPathLengthNV(GLuint path, GLsizei startSegment, GLsizei numSegments);
    GLboolean glPointAlongPathNV(GLuint path, GLsizei startSegment, GLsizei numSegments, GLfloat distance, GLfloat* x, GLfloat* y, GLfloat* tangentX, GLfloat* tangentY);
    void glMatrixLoad3x2fNV(GLenum matrixMode, const GLfloat* m);
    void glMatrixLoad3x3fNV(GLenum matrixMode, const GLfloat* m);
    void glMatrixLoadTranspose3x3fNV(GLenum matrixMode, const GLfloat* m);
    void glMatrixMult3x2fNV(GLenum matrixMode, const GLfloat* m);
    void glMatrixMult3x3fNV(GLenum matrixMode, const GLfloat* m);
    void glMatrixMultTranspose3x3fNV(GLenum matrixMode, const GLfloat* m);
    void glStencilThenCoverFillPathNV(GLuint path, GLenum fillMode, GLuint mask, GLenum coverMode);
    void glStencilThenCoverStrokePathNV(GLuint path, GLint reference, GLuint mask, GLenum coverMode);
    void glStencilThenCoverFillPathInstancedNV(GLsizei numPaths, GLenum pathNameType, const void* paths, GLuint pathBase, GLenum fillMode, GLuint mask, GLenum coverMode, GLenum transformType, const GLfloat* transformValues);
    void glStencilThenCoverStrokePathInstancedNV(GLsizei numPaths, GLenum pathNameType, const void* paths, GLuint pathBase, GLint reference, GLuint mask, GLenum coverMode, GLenum transformType, const GLfloat* transformValues);
    GLenum glPathGlyphIndexRangeNV(GLenum fontTarget, const void* fontName, GLbitfield fontStyle, GLuint pathParameterTemplate, GLfloat emScale, GLuint* baseAndCount);
    GLenum glPathGlyphIndexArrayNV(GLuint firstPathName, GLenum fontTarget, const void* fontName, GLbitfield fontStyle, GLuint firstGlyphIndex, GLsizei numGlyphs, GLuint pathParameterTemplate, GLfloat emScale);
    GLenum glPathMemoryGlyphIndexArrayNV(GLuint firstPathName, GLenum fontTarget, GLsizeiptr fontSize, const void* fontData, GLsizei faceIndex, GLuint firstGlyphIndex, GLsizei numGlyphs, GLuint pathParameterTemplate, GLfloat emScale);
    void glProgramPathFragmentInputGenNV(GLuint program, GLint location, GLenum genMode, GLint components, const GLfloat* coeffs);
    void glGetProgramResourcefvNV(GLuint program, GLenum programInterface, GLuint index, GLsizei propCount, const GLenum* props, GLsizei count, GLsizei* length, GLfloat* params);

    //
    // GL_NV_sample_locations
    //

    void glFramebufferSampleLocationsfvNV(GLenum target, GLuint start, GLsizei count, const GLfloat* v);
    void glNamedFramebufferSampleLocationsfvNV(GLuint framebuffer, GLuint start, GLsizei count, const GLfloat* v);
    void glResolveDepthValuesNV(void);

    //
    // GL_NV_scissor_exclusive
    //

    void glScissorExclusiveNV(GLint x, GLint y, GLsizei width, GLsizei height);
    void glScissorExclusiveArrayvNV(GLuint first, GLsizei count, const GLint* v);

    //
    // GL_NV_shader_buffer_load
    //

    void glMakeBufferResidentNV(GLenum target, GLenum access);
    void glMakeBufferNonResidentNV(GLenum target);
    GLboolean glIsBufferResidentNV(GLenum target);
    void glMakeNamedBufferResidentNV(GLuint buffer, GLenum access);
    void glMakeNamedBufferNonResidentNV(GLuint buffer);
    GLboolean glIsNamedBufferResidentNV(GLuint buffer);
    void glGetBufferParameterui64vNV(GLenum target, GLenum pname, GLuint64EXT* params);
    void glGetNamedBufferParameterui64vNV(GLuint buffer, GLenum pname, GLuint64EXT* params);
    void glGetIntegerui64vNV(GLenum value, GLuint64EXT* result);
    void glUniformui64NV(GLint location, GLuint64EXT value);
    void glUniformui64vNV(GLint location, GLsizei count, const GLuint64EXT* value);
    void glGetUniformui64vNV(GLuint program, GLint location, GLuint64EXT* params);
    void glProgramUniformui64NV(GLuint program, GLint location, GLuint64EXT value);
    void glProgramUniformui64vNV(GLuint program, GLint location, GLsizei count, const GLuint64EXT* value);

    //
    // GL_NV_shading_rate_image
    //

    void glBindShadingRateImageNV(GLuint texture);
    void glGetShadingRateImagePaletteNV(GLuint viewport, GLuint entry, GLenum* rate);
    void glGetShadingRateSampleLocationivNV(GLenum rate, GLuint samples, GLuint index, GLint* location);
    void glShadingRateImageBarrierNV(GLboolean synchronize);
    void glShadingRateImagePaletteNV(GLuint viewport, GLuint first, GLsizei count, const GLenum* rates);
    void glShadingRateSampleOrderNV(GLenum order);
    void glShadingRateSampleOrderCustomNV(GLenum rate, GLuint samples, const GLint* locations);

    //
    // GL_NV_texture_barrier
    //

    void glTextureBarrierNV(void);

    //
    // GL_NV_vertex_attrib_integer_64bit
    //

    void glVertexAttribL1i64NV(GLuint index, GLint64EXT x);
    void glVertexAttribL2i64NV(GLuint index, GLint64EXT x, GLint64EXT y);
    void glVertexAttribL3i64NV(GLuint index, GLint64EXT x, GLint64EXT y, GLint64EXT z);
    void glVertexAttribL4i64NV(GLuint index, GLint64EXT x, GLint64EXT y, GLint64EXT z, GLint64EXT w);
    void glVertexAttribL1i64vNV(GLuint index, const GLint64EXT* v);
    void glVertexAttribL2i64vNV(GLuint index, const GLint64EXT* v);
    void glVertexAttribL3i64vNV(GLuint index, const GLint64EXT* v);
    void glVertexAttribL4i64vNV(GLuint index, const GLint64EXT* v);
    void glVertexAttribL1ui64NV(GLuint index, GLuint64EXT x);
    void glVertexAttribL2ui64NV(GLuint index, GLuint64EXT x, GLuint64EXT y);
    void glVertexAttribL3ui64NV(GLuint index, GLuint64EXT x, GLuint64EXT y, GLuint64EXT z);
    void glVertexAttribL4ui64NV(GLuint index, GLuint64EXT x, GLuint64EXT y, GLuint64EXT z, GLuint64EXT w);
    void glVertexAttribL1ui64vNV(GLuint index, const GLuint64EXT* v);
    void glVertexAttribL2ui64vNV(GLuint index, const GLuint64EXT* v);
    void glVertexAttribL3ui64vNV(GLuint index, const GLuint64EXT* v);
    void glVertexAttribL4ui64vNV(GLuint index, const GLuint64EXT* v);
    void glGetVertexAttribLi64vNV(GLuint index, GLenum pname, GLint64EXT* params);
    void glGetVertexAttribLui64vNV(GLuint index, GLenum pname, GLuint64EXT* params);
    void glVertexAttribLFormatNV(GLuint index, GLint size, GLenum type, GLsizei stride);

    //
    // GL_NV_vertex_buffer_unified_memory
    //

    void glBufferAddressRangeNV(GLenum pname, GLuint index, GLuint64EXT address, GLsizeiptr length);
    void glVertexFormatNV(GLint size, GLenum type, GLsizei stride);
    void glNormalFormatNV(GLenum type, GLsizei stride);
    void glColorFormatNV(GLint size, GLenum type, GLsizei stride);
    void glIndexFormatNV(GLenum type, GLsizei stride);
    void glTexCoordFormatNV(GLint size, GLenum type, GLsizei stride);
    void glEdgeFlagFormatNV(GLsizei stride);
    void glSecondaryColorFormatNV(GLint size, GLenum type, GLsizei stride);
    void glFogCoordFormatNV(GLenum type, GLsizei stride);
    void glVertexAttribFormatNV(GLuint index, GLint size, GLenum type, GLboolean normalized, GLsizei stride);
    void glVertexAttribIFormatNV(GLuint index, GLint size, GLenum type, GLsizei stride);
    void glGetIntegerui64i_vNV(GLenum value, GLuint index, GLuint64EXT* result);

    //
    // GL_NV_viewport_swizzle
    //

    void glViewportSwizzleNV(GLuint index, GLenum swizzlex, GLenum swizzley, GLenum swizzlez, GLenum swizzlew);

    //
    // GL_OVR_multiview
    //

    void glFramebufferTextureMultiviewOVR(GLenum target, GLenum attachment, GLuint texture, GLint level, GLint baseViewIndex, GLsizei numViews);
    void glNamedFramebufferTextureMultiviewOVR(GLuint framebuffer, GLenum attachment, GLuint texture, GLint level, GLint baseViewIndex, GLsizei numViews);
}
#endif