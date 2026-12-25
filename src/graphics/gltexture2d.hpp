#ifndef GLTEXTURE2D_HPP
#define GLTEXTURE2D_HPP

#include "classsemantics.hpp"
#include "glstatus.hpp"

#include <glad/gl.h>

namespace gl {

class Texture2D final {
public:
    NonCopyable(Texture2D)
    NonMovable(Texture2D)

    Texture2D() = default;

    ~Texture2D()
    {
        destroy();
    }

    [[nodiscard]] Status create() noexcept
    {
        if (m_id != 0) {
            return Status(GL_NO_ERROR);
        }

        glGenTextures(1, &m_id);

        return Status(glGetError());
    }

    void destroy() noexcept
    {
        if (m_id != 0) {
            glDeleteTextures(1, &m_id);
            m_id = 0;
        }
    }

    void bind() const noexcept
    {
        glBindTexture(GL_TEXTURE_2D, m_id);
    }

    static void unbind() noexcept
    {
        glBindTexture(GL_TEXTURE_2D, 0);
    }

    [[nodiscard]] Status setData(
        GLsizei width,
        GLsizei height,
        GLint internalFormat,
        GLenum format,
        GLenum type,
        const void *data,
        GLint level = 0) const noexcept
    {
        glTexImage2D(
            GL_TEXTURE_2D,
            level,
            internalFormat,
            width,
            height,
            0,
            format,
            type,
            data
        );

        return Status(glGetError());
    }

    [[nodiscard]] Status allocate(
        GLsizei width,
        GLsizei height,
        GLint internalFormat,
        GLenum format,
        GLenum type,
        GLint level = 0) const noexcept
    {
        return setData(
            width,
            height,
            internalFormat,
            format,
            type,
            nullptr,
            level
        );
    }

    [[nodiscard]] Status update(
        GLint x,
        GLint y,
        GLsizei width,
        GLsizei height,
        GLenum format,
        GLenum type,
        const void *data,
        GLint level = 0) const noexcept
    {
        glTexSubImage2D(
            GL_TEXTURE_2D,
            level,
            x,
            y,
            width,
            height,
            format,
            type,
            data
        );

        return Status(glGetError());
    }

    void setParameter(
        GLenum name,
        GLint value) const noexcept
    {
        glTexParameteri(GL_TEXTURE_2D, name, value);
    }

    void setParameter(
        GLenum name,
        GLfloat value) const noexcept
    {
        glTexParameterf(GL_TEXTURE_2D, name, value);
    }

    [[nodiscard]] Status generateMipmaps() const noexcept
    {
        glGenerateMipmap(GL_TEXTURE_2D);

        return Status(glGetError());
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

#endif // GLTEXTURE2D_HPP