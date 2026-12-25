#ifndef IMAGE_HPP
#define IMAGE_HPP

#include "classsemantics.hpp"

#include <cstddef>
#include <cstdint>

class ImageReader;

class Image final {
public:
    NonCopyable(Image)
    NonMovable(Image)

    Image() = default;
    ~Image();

    void clear() noexcept;

    [[nodiscard]] bool isEmpty() const noexcept;

    [[nodiscard]] int width() const noexcept;
    [[nodiscard]] int height() const noexcept;
    [[nodiscard]] int channels() const noexcept;

    [[nodiscard]] std::size_t size() const noexcept;

    [[nodiscard]] const std::uint8_t *data() const noexcept;
    [[nodiscard]] std::uint8_t *data() noexcept;

private:
    friend class ImageReader;

    int m_width = 0;
    int m_height = 0;
    int m_channels = 0;

    std::uint8_t *m_data = nullptr;
};

#endif // IMAGE_HPP