#ifndef GLLOADER_HPP
#define GLLOADER_HPP

#include <glad/gl.h>
#include <GLFW/glfw3.h>

namespace gl {

[[nodiscard]] inline bool loadFunctions() noexcept
{
    if (!glfwGetCurrentContext()) {
        return false;
    }

    return gladLoadGL(
        glfwGetProcAddress
    ) != 0;
}

} // namespace gl

#endif // GLLOADER_HPP