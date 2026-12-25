#ifndef RENDERMANAGER_HPP
#define RENDERMANAGER_HPP

#include "classsemantics.hpp"
#include "errorstate.hpp"
#include "renderer.hpp"
#include "camera2d.hpp"

#include <glm/glm.hpp>
#include <vector>
#include <memory>

class RenderManager final {
public:
    NonCopyable(RenderManager)
    NonMovable(RenderManager)

    RenderManager() = default;
    ~RenderManager() = default;

    bool initialize();

    void setFramebufferSize(int width, int height);
    void setClearColor(uint8_t r, uint8_t g, uint8_t b, uint8_t a = 255);

    Camera2D &camera() noexcept;
    const Camera2D &camera() const noexcept;

    void render();

    const ErrorState &error() const noexcept;

private:
    void clear() const noexcept;

private:
    int m_fbWidth = 0;
    int m_fbHeight = 0;

    glm::vec4 m_clearColor {0.0f, 0.0f, 0.0f, 1.0f};

    Camera2D m_camera;

    std::vector<std::unique_ptr<Renderer>> m_renderers;

    ErrorState m_error;
};

#endif // RENDERMANAGER_HPP