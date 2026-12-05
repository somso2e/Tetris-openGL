#pragma once
#include <glad/glad.h>
#include <glm/gtc/type_ptr.hpp>

#include <string>

namespace engine {

class Shader {
public:
    Shader();
    ~Shader();

    void compile(std::string vertexFile, std::string fragmentFile);
    void setMatrix4(const char *name, glm::mat4 matrix);
    void setUniform1iv(const char *name, GLsizei count, const GLint *value);
    void use();

private:
    unsigned int compileSourceFile(unsigned int type, const char *source);
    std::string getShaderFileContent(const std::string &filepath);

    GLuint id_ = 0;
};

}  // namespace engine
