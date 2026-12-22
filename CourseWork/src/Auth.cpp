#include "Auth.h"
#include "Utils.h"
#include <openssl/sha.h>
#include <sstream>
#include <iomanip>

std::string AuthManager::hashPassword(const std::string& password, const std::string& salt) {
    // Формирование строки: пароль + соль
    std::string salted = password + salt;
    
    // Вычисление SHA-256
    unsigned char hash[SHA256_DIGEST_LENGTH];
    SHA256(reinterpret_cast<const unsigned char*>(salted.c_str()),
           salted.size(), hash);
    
    // Преобразование в hex-строку
    std::stringstream ss;
    ss << std::hex << std::setfill('0');
    for (int i = 0; i < SHA256_DIGEST_LENGTH; i++) {
        ss << std::setw(2) << static_cast<int>(hash[i]);
    }
    
    return ss.str();
}

void AuthManager::generatePasswordHash(const std::string& password,
                                       std::string& outHash,
                                       std::string& outSalt) {
    // Генерация случайной соли
    outSalt = generateSalt(16);
    
    // Вычисление хеша
    outHash = hashPassword(password, outSalt);
}

bool AuthManager::verifyPassword(const std::string& password,
                                 const std::string& storedHash,
                                 const std::string& storedSalt) {
    // Вычисление хеша введённого пароля с той же солью
    std::string computedHash = hashPassword(password, storedSalt);
    
    // Сравнение хешей (постоянное по времени, чтобы избежать timing-атак)
    if (computedHash.length() != storedHash.length()) {
        return false;
    }
    
    volatile unsigned char result = 0;
    for (size_t i = 0; i < computedHash.length(); i++) {
        result |= computedHash[i] ^ storedHash[i];
    }
    
    return result == 0;
}