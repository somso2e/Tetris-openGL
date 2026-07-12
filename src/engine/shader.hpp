#ifndef SHADER_HPP
#define SHADER_HPP

#include <glad/glad.h>
#include <glm/glm.hpp>

#include <string>
class Shader {
public:
    unsigned int id;

    void compile(std::string vertexFile, std::string fragmentFile);
    void setMatrix4(const char *name, glm::mat4 matrix);
    void setUniform1iv(const char *name, GLsizei count, const GLint *value);
    void use();
    void Delete();

private:
    unsigned int compileSourceFile(unsigned int type, const char *source);
    std::string getShaderFileContent(const std::string &filepath);
};
#endif
