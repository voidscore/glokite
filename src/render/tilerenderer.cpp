#include "tilerenderer.hpp"
#include "image.hpp"
#include "imagereader.hpp"
#include "camera2d.hpp"
#include "shaders.hpp"

#include <cstddef>

namespace {

struct Vertex {
    float x;
    float y;
    float u;
    float v;
};

constexpr Vertex vertices[] = {
    // Position      Texture coordinates
    {-0.5f, -0.5f,   0.0f, 1.0f},
    { 0.5f, -0.5f,   1.0f, 1.0f},
    { 0.5f,  0.5f,   1.0f, 0.0f},
    {-0.5f,  0.5f,   0.0f, 0.0f}
};

constexpr GLuint indices[] = {
    0, 1, 2,
    2, 3, 0
};

constexpr GLsizei indexCount =
    sizeof(indices) / sizeof(indices[0]);

} // namespace

bool TileRenderer::initialize()
{
    if (!createProgram()) {
        return false;
    }

    if (!createTexture()) {
        return false;
    }

    m_projectionLocation = m_uniforms.location("u_projection");
    m_viewLocation = m_uniforms.location("u_view");
    m_modelLocation = m_uniforms.location("u_model");

    if (m_projectionLocation == -1 ||
        m_viewLocation == -1 ||
        m_modelLocation == -1) {
        return m_error.fail("Required uniform not found");
    }

    m_model = glm::scale(
        glm::mat4(1.0f),
        glm::vec3(256.0f, 256.0f, 1.0f)
    );

    m_program.bind();

    if (!m_uniforms.set("u_texture", 0)) {
        m_program.unbind();
        return false;
    }

    m_program.unbind();

    if (auto status = m_vao.create(); !status) {
        return m_error.fail(
            "Failed to create VAO",
            status.code()
        );
    }

    if (auto status = m_vbo.create(); !status) {
        return m_error.fail(
            "Failed to create VBO",
            status.code()
        );
    }

    if (auto status = m_ebo.create(); !status) {
        return m_error.fail(
            "Failed to create EBO",
            status.code()
        );
    }

    m_vao.bind();
    m_vbo.bind();

    if (auto status = m_vbo.setData(
            vertices, sizeof(vertices)); !status) {
        return m_error.fail(
            "Failed to upload vertex data",
            status.code()
        );
    }

    m_ebo.bind();

    if (auto status = m_ebo.setData(
            indices, sizeof(indices)); !status) {
        return m_error.fail(
            "Failed to upload index data",
            status.code()
        );
    }

    // Vertex position.

    if (auto status = m_vao.setAttribute(
            0,
            2,
            GL_FLOAT,
            GL_FALSE,
            sizeof(Vertex),
            offsetof(Vertex, x)); !status) {
        return m_error.fail(
            "Failed to configure position attribute",
            status.code()
        );
    }

    m_vao.enableAttribute(0);

    // Texture coordinates.

    if (auto status = m_vao.setAttribute(
            1,
            2,
            GL_FLOAT,
            GL_FALSE,
            sizeof(Vertex),
            offsetof(Vertex, u)); !status) {
        return m_error.fail(
            "Failed to configure texture coordinate attribute",
            status.code()
        );
    }

    m_vao.enableAttribute(1);

    m_vao.unbind();
    m_vbo.unbind();

    return m_error.success();
}

void TileRenderer::render(
    const Camera2D &camera) noexcept
{
    m_program.bind();

    m_uniforms.set(
        m_projectionLocation,
        camera.projection()
    );

    m_uniforms.set(
        m_viewLocation,
        camera.view()
    );

    m_uniforms.set(
        m_modelLocation,
        m_model
    );

    glActiveTexture(GL_TEXTURE0);
    m_texture.bind();

    m_vao.bind();

    glDrawElements(
        GL_TRIANGLES,
        6,
        GL_UNSIGNED_INT,
        nullptr
    );

    m_vao.unbind();
    m_texture.unbind();
    m_program.unbind();
}

const ErrorState &TileRenderer::error() const noexcept
{
    return m_error;
}

bool TileRenderer::createProgram()
{
    gl::Shader vShader;

    if (auto status = vShader.create(GL_VERTEX_SHADER); !status) {
        return m_error.fail(
            "Failed to create vertex shader",
            status.code()
        );
    }

    vShader.setSource(shaders::tile_v);

    if (!vShader.compile()) {
        return m_error.fail(
            "Failed to compile vertex shader: " +
            vShader.infoLog()
        );
    }

    gl::Shader fShader;

    if (auto status = fShader.create(GL_FRAGMENT_SHADER); !status) {
        return m_error.fail(
            "Failed to create fragment shader",
            status.code()
        );
    }

    fShader.setSource(shaders::tile_f);

    if (!fShader.compile()) {
        return m_error.fail(
            "Failed to compile fragment shader: " +
            fShader.infoLog()
        );
    }

    if (auto status = m_program.create(); !status) {
        return m_error.fail(
            "Failed to create shader program",
            status.code()
        );
    }

    m_program.attach(vShader);
    m_program.attach(fShader);

    if (!m_program.link()) {
        m_error.fail(
            "Failed to link shader program: " +
            m_program.infoLog()
        );

        m_program.detach(vShader);
        m_program.detach(fShader);
        m_program.destroy();

        return false;
    }

    m_program.detach(vShader);
    m_program.detach(fShader);

    return m_error.success();
}

bool TileRenderer::createTexture()
{
    Image image;
    ImageReader imageReader;

    if (!imageReader.read("textures/tile.png", image, 4)) {
        return m_error.fail(imageReader.error().str());
    }

    if (auto status = m_texture.create(); !status) {
        return m_error.fail(
            "Failed to create texture",
            status.code()
        );
    }

    glActiveTexture(GL_TEXTURE0);

    m_texture.bind();

    m_texture.setParameter(
        GL_TEXTURE_MIN_FILTER, GL_LINEAR
    );

    m_texture.setParameter(
        GL_TEXTURE_MAG_FILTER, GL_LINEAR
    );

    m_texture.setParameter(
        GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE
    );

    m_texture.setParameter(
        GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE
    );

    if (auto status = m_texture.setData(
            image.width(),
            image.height(),
            GL_RGBA8,
            GL_RGBA,
            GL_UNSIGNED_BYTE,
            image.data()); !status) {

        m_texture.unbind();

        return m_error.fail(
            "Failed to upload texture data",
            status.code()
        );
    }

    m_texture.unbind();

    return m_error.success();
}
