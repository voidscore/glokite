#include "window.hpp"

Window::~Window()
{
    glfwDestroyWindow(m_handle);
}

void Window::setCallbacks(WindowCallbacks callbacks)
{
    m_callbacks = std::move(callbacks);
}

void Window::makeContextCurrent() const noexcept
{
    glfwMakeContextCurrent(m_handle);
}

bool Window::shouldClose() const noexcept
{
    return glfwWindowShouldClose(m_handle);
}

void Window::swapBuffers() const noexcept
{
    glfwSwapBuffers(m_handle);
}

void Window::size(int &width, int &height) const noexcept
{
    glfwGetWindowSize(m_handle, &width, &height);
}

void Window::framebufferSize(int &width, int &height) const noexcept
{
    glfwGetFramebufferSize(m_handle, &width, &height);
}

void Window::cursorPosition(double &x, double &y) const noexcept
{
    glfwGetCursorPos(m_handle, &x, &y);
}

GLFWwindow *Window::handle() const noexcept
{
    return m_handle;
}

Window::Window(GLFWwindow *handle)
    : m_handle(handle)
{
    registerCallbacks();
}

void Window::registerCallbacks() noexcept
{
    glfwSetWindowUserPointer(m_handle, this);

    glfwSetWindowSizeCallback(
        m_handle,
        [](GLFWwindow *handle, int width, int height) {
            auto *self = static_cast<Window *>(
                glfwGetWindowUserPointer(handle)
            );

            if (self->m_callbacks.onResized) {
                self->m_callbacks.onResized(width, height);
            }
        }
    );

    glfwSetFramebufferSizeCallback(
        m_handle,
        [](GLFWwindow *handle, int width, int height) {
            auto *self = static_cast<Window *>(
                glfwGetWindowUserPointer(handle)
            );

            if (self->m_callbacks.onFramebufferResized) {
                self->m_callbacks.onFramebufferResized(width, height);
            }
        }
    );

    glfwSetCursorPosCallback(
        m_handle,
        [](GLFWwindow *handle, double x, double y) {
            auto *window = static_cast<Window *>(
                glfwGetWindowUserPointer(handle)
            );

            if (window && window->m_callbacks.onCursorMoved) {
                window->m_callbacks.onCursorMoved(x, y);
            }
        }
    );

    glfwSetMouseButtonCallback(
        m_handle,
        [](GLFWwindow *handle,
        int button,
        int action,
        int mods) {

            auto *window = static_cast<Window *>(
                glfwGetWindowUserPointer(handle)
            );

            if (window && window->m_callbacks.onMouseButton) {
                window->m_callbacks.onMouseButton(
                    button, action, mods
                );
            }
        }
    );

    glfwSetScrollCallback(
        m_handle,
        [](GLFWwindow *handle, double x, double y) {
            auto *window = static_cast<Window *>(
                glfwGetWindowUserPointer(handle)
            );

            if (window && window->m_callbacks.onScrolled) {
                window->m_callbacks.onScrolled(x, y);
            }
        }
    );
}
