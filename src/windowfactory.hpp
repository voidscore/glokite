#ifndef WINDOWFACTORY_HPP
#define WINDOWFACTORY_HPP

#include "classsemantics.hpp"
#include "graphics/glconfig.hpp"
#include "windowconfig.hpp"
#include "window.hpp"
#include "errorstate.hpp"

#include <memory>

class WindowFactory final {
public:
    NonCopyable(WindowFactory)
    NonMovable(WindowFactory)
    
    explicit WindowFactory(const gl::Config &config = {});

    std::unique_ptr<Window> create(
        const WindowConfig &config,
        const Window *shared = nullptr
    );

    const ErrorState &error() const noexcept;

private:
    gl::Config m_glConfig;

    ErrorState m_error {"WindowFactory"};
};

#endif // WINDOWFACTORY_HPP