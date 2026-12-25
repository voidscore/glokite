#include "imagereader.hpp"

#include <stb_image.h>

bool ImageReader::read(
    const std::string &filename,
    Image &image,
    int desiredChannels)
{
    if (desiredChannels < 0 || desiredChannels > 4) {
        return m_error.fail("Invalid number of channels");
    }

    int width = 0;
    int height = 0;
    int channels = 0;

    auto *data = stbi_load(
        filename.c_str(),
        &width,
        &height,
        &channels,
        desiredChannels
    );

    if (data == nullptr) {
        const char *reason = stbi_failure_reason();

        return m_error.fail(
            "Failed to read image '" + filename + "': " +
            (reason != nullptr ? reason : "Unknown error")
        );
    }

    image.clear();

    image.m_width = width;
    image.m_height = height;

    image.m_channels =
        desiredChannels != 0 ? desiredChannels : channels;

    image.m_data = data;

    return m_error.success();
}

const ErrorState &ImageReader::error() const noexcept
{
    return m_error;
}