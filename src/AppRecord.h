#ifndef PASSMAN_APP_RECORD_H
#define PASSMAN_APP_RECORD_H

#include "PasswordRecord.h"

namespace passman {

class AppRecord : public PasswordRecord {
private:
    std::string platform;

public:
    AppRecord(int id,
              const std::string& name,
              const std::string& platform,
              const std::string& login,
              const std::string& plainPassword,
              const std::string& category,
              const std::vector<std::string>& tags,
              const MasterKey& masterKey);

    AppRecord(const AppRecord& other);
    AppRecord& operator=(const AppRecord& other);

    const std::string& getPlatform() const;
    void setPlatform(const std::string& newPlatform);

    std::string getType() const override;
    std::unique_ptr<PasswordRecord> clone() const override;
    void display() const override;
    void display(const MasterKey& masterKey) const override;
    std::string serialize() const override;
};

} // namespace passman

#endif
