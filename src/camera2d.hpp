#ifndef CAMERA2D_HPP
#define CAMERA2D_HPP

#include "classsemantics.hpp"

#include <glm/glm.hpp>

class Camera2D final {
public:
    NonCopyable(Camera2D)
    NonMovable(Camera2D)

    Camera2D() = default;

    void setViewportSize(int width, int height) noexcept;

    void setPosition(const glm::vec2 &position) noexcept;
    void move(const glm::vec2 &offset) noexcept;

    void setScale(float scale) noexcept;
    void zoom(float factor) noexcept;

    [[nodiscard]] int viewportWidth() const noexcept;
    [[nodiscard]] int viewportHeight() const noexcept;

    [[nodiscard]] const glm::vec2 &position() const noexcept;
    [[nodiscard]] float scale() const noexcept;

    [[nodiscard]] const glm::mat4 &projection() const noexcept;
    [[nodiscard]] const glm::mat4 &view() const noexcept;

    [[nodiscard]] glm::mat4 viewProjection() const noexcept;

    [[nodiscard]] glm::vec2 screenToWorld(
        const glm::vec2 &position) const noexcept;

    [[nodiscard]] glm::vec2 worldToScreen(
        const glm::vec2 &position) const noexcept;

    [[nodiscard]] bool isValid() const noexcept;

private:
    void updateProjection() noexcept;
    void updateView() noexcept;

private:
    int m_width = 0;
    int m_height = 0;

    float m_scale = 1.0f;

    glm::vec2 m_position{0.0f};

    glm::mat4 m_projection{1.0f};
    glm::mat4 m_view{1.0f};
};

#endif // CAMERA2D_HPP