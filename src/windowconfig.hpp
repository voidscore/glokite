#ifndef WINDOWCONFIG_HPP
#define WINDOWCONFIG_HPP

#include <functional>
#include <string>

struct WindowConfig {
    int width = 1280;
    int height = 720;
    std::string title = "window";

    bool resizable = true;
    bool visible = true;
};

using WindowResizeCallback = std::function<void(int, int)>;
using FramebufferResizeCallback = std::function<void(int, int)>;
using WindowCloseCallback = std::function<void()>;
using WindowFocusCallback = std::function<void(bool)>;
using CursorMovedCallback = std::function<void(double, double)>;
using MouseButtonCallback =std::function<void(int, int, int)>;
using ScrolledCallback =std::function<void(double, double)>;

struct WindowCallbacks {
    WindowResizeCallback onResized;
    FramebufferResizeCallback onFramebufferResized;
    WindowCloseCallback onClosed;
    WindowFocusCallback onFocusChanged;
    CursorMovedCallback onCursorMoved;
    MouseButtonCallback onMouseButton;
    ScrolledCallback onScrolled;
};

#endif // WINDOWCONFIG_HPP