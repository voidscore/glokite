#ifndef TEXTFILEREADER_HPP
#define TEXTFILEREADER_HPP

#include <string>

class TextFileReader {
public:
    bool read(const std::string &path, std::string &content);

    std::string_view errorString() const noexcept;

private:
    bool fail(const std::string &message);

private:
    std::string m_errorString;
};

#endif // TEXTFILEREADER_HPP