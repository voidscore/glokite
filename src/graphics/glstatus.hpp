#ifndef GLSTATUS_HPP
#define GLSTATUS_HPP

#include <glad/gl.h>

namespace gl {

class Status final {
public:
    constexpr explicit Status(GLenum code = GL_NO_ERROR) noexcept
        : m_code(code)
    {
    }

    constexpr explicit operator bool() const noexcept
    {
        return m_code == GL_NO_ERROR;
    }

    [[nodiscard]] constexpr GLenum code() const noexcept
    {
        return m_code;
    }

private:
    GLenum m_code;
};

}

#endif // GLSTATUS_HPP