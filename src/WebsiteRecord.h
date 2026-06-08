#ifndef PASSMAN_WEBSITE_RECORD_H
#define PASSMAN_WEBSITE_RECORD_H

#include "PasswordRecord.h"

namespace passman {

class WebsiteRecord : public PasswordRecord {
private:
    std::string url;

public:
    WebsiteRecord(int id,
                  const std::string& name,
                  const std::string& url,
                  const std::string& login,
                  const std::string& plainPassword,
                  const std::string& category,
                  const std::vector<std::string>& tags,
                  const MasterKey& masterKey);

    WebsiteRecord(const WebsiteRecord& other);
    WebsiteRecord& operator=(const WebsiteRecord& other);

    const std::string& getUrl() const;
    void setUrl(const std::string& newUrl);

    std::string getType() const override;
    std::unique_ptr<PasswordRecord> clone() const override;
    void display() const override;
    void display(const MasterKey& masterKey) const override;
    std::string serialize() const override;
};

} // namespace passman

#endif
