#ifndef GLVERTEXARRAY_HPP
#define GLVERTEXARRAY_HPP

#include "classsemantics.hpp"
#include "glstatus.hpp"

#include <glad/gl.h>
#include <cstddef>

namespace gl {

class VertexArray final {
public:
    NonCopyable(VertexArray)
    NonMovable(VertexArray)

    VertexArray() = default;

    ~VertexArray()
    {
        destroy();
    }

    [[nodiscard]] Status create() noexcept
    {
        if (m_id != 0) {
            return Status(GL_NO_ERROR);
        }

        glGenVertexArrays(1, &m_id);

        return Status(glGetError());
    }

    void destroy() noexcept
    {
        if (m_id != 0) {
            glDeleteVertexArrays(1, &m_id);
            m_id = 0;
        }
    }

    void bind() const noexcept
    {
        glBindVertexArray(m_id);
    }

    static void unbind() noexcept
    {
        glBindVertexArray(0);
    }

    [[nodiscard]] Status setAttribute(
        GLuint index,
        GLint size,
        GLenum type,
        GLboolean normalized,
        GLsizei stride,
        std::size_t offset) const noexcept
    {
        glVertexAttribPointer(
            index,
            size,
            type,
            normalized,
            stride,
            reinterpret_cast<const void *>(offset)
        );

        return Status(glGetError());
    }

    [[nodiscard]] Status setIntegerAttribute(
        GLuint index,
        GLint size,
        GLenum type,
        GLsizei stride,
        std::size_t offset) const noexcept
    {
        glVertexAttribIPointer(
            index,
            size,
            type,
            stride,
            reinterpret_cast<const void *>(offset)
        );

        return Status(glGetError());
    }

    void enableAttribute(GLuint index) const noexcept
    {
        glEnableVertexAttribArray(index);
    }

    void disableAttribute(GLuint index) const noexcept
    {
        glDisableVertexAttribArray(index);
    }

    void setAttributeDivisor(
        GLuint index,
        GLuint divisor) const noexcept
    {
        glVertexAttribDivisor(index, divisor);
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

#endif // GLVERTEXARRAY_HPP