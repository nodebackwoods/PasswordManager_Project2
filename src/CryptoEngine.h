#ifndef PASSMAN_CRYPTO_ENGINE_H
#define PASSMAN_CRYPTO_ENGINE_H

#include <string>

namespace passman {

class MasterKey {
private:
    std::string key;

public:
    explicit MasterKey(const std::string& keyValue);
    const std::string& getKey() const;
};

class CryptoEngine {
public:
    std::string encrypt(const std::string& text, const MasterKey& masterKey) const;
    std::string decrypt(const std::string& hexText, const MasterKey& masterKey) const;
};

} // namespace passman

#endif
