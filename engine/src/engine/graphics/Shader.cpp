#include "Shader.hpp"

#include "engine/utils/logging.hpp"

#include <glad/glad.h>

#include <fstream>
#include <sstream>

namespace engine {

Shader::Shader() = default;

Shader::~Shader() {
    if (id_ != 0) {
        glDeleteProgram(id_);
    }
}

void Shader::compile(std::string vertexFile, std::string fragmentFile) {
    id_ = glCreateProgram();
    std::string vertexCode = getShaderFileContent(vertexFile);
    std::string fragmentCode = getShaderFileContent(fragmentFile);
    unsigned int vertexShader =
        compileSourceFile(GL_VERTEX_SHADER, vertexCode.c_str());
    unsigned int fragmentShader =
        compileSourceFile(GL_FRAGMENT_SHADER, fragmentCode.c_str());
    glAttachShader(id_, vertexShader);
    glAttachShader(id_, fragmentShader);
    glLinkProgram(id_);
    glValidateProgram(id_);
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
}

unsigned int Shader::compileSourceFile(unsigned int type, const char *source) {
    unsigned int ID = glCreateShader(type);
    glShaderSource(ID, 1, &source, nullptr);
    glCompileShader(ID);
    int result;
    glGetShaderiv(ID, GL_COMPILE_STATUS, &result);

    if (result == GL_FALSE) {
        int length;
        glGetShaderiv(ID, GL_INFO_LOG_LENGTH, &length);
        // char* message = (char*)_malloca(length * sizeof(char));
        char message[length];
        glGetShaderInfoLog(ID, length, &length, message);
        log("[ERROR](Shader)Failed to compile " +
            std::string(type == GL_VERTEX_SHADER ? "vertex " : "fragment ") +
            message);
        glDeleteShader(ID);
        return 0;
    }

    return ID;
}

void Shader::setMatrix4(const char *name, glm::mat4 matrix) {
    use();
    glUniformMatrix4fv(glGetUniformLocation(id_, name), 1, false,
                       glm::value_ptr(matrix));
}

void Shader::setUniform1iv(const char *name, GLsizei count,
                           const GLint *value) {
    use();
    auto loc = glGetUniformLocation(id_, name);
    glUniform1iv(loc, count, value);
}

void Shader::use() {
    glUseProgram(id_);
}

std::string Shader::getShaderFileContent(const std::string &filepath) {
    std::ifstream file(filepath);
    if (!file.good()) {
        log(std::string("[ERROR](Shader) Shader File ") + filepath +
            " does not exist.");
    }
    std::stringstream buffer;
    buffer << file.rdbuf();
    file.close();
    return buffer.str();
}

}  // namespace engine
