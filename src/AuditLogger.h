#ifndef PASSMAN_AUDIT_LOGGER_H
#define PASSMAN_AUDIT_LOGGER_H

#include <string>

namespace passman {

class AuditLogger {
public:
    void log(const std::string& message) const;
};

} // namespace passman

#endif
