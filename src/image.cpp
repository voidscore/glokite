#include "image.hpp"

#include <stb_image.h>

Image::~Image()
{
    clear();
}

void Image::clear() noexcept
{
    if (m_data != nullptr) {
        stbi_image_free(m_data);
        m_data = nullptr;
    }

    m_width = 0;
    m_height = 0;
    m_channels = 0;
}

bool Image::isEmpty() const noexcept
{
    return m_data == nullptr;
}

int Image::width() const noexcept
{
    return m_width;
}

int Image::height() const noexcept
{
    return m_height;
}

int Image::channels() const noexcept
{
    return m_channels;
}

std::size_t Image::size() const noexcept
{
    return static_cast<std::size_t>(m_width) *
           static_cast<std::size_t>(m_height) *
           static_cast<std::size_t>(m_channels);
}

const std::uint8_t *Image::data() const noexcept
{
    return m_data;
}

std::uint8_t *Image::data() noexcept
{
    return m_data;
}