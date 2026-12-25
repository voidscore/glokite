#include "textfilereader.hpp"

#include <fstream>
#include <filesystem>
#include <limits>
#include <system_error>
#include <utility>
#include <iostream>

bool TextFileReader::read(const std::string &path, std::string &content)
{
    m_errorString.clear();

    std::error_code ec;
    const auto size = std::filesystem::file_size(path, ec);

    if (ec) {
        return fail("Failed to get file size: " + path);
    }

    std::ifstream in(path, std::ios::binary);

    if (!in) {
        return fail("Failed to open file: " + path);
    }

    std::string buffer;

    if (size > buffer.max_size() ||
        size > static_cast<std::uintmax_t>(
            std::numeric_limits<std::streamsize>::max()
        )) {
        return fail("File is too large: " + path);
    }

    buffer.resize(static_cast<std::size_t>(size));

    if (size > 0 &&
        !in.read(buffer.data(), static_cast<std::streamsize>(size))) {
        return fail("Failed to read file: " + path);
    }

    content = std::move(buffer);

    return true;
}

std::string_view TextFileReader::errorString() const noexcept
{
    return m_errorString;
}

bool TextFileReader::fail(const std::string &message)
{
    m_errorString = message;
    return false;
}