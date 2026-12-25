#ifndef GLUNIFORMS_HPP
#define GLUNIFORMS_HPP

#include "classsemantics.hpp"
#include "glshaderprogram.hpp"

#include <glad/gl.h>

#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>

namespace gl {

class Uniforms final {
public:
    NonCopyable(Uniforms)
    NonMovable(Uniforms)

    explicit Uniforms(const ShaderProgram &program) noexcept
        : m_program(program)
    {
    }

    [[nodiscard]] GLint location(
        const char *name) const noexcept
    {
        return m_program.uniformLocation(name);
    }

    // Scalar values.

    void set(GLint location, bool value) const noexcept
    {
        glUniform1i(location, value ? GL_TRUE : GL_FALSE);
    }

    void set(GLint location, GLint value) const noexcept
    {
        glUniform1i(location, value);
    }

    void set(GLint location, GLuint value) const noexcept
    {
        glUniform1ui(location, value);
    }

    void set(GLint location, GLfloat value) const noexcept
    {
        glUniform1f(location, value);
    }

    // Floating-point vectors.

    void set(GLint location, const glm::vec2 &value) const noexcept
    {
        glUniform2fv(location, 1, glm::value_ptr(value));
    }

    void set(GLint location, const glm::vec3 &value) const noexcept
    {
        glUniform3fv(location, 1, glm::value_ptr(value));
    }

    void set(GLint location, const glm::vec4 &value) const noexcept
    {
        glUniform4fv(location, 1, glm::value_ptr(value));
    }

    // Signed integer vectors.

    void set(GLint location, const glm::ivec2 &value) const noexcept
    {
        glUniform2iv(location, 1, glm::value_ptr(value));
    }

    void set(GLint location, const glm::ivec3 &value) const noexcept
    {
        glUniform3iv(location, 1, glm::value_ptr(value));
    }

    void set(GLint location, const glm::ivec4 &value) const noexcept
    {
        glUniform4iv(location, 1, glm::value_ptr(value));
    }

    // Unsigned integer vectors.

    void set(GLint location, const glm::uvec2 &value) const noexcept
    {
        glUniform2uiv(location, 1, glm::value_ptr(value));
    }

    void set(GLint location, const glm::uvec3 &value) const noexcept
    {
        glUniform3uiv(location, 1, glm::value_ptr(value));
    }

    void set(GLint location, const glm::uvec4 &value) const noexcept
    {
        glUniform4uiv(location, 1, glm::value_ptr(value));
    }

    // Boolean vectors.

    void set(GLint location, const glm::bvec2 &value) const noexcept
    {
        glUniform2i(location, value.x, value.y);
    }

    void set(GLint location, const glm::bvec3 &value) const noexcept
    {
        glUniform3i(location, value.x, value.y, value.z);
    }

    void set(GLint location, const glm::bvec4 &value) const noexcept
    {
        glUniform4i(location, value.x, value.y, value.z, value.w);
    }

    // Square matrices.

    void set(GLint location, const glm::mat2 &value) const noexcept
    {
        glUniformMatrix2fv(
            location, 1, GL_FALSE, glm::value_ptr(value)
        );
    }

    void set(GLint location, const glm::mat3 &value) const noexcept
    {
        glUniformMatrix3fv(
            location, 1, GL_FALSE, glm::value_ptr(value)
        );
    }

    void set(GLint location, const glm::mat4 &value) const noexcept
    {
        glUniformMatrix4fv(
            location, 1, GL_FALSE, glm::value_ptr(value)
        );
    }

    // Non-square matrices.

    void set(GLint location, const glm::mat2x3 &value) const noexcept
    {
        glUniformMatrix2x3fv(
            location, 1, GL_FALSE, glm::value_ptr(value)
        );
    }

    void set(GLint location, const glm::mat2x4 &value) const noexcept
    {
        glUniformMatrix2x4fv(
            location, 1, GL_FALSE, glm::value_ptr(value)
        );
    }

    void set(GLint location, const glm::mat3x2 &value) const noexcept
    {
        glUniformMatrix3x2fv(
            location, 1, GL_FALSE, glm::value_ptr(value)
        );
    }

    void set(GLint location, const glm::mat3x4 &value) const noexcept
    {
        glUniformMatrix3x4fv(
            location, 1, GL_FALSE, glm::value_ptr(value)
        );
    }

    void set(GLint location, const glm::mat4x2 &value) const noexcept
    {
        glUniformMatrix4x2fv(
            location, 1, GL_FALSE, glm::value_ptr(value)
        );
    }

    void set(GLint location, const glm::mat4x3 &value) const noexcept
    {
        glUniformMatrix4x3fv(
            location, 1, GL_FALSE, glm::value_ptr(value)
        );
    }

    // Set uniform by name.

    template<typename T>
    [[nodiscard]] bool set(
        const char *name,
        const T &value) const noexcept
    {
        const GLint loc = location(name);

        if (loc == -1) {
            return false;
        }

        set(loc, value);

        return true;
    }

private:
    const ShaderProgram &m_program;
};

} // namespace gl

#endif // GLUNIFORMS_HPP