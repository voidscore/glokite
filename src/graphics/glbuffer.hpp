#ifndef GLBUFFER_HPP
#define GLBUFFER_HPP

#include "classsemantics.hpp"
#include "glstatus.hpp"

#include <glad/gl.h>

namespace gl {

template<GLenum Target>
class Buffer final {
public:
    NonCopyable(Buffer)
    NonMovable(Buffer)

    Buffer() = default;

    ~Buffer()
    {
        destroy();
    }

    [[nodiscard]] Status create() noexcept
    {
        if (m_id != 0) {
            return Status(GL_NO_ERROR);
        }

        glGenBuffers(1, &m_id);

        return Status(glGetError());
    }

    void destroy() noexcept
    {
        if (m_id != 0) {
            glDeleteBuffers(1, &m_id);
            m_id = 0;
        }
    }

    void bind() const noexcept
    {
        glBindBuffer(Target, m_id);
    }

    static void unbind() noexcept
    {
        glBindBuffer(Target, 0);
    }

    [[nodiscard]] Status setData(
        const void *data,
        GLsizeiptr size,
        GLenum usage = GL_STATIC_DRAW) noexcept
    {
        glBufferData(Target, size, data, usage);

        return Status(glGetError());
    }

    [[nodiscard]] Status allocate(
        GLsizeiptr size,
        GLenum usage = GL_STATIC_DRAW) noexcept
    {
        return setData(nullptr, size, usage);
    }

    [[nodiscard]] Status update(
        GLintptr offset,
        const void *data,
        GLsizeiptr size) noexcept
    {
        glBufferSubData(Target, offset, size, data);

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

using VertexBuffer = Buffer<GL_ARRAY_BUFFER>;
using IndexBuffer = Buffer<GL_ELEMENT_ARRAY_BUFFER>;
using UniformBuffer = Buffer<GL_UNIFORM_BUFFER>;

} // namespace gl

#endif // GLBUFFER_HPP