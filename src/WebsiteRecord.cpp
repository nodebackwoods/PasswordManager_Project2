#include "WebsiteRecord.h"
#include "Serializer.h"

#include <iostream>

namespace passman {

WebsiteRecord::WebsiteRecord(int id,
                             const std::string& name,
                             const std::string& url,
                             const std::string& login,
                             const std::string& plainPassword,
                             const std::string& category,
                             const std::vector<std::string>& tags,
                             const MasterKey& masterKey)
    : PasswordRecord(id, name, login, plainPassword, category, tags, masterKey), url(url) {}

WebsiteRecord::WebsiteRecord(const WebsiteRecord& other)
    : PasswordRecord(other), url(other.url) {}

WebsiteRecord& WebsiteRecord::operator=(const WebsiteRecord& other) {
    if (this != &other) {
        PasswordRecord::operator=(other);
        this->url = other.url;
    }
    return *this;
}

const std::string& WebsiteRecord::getUrl() const {
    return url;
}

void WebsiteRecord::setUrl(const std::string& newUrl) {
    this->url = newUrl;
}

std::string WebsiteRecord::getType() const {
    return "website";
}

std::unique_ptr<PasswordRecord> WebsiteRecord::clone() const {
    return std::make_unique<WebsiteRecord>(*this);
}

void WebsiteRecord::display() const {
    std::cout << "[Сайт] " << *this << ", URL: " << url
              << ", пароль: ********" << '\n';
}

void WebsiteRecord::display(const MasterKey& masterKey) const {
    std::cout << "[Сайт] " << *this << ", URL: " << url
              << ", пароль: " << getPlainPassword(masterKey) << '\n';
}

std::string WebsiteRecord::serialize() const {
    return joinEscaped({getType(), std::to_string(id), name, url, login,
                        encryptedPassword, category, joinTags(tags)});
}

} // namespace passman
