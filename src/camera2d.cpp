#include "camera2d.hpp"

#include <glm/gtc/matrix_transform.hpp>

#include <cmath>

void Camera2D::setViewportSize(int width, int height) noexcept
{
    if (m_width == width && m_height == height) {
        return;
    }

    m_width = width;
    m_height = height;

    updateProjection();
}

void Camera2D::setPosition(
    const glm::vec2 &position) noexcept
{
    if (!std::isfinite(position.x) ||
        !std::isfinite(position.y)) {
        return;
    }

    if (m_position == position) {
        return;
    }

    m_position = position;

    updateView();
}

void Camera2D::move(const glm::vec2 &offset) noexcept
{
    setPosition(m_position + offset);
}

void Camera2D::setScale(float scale) noexcept
{
    if (scale <= 0.0f || !std::isfinite(scale)) {
        return;
    }

    if (m_scale == scale) {
        return;
    }

    m_scale = scale;

    updateProjection();
}

void Camera2D::zoom(float factor) noexcept
{
    setScale(m_scale * factor);
}

int Camera2D::viewportWidth() const noexcept
{
    return m_width;
}

int Camera2D::viewportHeight() const noexcept
{
    return m_height;
}

const glm::vec2 &Camera2D::position() const noexcept
{
    return m_position;
}

float Camera2D::scale() const noexcept
{
    return m_scale;
}

const glm::mat4 &Camera2D::projection() const noexcept
{
    return m_projection;
}

const glm::mat4 &Camera2D::view() const noexcept
{
    return m_view;
}

glm::mat4 Camera2D::viewProjection() const noexcept
{
    return m_projection * m_view;
}

glm::vec2 Camera2D::screenToWorld(
    const glm::vec2 &position) const noexcept
{
    const float halfWidth =
        static_cast<float>(m_width) * 0.5f;

    const float halfHeight =
        static_cast<float>(m_height) * 0.5f;

    return m_position + glm::vec2(
        (position.x - halfWidth) / m_scale,
        (halfHeight - position.y) / m_scale
    );
}

glm::vec2 Camera2D::worldToScreen(
    const glm::vec2 &position) const noexcept
{
    const glm::vec2 offset =
        (position - m_position) * m_scale;

    const float halfWidth =
        static_cast<float>(m_width) * 0.5f;

    const float halfHeight =
        static_cast<float>(m_height) * 0.5f;

    return glm::vec2(
        halfWidth + offset.x,
        halfHeight - offset.y
    );
}

bool Camera2D::isValid() const noexcept
{
    return m_width > 0 && m_height > 0;
}

void Camera2D::updateProjection() noexcept
{
    if (!isValid()) {
        return;
    }

    const float halfWidth =
        static_cast<float>(m_width) * 0.5f / m_scale;

    const float halfHeight =
        static_cast<float>(m_height) * 0.5f / m_scale;

    m_projection = glm::ortho(
        -halfWidth,
         halfWidth,
        -halfHeight,
         halfHeight,
        -1.0f,
         1.0f
    );
}

void Camera2D::updateView() noexcept
{
    m_view = glm::translate(
        glm::mat4(1.0f),
        glm::vec3(-m_position, 0.0f)
    );
}