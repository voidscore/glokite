#include "cameracontroller.hpp"

#include <algorithm>
#include <cmath>

CameraController::CameraController(
    Camera2D &camera) noexcept
    : m_camera(camera)
{
}

void CameraController::beginDrag(
    const glm::vec2 &position) noexcept
{
    if (!m_camera.isValid()) {
        return;
    }

    m_lastPosition = position;
    m_dragging = true;
}

void CameraController::endDrag() noexcept
{
    m_dragging = false;
}

void CameraController::drag(
    const glm::vec2 &position) noexcept
{
    if (!m_dragging || !m_camera.isValid()) {
        return;
    }

    const glm::vec2 delta =
        position - m_lastPosition;

    m_lastPosition = position;

    const float scale = m_camera.scale();

    m_camera.move(glm::vec2(
        -delta.x / scale,
         delta.y / scale
    ));
}

void CameraController::zoom(
    const glm::vec2 &position,
    double offset) noexcept
{
    if (!m_camera.isValid() ||
        !std::isfinite(offset) ||
        offset == 0.0) {
        return;
    }

    const float oldScale = m_camera.scale();

    const double factor = std::pow(
        static_cast<double>(m_zoomFactor),
        offset
    );

    const float newScale = static_cast<float>(
        std::clamp(
            oldScale * factor,
            static_cast<double>(m_minScale),
            static_cast<double>(m_maxScale)
        )
    );

    if (newScale == oldScale) {
        return;
    }

    const glm::vec2 before =
        m_camera.screenToWorld(position);

    m_camera.setScale(newScale);

    const glm::vec2 after =
        m_camera.screenToWorld(position);

    m_camera.move(before - after);
}

void CameraController::setScaleLimits(
    float minScale,
    float maxScale) noexcept
{
    if (!std::isfinite(minScale) ||
        !std::isfinite(maxScale) ||
        minScale <= 0.0f ||
        maxScale < minScale) {
        return;
    }

    m_minScale = minScale;
    m_maxScale = maxScale;

    m_camera.setScale(std::clamp(
        m_camera.scale(),
        m_minScale,
        m_maxScale
    ));
}

void CameraController::setZoomFactor(
    float factor) noexcept
{
    if (!std::isfinite(factor) || factor <= 1.0f) {
        return;
    }

    m_zoomFactor = factor;
}

bool CameraController::isDragging() const noexcept
{
    return m_dragging;
}