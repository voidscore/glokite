#ifndef CAMERACONTROLLER_HPP
#define CAMERACONTROLLER_HPP

#include "classsemantics.hpp"
#include "camera2d.hpp"

#include <glm/glm.hpp>

class CameraController final {
public:
    NonCopyable(CameraController)
    NonMovable(CameraController)

    explicit CameraController(Camera2D &camera) noexcept;

    void beginDrag(const glm::vec2 &position) noexcept;
    void endDrag() noexcept;

    void drag(const glm::vec2 &position) noexcept;

    void zoom(
        const glm::vec2 &position,
        double offset) noexcept;

    void setScaleLimits(
        float minScale,
        float maxScale) noexcept;

    void setZoomFactor(float factor) noexcept;

    [[nodiscard]] bool isDragging() const noexcept;

private:
    Camera2D &m_camera;

    bool m_dragging = false;

    glm::vec2 m_lastPosition{0.0f};

    float m_minScale = 0.125f;
    float m_maxScale = 32.0f;

    float m_zoomFactor = 1.2f;
};

#endif // CAMERACONTROLLER_HPP