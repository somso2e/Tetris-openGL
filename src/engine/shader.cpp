#include "shader.hpp"

#include "utils.hpp"

#include <GLFW/glfw3.h>
#include <glm/gtc/type_ptr.hpp>

#include <sstream>
void Shader::compile(std::string vertexFile, std::string fragmentFile) {
    id = glCreateProgram();
    std::string vertexCode = getShaderFileContent(vertexFile);
    std::string fragmentCode = getShaderFileContent(fragmentFile);
    unsigned int vertexShader =
        compileSourceFile(GL_VERTEX_SHADER, vertexCode.c_str());
    unsigned int fragmentShader =
        compileSourceFile(GL_FRAGMENT_SHADER, fragmentCode.c_str());
    glAttachShader(id, vertexShader);
    glAttachShader(id, fragmentShader);
    glLinkProgram(id);
    glValidateProgram(id);
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
}

unsigned int Shader::compileSourceFile(unsigned int type, const char *source) {
    unsigned int id = glCreateShader(type);
    glShaderSource(id, 1, &source, nullptr);
    glCompileShader(id);
    int result;
    glGetShaderiv(id, GL_COMPILE_STATUS, &result);

    if (result == GL_FALSE) {
        int length;
        glGetShaderiv(id, GL_INFO_LOG_LENGTH, &length);
        // char* message = (char*)_malloca(length * sizeof(char));
        char message[length];
        glGetShaderInfoLog(id, length, &length, message);
        utils::log(
            "[ERROR](Shader) Failed to compile " +
            std::string(type == GL_VERTEX_SHADER ? "vertex " : "fragment ") +
            message);
        glDeleteShader(id);
        return 0;
    }

    return id;
}

void Shader::setMatrix4(const char *name, glm::mat4 matrix) {
    use();
    glUniformMatrix4fv(glGetUniformLocation(id, name), 1, false,
                       glm::value_ptr(matrix));
}

void Shader::setUniform1iv(const char *name, GLsizei count,
                           const GLint *value) {
    use();
    auto loc = glGetUniformLocation(id, name);
    glUniform1iv(loc, count, value);
}

void Shader::use() {
    glUseProgram(id);
}

void Shader::Delete() {
    glDeleteProgram(id);
}

std::string Shader::getShaderFileContent(const std::string &filepath) {
    std::ifstream file(filepath);
    if (!file.good()) {
        utils::log(std::string("[ERROR](Shader) Shader File ") + filepath +
                   " does not exist.");
    }
    std::stringstream buffer;
    buffer << file.rdbuf();
    file.close();
    return buffer.str();
}
