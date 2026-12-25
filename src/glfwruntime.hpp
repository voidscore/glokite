#ifndef GLFWRUNTIME_HPP
#define GLFWRUNTIME_HPP

#include "classsemantics.hpp"
#include "errorstate.hpp"

class GLFWRuntime final {
public:
    GLFWRuntime() = default;
    ~GLFWRuntime();

    NonCopyable(GLFWRuntime)
    NonMovable(GLFWRuntime)

    bool initialize();
    void terminate() noexcept;

    void pollEvents();

    [[nodiscard]] bool isInitialized() const noexcept;

    [[nodiscard]] const ErrorState &error() const noexcept;

private:
    bool m_initialized = false;
    ErrorState m_error {"[GLFWRuntime]"};
};


#endif // GLFWRUNTIME_HPP