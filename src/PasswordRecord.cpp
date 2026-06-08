#include "PasswordRecord.h"
#include "Exception.h"

#include <iostream>

namespace passman {

int PasswordRecord::totalCreated = 0;

PasswordRecord::PasswordRecord(int id,
                               const std::string& name,
                               const std::string& login,
                               const std::string& plainPassword,
                               const std::string& category,
                               const std::vector<std::string>& tags,
                               const MasterKey& masterKey)
    : id(id),
      name(name),
      login(login),
      encryptedPassword(cryptoEngine.encrypt(plainPassword, masterKey)),
      category(category),
      tags(tags),
      cryptoEngine() {
    ++totalCreated;
}

PasswordRecord::PasswordRecord(const PasswordRecord& other)
    : id(other.id),
      name(other.name),
      login(other.login),
      encryptedPassword(other.encryptedPassword),
      category(other.category),
      tags(other.tags),
      cryptoEngine(other.cryptoEngine) {
    ++totalCreated;
}

PasswordRecord::~PasswordRecord() = default;

PasswordRecord& PasswordRecord::operator=(const PasswordRecord& other) {
    if (this != &other) { // явное использование указателя this
        this->id = other.id;
        this->name = other.name;
        this->login = other.login;
        this->encryptedPassword = other.encryptedPassword;
        this->category = other.category;
        this->tags = other.tags;
        this->cryptoEngine = other.cryptoEngine;
    }
    return *this;
}

bool PasswordRecord::operator==(const PasswordRecord& other) const {
    return id == other.id;
}

PasswordRecord& PasswordRecord::operator+(const std::string& tag) {
    this->tags.push_back(tag);
    return *this;
}

const std::string& PasswordRecord::operator[](std::size_t index) const {
    if (index >= tags.size()) {
        throw PasswordManagerException("Индекс тега вне диапазона");
    }
    return tags[index];
}

int PasswordRecord::getId() const {
    return id;
}

const std::string& PasswordRecord::getName() const {
    return name;
}

const std::string& PasswordRecord::getLogin() const {
    return login;
}

const std::string& PasswordRecord::getCategory() const {
    return category;
}

const std::string& PasswordRecord::getEncryptedPassword() const {
    return encryptedPassword;
}

const std::vector<std::string>& PasswordRecord::getTags() const {
    return tags;
}

std::string PasswordRecord::getPlainPassword(const MasterKey& masterKey) const {
    return cryptoEngine.decrypt(encryptedPassword, masterKey);
}

void PasswordRecord::setName(const std::string& newName) {
    this->name = newName;
}

void PasswordRecord::setLogin(const std::string& newLogin) {
    this->login = newLogin;
}

void PasswordRecord::setPassword(const std::string& plainPassword, const MasterKey& masterKey) {
    this->encryptedPassword = cryptoEngine.encrypt(plainPassword, masterKey);
}

void PasswordRecord::setCategory(const std::string& newCategory) {
    this->category = newCategory;
}

void PasswordRecord::setTags(const std::vector<std::string>& newTags) {
    this->tags = newTags;
}

int PasswordRecord::getTotalCreated() {
    return totalCreated;
}

std::ostream& operator<<(std::ostream& os, const PasswordRecord& record) {
    os << "ID: " << record.getId()
       << ", тип: " << record.getType()
       << ", название: " << record.getName()
       << ", логин: " << record.getLogin()
       << ", категория: " << record.getCategory();
    return os;
}

} // namespace passman
