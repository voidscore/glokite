#include "glfwruntime.hpp"

#include <GLFW/glfw3.h>

GLFWRuntime::~GLFWRuntime()
{
    terminate();
}

bool GLFWRuntime::initialize()
{
    if (m_initialized) {
        return m_error.success();
    }

    if (glfwInit() != GLFW_TRUE) {
        const char *description = nullptr;
        const int code = glfwGetError(&description);

        return m_error.fail(
            description ? description : "GLFW initialization failed",
            code
        );
    }

    m_initialized = true;

    return m_error.success();
}

void GLFWRuntime::terminate() noexcept
{
    if (m_initialized) {
        glfwTerminate();
        m_initialized = false;
    }
}

void GLFWRuntime::pollEvents()
{
    glfwPollEvents();
}

bool GLFWRuntime::isInitialized() const noexcept
{
    return m_initialized;
}

const ErrorState &GLFWRuntime::error() const noexcept
{
    return m_error;
}
