#ifndef IMAGEREADER_HPP
#define IMAGEREADER_HPP

#include "classsemantics.hpp"
#include "errorstate.hpp"
#include "image.hpp"

#include <string>

class ImageReader final {
public:
    NonCopyable(ImageReader)
    NonMovable(ImageReader)

    ImageReader() = default;

    [[nodiscard]] bool read(
        const std::string &filename,
        Image &image,
        int desiredChannels = 0);

    [[nodiscard]] const ErrorState &error() const noexcept;

private:
    ErrorState m_error;
};

#endif // IMAGEREADER_HPP