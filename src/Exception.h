#ifndef PASSMAN_EXCEPTION_H
#define PASSMAN_EXCEPTION_H

#include <stdexcept>
#include <string>

namespace passman {

class PasswordManagerException : public std::runtime_error {
public:
    explicit PasswordManagerException(const std::string& message)
        : std::runtime_error(message) {}
};

} // namespace passman

#endif
