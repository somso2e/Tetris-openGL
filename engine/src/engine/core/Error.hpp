#pragma once
#include <glad/glad.h>
#include <GLFW/glfw3.h>

namespace engine {

void GLAPIENTRY messageCallback(GLenum source, GLenum type, GLuint id,
                                GLenum severity, GLsizei length,
                                const GLchar *message, const void *userParam);

const char *glGetErrorString(GLenum error);
void _glCheckErrors(const char *filename, int line);

#define glCheckErrors() ::engine::_glCheckErrors(__FILE__, __LINE__)

}  // namespace engine
