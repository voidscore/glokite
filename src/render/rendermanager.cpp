#include "rendermanager.hpp"
#include "tilerenderer.hpp"

#include <glad/gl.h>

bool RenderManager::initialize()
{
    m_renderers.emplace_back(std::make_unique<TileRenderer>());
    
    for (auto &renderer : m_renderers) {
        if (!renderer->initialize()) {
            return m_error.fail("Failed to initialize renderer");
        }
    }

    return true;
}

void RenderManager::setFramebufferSize(int width, int height)
{
    m_fbWidth = width;
    m_fbHeight = height;

    glViewport(0, 0, m_fbWidth, m_fbHeight);

    m_camera.setViewportSize(width, height);
}

void RenderManager::setClearColor(uint8_t r, uint8_t g, uint8_t b, uint8_t a)
{
    m_clearColor = glm::vec4(r, g, b, a) / 255.0f;
}

Camera2D &RenderManager::camera() noexcept
{
    return m_camera;
}

const Camera2D &RenderManager::camera() const noexcept
{
    return m_camera;
}

void RenderManager::render()
{
    if (m_fbWidth <= 0 || m_fbHeight <= 0) {
        return;
    }

    if (!m_camera.isValid()) {
        return;
    }

    clear();

    for (auto &renderer : m_renderers) {
        renderer->render(m_camera);
    }
}

const ErrorState &RenderManager::error() const noexcept
{
    return m_error;
}

void RenderManager::clear() const noexcept
{
    glClearColor(
        m_clearColor.r,
        m_clearColor.g,
        m_clearColor.b,
        m_clearColor.a
    );

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}
