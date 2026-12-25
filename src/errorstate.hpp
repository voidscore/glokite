#ifndef ERRORSTATE_HPP
#define ERRORSTATE_HPP

#include "classsemantics.hpp"

#include <string>
#include <ostream>
#include <utility>

class ErrorState final {
public:
    NonCopyable(ErrorState)
    NonMovable(ErrorState)
    
    ErrorState() = default;

    explicit ErrorState(std::string prefix)
        : m_prefix(std::move(prefix))
    {
    }

    bool fail(std::string message, int code = -1)
    {
        m_message = std::move(message);
        m_code = code != 0 ? code : -1;

        return false;
    }

    bool success() noexcept
    {
        clear();
        return true;
    }

    void clear() noexcept
    {
        m_code = 0;
        m_message.clear();
    }

    [[nodiscard]] bool hasError() const noexcept
    {
        return m_code != 0;
    }

    [[nodiscard]] int code() const noexcept
    {
        return m_code;
    }

    [[nodiscard]] const std::string &message() const noexcept
    {
        return m_message;
    }

    void setPrefix(std::string prefix)
    {
        m_prefix = std::move(prefix);
    }

    [[nodiscard]] const std::string &prefix() const noexcept
    {
        return m_prefix;
    }

    [[nodiscard]] std::string str() const
    {
        if (!hasError()) {
            return {};
        }

        std::string result;

        if (!m_prefix.empty()) {
            result = m_prefix + ": ";
        }

        result += "<";
        result += std::to_string(m_code);
        result += "> ";
        result += m_message;

        return result;
    }

private:
    int m_code = 0;

    std::string m_prefix;
    std::string m_message;
};

inline std::ostream &operator<<(std::ostream &os, const ErrorState &error)
{
    return os << error.str();
}

#endif // ERRORSTATE_HPP