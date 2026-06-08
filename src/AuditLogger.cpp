#include "AuditLogger.h"

#include <ctime>
#include <fstream>

namespace passman {

void AuditLogger::log(const std::string& message) const {
    std::ofstream file("audit.log", std::ios::app);
    if (!file) return;
    std::time_t now = std::time(nullptr);
    file << std::ctime(&now) << " - " << message << '\n';
}

} // namespace passman
