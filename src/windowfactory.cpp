#include "windowfactory.hpp"

WindowFactory::WindowFactory(const gl::Config &config)
    : m_glConfig(config)
{
}

std::unique_ptr<Window> WindowFactory::create(
    const WindowConfig &config,
    const Window *shared)
{
    glfwDefaultWindowHints();

    glfwWindowHint(
        GLFW_CONTEXT_VERSION_MAJOR, m_glConfig.major
    );

    glfwWindowHint(
        GLFW_CONTEXT_VERSION_MINOR, m_glConfig.minor
    );

    glfwWindowHint(
        GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE
    );

    glfwWindowHint(
        GLFW_OPENGL_DEBUG_CONTEXT, m_glConfig.debugContext
    );

    glfwWindowHint(GLFW_RESIZABLE, config.resizable);
    glfwWindowHint(GLFW_VISIBLE, config.visible);

    auto *handle = glfwCreateWindow(
        config.width,
        config.height,
        config.title.c_str(),
        nullptr,
        shared ? shared->handle() : nullptr
    );

    if (!handle) {
        const char *description = nullptr;
        const int code = glfwGetError(&description);

        m_error.fail(
            description ? description : "Window creation failed",
            code
        );

        return nullptr;
    }

    m_error.clear();

    return std::unique_ptr<Window>(new Window(handle));    
}

const ErrorState &WindowFactory::error() const noexcept
{
    return m_error;
}
