#ifndef PASSMAN_PASSWORD_RECORD_H
#define PASSMAN_PASSWORD_RECORD_H

#include "CryptoEngine.h"

#include <iosfwd>
#include <memory>
#include <string>
#include <vector>

namespace passman {

class PasswordRecord {
private:
    static int totalCreated;

protected:
    int id;
    std::string name;
    std::string login;
    std::string encryptedPassword;
    std::string category;
    std::vector<std::string> tags;
    CryptoEngine cryptoEngine; // композиция: объект шифрования является частью записи

public:
    PasswordRecord(int id,
                   const std::string& name,
                   const std::string& login,
                   const std::string& plainPassword,
                   const std::string& category,
                   const std::vector<std::string>& tags,
                   const MasterKey& masterKey);

    PasswordRecord(const PasswordRecord& other);
    virtual ~PasswordRecord();

    PasswordRecord& operator=(const PasswordRecord& other);
    bool operator==(const PasswordRecord& other) const;
    PasswordRecord& operator+(const std::string& tag);
    const std::string& operator[](std::size_t index) const;

    int getId() const;
    const std::string& getName() const;
    const std::string& getLogin() const;
    const std::string& getCategory() const;
    const std::string& getEncryptedPassword() const;
    const std::vector<std::string>& getTags() const;
    std::string getPlainPassword(const MasterKey& masterKey) const;

    void setName(const std::string& newName);
    void setLogin(const std::string& newLogin);
    void setPassword(const std::string& plainPassword, const MasterKey& masterKey);
    void setCategory(const std::string& newCategory);
    void setTags(const std::vector<std::string>& newTags);

    static int getTotalCreated();

    virtual std::string getType() const = 0;
    virtual std::unique_ptr<PasswordRecord> clone() const = 0;
    virtual void display() const = 0;
    virtual void display(const MasterKey& masterKey) const = 0;
    virtual std::string serialize() const = 0;
};

std::ostream& operator<<(std::ostream& os, const PasswordRecord& record);

} // namespace passman

#endif
