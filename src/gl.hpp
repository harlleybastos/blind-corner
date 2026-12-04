#pragma once

#include <SDL3/SDL.h>
#include <SDL3/SDL_opengl.h>
#include <stdexcept>

template<class Function>

Function load(const char* name) {
    const auto address = SDL_GL_GetProcAddress(name);

    if (!address) throw std::runtime_error(name);

    return reinterpret_cast<Function>(address);
}

struct Gl {
    #define GL_FN(type, name) const type name = load<type>(#name);

    GL_FN(PFNGLCREATESHADERPROC, glCreateShader)

    GL_FN(PFNGLSHADERSOURCEPROC, glShaderSource)

    GL_FN(PFNGLCOMPILESHADERPROC, glCompileShader)

    GL_FN(PFNGLGETSHADERIVPROC, glGetShaderiv)

    GL_FN(PFNGLGETSHADERINFOLOGPROC, glGetShaderInfoLog)

    GL_FN(PFNGLCREATEPROGRAMPROC, glCreateProgram)

    GL_FN(PFNGLATTACHSHADERPROC, glAttachShader)

    GL_FN(PFNGLLINKPROGRAMPROC, glLinkProgram)

    GL_FN(PFNGLGETPROGRAMIVPROC, glGetProgramiv)

    GL_FN(PFNGLGETPROGRAMINFOLOGPROC, glGetProgramInfoLog)

    GL_FN(PFNGLDELETESHADERPROC, glDeleteShader)

    GL_FN(PFNGLDETACHSHADERPROC, glDetachShader)

    GL_FN(PFNGLUSEPROGRAMPROC, glUseProgram)

    GL_FN(PFNGLGETUNIFORMLOCATIONPROC, glGetUniformLocation)

    GL_FN(PFNGLUNIFORMMATRIX4FVPROC, glUniformMatrix4fv)

    GL_FN(PFNGLGENVERTEXARRAYSPROC, glGenVertexArrays)

    GL_FN(PFNGLBINDVERTEXARRAYPROC, glBindVertexArray)

    GL_FN(PFNGLGENBUFFERSPROC, glGenBuffers)

    GL_FN(PFNGLBINDBUFFERPROC, glBindBuffer)

    GL_FN(PFNGLBUFFERDATAPROC, glBufferData)

    GL_FN(PFNGLENABLEVERTEXATTRIBARRAYPROC, glEnableVertexAttribArray)

    GL_FN(PFNGLVERTEXATTRIBPOINTERPROC, glVertexAttribPointer)

    GL_FN(PFNGLUNIFORM3FVPROC, glUniform3fv)

    GL_FN(PFNGLUNIFORM1IPROC, glUniform1i)

    GL_FN(PFNGLDELETEPROGRAMPROC, glDeleteProgram)

    GL_FN(PFNGLDELETEBUFFERSPROC, glDeleteBuffers)

    GL_FN(PFNGLDELETEVERTEXARRAYSPROC, glDeleteVertexArrays)

    #undef GL_FN
};