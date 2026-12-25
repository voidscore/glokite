#ifndef GLSHADERPROGRAM_HPP
#define GLSHADERPROGRAM_HPP

#include "classsemantics.hpp"
#include "glstatus.hpp"
#include "glshader.hpp"

#include <glad/gl.h>
#include <string>

namespace gl {

class ShaderProgram final {
public:
    NonCopyable(ShaderProgram)
    NonMovable(ShaderProgram)

    ShaderProgram() = default;

    ~ShaderProgram()
    {
        destroy();
    }

    [[nodiscard]] Status create() noexcept
    {
        if (m_id != 0) {
            return Status(GL_NO_ERROR);
        }

        m_id = glCreateProgram();

        return Status(glGetError());
    }

    void destroy() noexcept
    {
        if (m_id != 0) {
            glDeleteProgram(m_id);
            m_id = 0;
        }
    }

    void attach(const Shader &shader) noexcept
    {
        glAttachShader(m_id, shader.id());
    }

    void detach(const Shader &shader) noexcept
    {
        glDetachShader(m_id, shader.id());
    }

    [[nodiscard]] bool link() noexcept
    {
        glLinkProgram(m_id);

        return isLinked();
    }

    [[nodiscard]] bool isLinked() const noexcept
    {
        GLint status = GL_FALSE;

        glGetProgramiv(m_id, GL_LINK_STATUS, &status);

        return status == GL_TRUE;
    }

    void bind() const noexcept
    {
        glUseProgram(m_id);
    }

    static void unbind() noexcept
    {
        glUseProgram(0);
    }

    [[nodiscard]] std::string infoLog() const
    {
        GLint length = 0;

        glGetProgramiv(m_id, GL_INFO_LOG_LENGTH, &length);

        if (length <= 1) {
            return {};
        }

        std::string log(length, '\0');
        GLsizei written = 0;

        glGetProgramInfoLog(
            m_id,
            length,
            &written,
            log.data()
        );

        log.resize(written);

        return log;
    }

    [[nodiscard]] GLint uniformLocation(
        const char *name) const noexcept
    {
        return glGetUniformLocation(m_id, name);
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

#endif // GLSHADERPROGRAM_HPP