#ifndef RENDERER_HPP
#define RENDERER_HPP

#include "classsemantics.hpp"

class Camera2D;

class Renderer {
public:
    NonCopyable(Renderer)
    NonMovable(Renderer)

    virtual ~Renderer() = default;

    [[nodiscard]] virtual bool initialize() = 0;

    virtual void render(
        const Camera2D &camera) noexcept = 0;

protected:
    Renderer() = default;
};

#endif // RENDERER_HPP