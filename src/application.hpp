#ifndef APPLICATION_HPP
#define APPLICATION_HPP

#include "classsemantics.hpp"
#include "glfwruntime.hpp"
#include "windowfactory.hpp"
#include "render/rendermanager.hpp"
#include "cameracontroller.hpp"

#include <memory>

class Application final {
public:
    struct CommandLineArgs {
        int argc = 0;
        char **argv = nullptr;
    };

    enum class StartupResult {
        Success,
        Failure
    };

public:
    NonCopyable(Application)
    NonMovable(Application)

    Application(int argc, char **argv);
    ~Application() = default;

    int exec();

private:
    bool initialize();

    void onWindowResized(int width, int height);
    void onFramebufferResized(int width, int height);

    glm::vec2 toFramebufferPosition(
        double x,
        double y) const noexcept;

private:
    CommandLineArgs m_cmdLineArgs;

    GLFWRuntime m_glfwRuntime;

    WindowFactory m_windowFactory;
    std::unique_ptr<Window> m_mainWindow;

    RenderManager m_renderManager;

    CameraController m_cameraController {
        m_renderManager.camera()
    };
};

#endif // APPLICATION_HPP