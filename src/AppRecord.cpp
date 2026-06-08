#include "AppRecord.h"
#include "Serializer.h"

#include <iostream>

namespace passman {

AppRecord::AppRecord(int id,
                     const std::string& name,
                     const std::string& platform,
                     const std::string& login,
                     const std::string& plainPassword,
                     const std::string& category,
                     const std::vector<std::string>& tags,
                     const MasterKey& masterKey)
    : PasswordRecord(id, name, login, plainPassword, category, tags, masterKey), platform(platform) {}

AppRecord::AppRecord(const AppRecord& other)
    : PasswordRecord(other), platform(other.platform) {}

AppRecord& AppRecord::operator=(const AppRecord& other) {
    if (this != &other) {
        PasswordRecord::operator=(other);
        this->platform = other.platform;
    }
    return *this;
}

const std::string& AppRecord::getPlatform() const {
    return platform;
}

void AppRecord::setPlatform(const std::string& newPlatform) {
    this->platform = newPlatform;
}

std::string AppRecord::getType() const {
    return "application";
}

std::unique_ptr<PasswordRecord> AppRecord::clone() const {
    return std::make_unique<AppRecord>(*this);
}

void AppRecord::display() const {
    std::cout << "[Приложение] " << *this << ", платформа: " << platform
              << ", пароль: ********" << '\n';
}

void AppRecord::display(const MasterKey& masterKey) const {
    std::cout << "[Приложение] " << *this << ", платформа: " << platform
              << ", пароль: " << getPlainPassword(masterKey) << '\n';
}

std::string AppRecord::serialize() const {
    return joinEscaped({getType(), std::to_string(id), name, platform, login,
                        encryptedPassword, category, joinTags(tags)});
}

} // namespace passman
