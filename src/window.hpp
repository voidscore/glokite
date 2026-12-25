#ifndef WINDOW_HPP
#define WINDOW_HPP

#include <GLFW/glfw3.h>

#include "classsemantics.hpp"
#include "windowconfig.hpp"

class Window final {
    friend class WindowFactory;

public:
    NonCopyable(Window)
    NonMovable(Window)
    
    ~Window();

    void setCallbacks(WindowCallbacks callbacks);

    void makeContextCurrent() const noexcept;
    bool shouldClose() const noexcept;
    void swapBuffers() const noexcept;

    void size(int &width, int &height) const noexcept;
    void framebufferSize(int &width, int &height) const noexcept;
    void cursorPosition(double &x, double &y) const noexcept;

    GLFWwindow *handle() const noexcept;

private:
    Window(GLFWwindow *handle);

    void registerCallbacks() noexcept;

private:
    GLFWwindow *m_handle = nullptr;

    WindowCallbacks m_callbacks;
};

#endif // WINDOW_HPP