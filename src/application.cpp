#include "application.hpp"
#include "graphics/glloader.hpp"
#include "version.hpp"

#include <iostream>

Application::Application(int argc, char **argv)
    : m_cmdLineArgs { argc, argv }
{

}

int Application::exec()
{
    if (!initialize()) {
        return static_cast<int>(StartupResult::Failure);
    }

    m_renderManager.setClearColor(125, 125, 125, 255);
    
    while (!m_mainWindow->shouldClose()) {
        m_glfwRuntime.pollEvents();

        m_renderManager.render();

        m_mainWindow->swapBuffers();
    }

    return static_cast<int>(StartupResult::Success);
}

bool Application::initialize()
{
    if (!m_glfwRuntime.initialize()) {
        std::cerr << m_glfwRuntime.error() << std::endl;
        return false;
    }

    WindowConfig windowConfig;
    windowConfig.title = std::string("glokite ") + version::string;

    m_mainWindow = m_windowFactory.create(windowConfig);

    if (!m_mainWindow) {
        std::cerr << m_windowFactory.error() << std::endl;
        return false;
    }

    WindowCallbacks callbacks;

    callbacks.onResized = [this](int width, int height) {
        onWindowResized(width, height);
    };

    callbacks.onFramebufferResized = [this](int width, int height) {
        onFramebufferResized(width, height);
    };

    callbacks.onCursorMoved =
        [this](double x, double y) {
            m_cameraController.drag(
                toFramebufferPosition(x, y)
            );
        };

    callbacks.onMouseButton =
        [this](int button, int action, int) {
            if (button != GLFW_MOUSE_BUTTON_LEFT) {
                return;
            }

            if (action == GLFW_PRESS) {
                double x = 0.0;
                double y = 0.0;

                m_mainWindow->cursorPosition(x, y);

                m_cameraController.beginDrag(
                    toFramebufferPosition(x, y)
                );
            }
            else if (action == GLFW_RELEASE) {
                m_cameraController.endDrag();
            }
        };

    callbacks.onScrolled =
        [this](double, double offset) {
            double x = 0.0;
            double y = 0.0;

            m_mainWindow->cursorPosition(x, y);

            m_cameraController.zoom(
                toFramebufferPosition(x, y),
                offset
            );
        };

    callbacks.onFocusChanged =
        [this](bool focused) {
            if (!focused) {
                m_cameraController.endDrag();
            }
        };

    m_mainWindow->setCallbacks(std::move(callbacks));

    m_mainWindow->makeContextCurrent();

    if (!gl::loadFunctions()) {
        std::cerr << "Failed to load OpenGL functions" << std::endl;
        return false;
    }

    if (!m_renderManager.initialize()) {
        std::cerr << m_renderManager.error() << std::endl;
        return false;
    }

    int fbWidth = 0;
    int fbHeight = 0;
    m_mainWindow->framebufferSize(fbWidth, fbHeight);

    m_renderManager.setFramebufferSize(fbWidth, fbHeight);

    return true;
}

void Application::onWindowResized(int width, int height)
{
}

void Application::onFramebufferResized(int width, int height)
{
    m_renderManager.setFramebufferSize(width, height);
}

glm::vec2 Application::toFramebufferPosition(double x, double y) const noexcept
{
    int width = 0;
    int height = 0;

    int fbWidth = 0;
    int fbHeight = 0;

    m_mainWindow->size(width, height);

    m_mainWindow->framebufferSize(
        fbWidth, fbHeight
    );

    if (width <= 0 || height <= 0) {
        return glm::vec2(0.0f);
    }

    return glm::vec2(
        static_cast<float>(x * fbWidth / width),
        static_cast<float>(y * fbHeight / height)
    );
}
