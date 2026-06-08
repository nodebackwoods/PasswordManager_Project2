#include "CryptoEngine.h"
#include "Exception.h"

#include <iomanip>
#include <sstream>

namespace passman {

MasterKey::MasterKey(const std::string& keyValue) : key(keyValue) {
    if (key.empty()) {
        throw PasswordManagerException("Мастер-ключ не может быть пустым");
    }
}

const std::string& MasterKey::getKey() const {
    return key;
}

std::string CryptoEngine::encrypt(const std::string& text, const MasterKey& masterKey) const {
    const std::string& key = masterKey.getKey();
    std::ostringstream out;
    for (std::size_t i = 0; i < text.size(); ++i) {
        unsigned char value = static_cast<unsigned char>(text[i] ^ key[i % key.size()]);
        out << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(value);
    }
    return out.str();
}

std::string CryptoEngine::decrypt(const std::string& hexText, const MasterKey& masterKey) const {
    if (hexText.size() % 2 != 0) {
        throw PasswordManagerException("Повреждённые зашифрованные данные");
    }

    const std::string& key = masterKey.getKey();
    std::string result;
    result.reserve(hexText.size() / 2);

    for (std::size_t i = 0; i < hexText.size(); i += 2) {
        std::string byteString = hexText.substr(i, 2);
        char* end = nullptr;
        long parsed = std::strtol(byteString.c_str(), &end, 16);
        if (end == byteString.c_str() || *end != '\0') {
            throw PasswordManagerException("Ошибка расшифровки: неверный HEX-формат");
        }
        unsigned char encryptedByte = static_cast<unsigned char>(parsed);
        char original = static_cast<char>(encryptedByte ^ key[(i / 2) % key.size()]);
        result.push_back(original);
    }
    return result;
}

} // namespace passman
