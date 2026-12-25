#ifndef GLSHADER_HPP
#define GLSHADER_HPP

#include "classsemantics.hpp"
#include "glstatus.hpp"

#include <glad/gl.h>
#include <string>

namespace gl {

class Shader final {
public:
    NonCopyable(Shader)
    NonMovable(Shader)

    Shader() = default;

    ~Shader()
    {
        destroy();
    }

    [[nodiscard]] Status create(GLenum type) noexcept
    {
        if (m_id != 0) {
            return Status(GL_NO_ERROR);
        }

        m_id = glCreateShader(type);

        return Status(glGetError());
    }

    void destroy() noexcept
    {
        if (m_id != 0) {
            glDeleteShader(m_id);
            m_id = 0;
        }
    }

    void setSource(const char *source) noexcept
    {
        glShaderSource(m_id, 1, &source, nullptr);
    }

    [[nodiscard]] bool compile() noexcept
    {
        glCompileShader(m_id);

        return isCompiled();
    }

    [[nodiscard]] bool isCompiled() const noexcept
    {
        GLint status = GL_FALSE;

        glGetShaderiv(m_id, GL_COMPILE_STATUS, &status);

        return status == GL_TRUE;
    }

    [[nodiscard]] std::string infoLog() const
    {
        GLint length = 0;

        glGetShaderiv(m_id, GL_INFO_LOG_LENGTH, &length);

        if (length <= 1) {
            return {};
        }

        std::string log(length, '\0');
        GLsizei written = 0;

        glGetShaderInfoLog(
            m_id,
            length,
            &written,
            log.data()
        );

        log.resize(written);

        return log;
    }

    [[nodiscard]] bool isCreated() const noexcept
    {
        return m_id != 0;
    }

    [[nodiscard]] GLuint id() const noexcept
    {
        return m_id;
    }

private:
    GLuint m_id = 0;
};

} // namespace gl

#endif // GLSHADER_HPP