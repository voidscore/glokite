#ifndef TILERENDERER_HPP
#define TILERENDERER_HPP

#include "renderer.hpp"
#include "errorstate.hpp"
#include "graphics/glshaderprogram.hpp"
#include "graphics/gluniforms.hpp"
#include "graphics/glvertexarray.hpp"
#include "graphics/glbuffer.hpp"
#include "graphics/gltexture2d.hpp"

class TileRenderer final : public Renderer {
public:
    TileRenderer() = default;

    [[nodiscard]] bool initialize() override;
    void render(const Camera2D &camera) noexcept override;

    [[nodiscard]] const ErrorState &error() const noexcept;

private:
    bool createProgram();
    bool createTexture();

private:
    ErrorState m_error;

    gl::ShaderProgram m_program;
    gl::Uniforms m_uniforms {m_program};

    gl::VertexArray m_vao;
    gl::VertexBuffer m_vbo;
    gl::IndexBuffer m_ebo;
    gl::Texture2D m_texture;

    GLint m_projectionLocation = -1;
    GLint m_viewLocation = -1;
    GLint m_modelLocation = -1;

    glm::mat4 m_model {1.0f};
};

#endif // TILERENDERER_HPP