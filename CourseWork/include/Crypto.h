#ifndef CRYPTO_H
#define CRYPTO_H

#include <string>
#include <vector>
#include <cstdint>

// Менеджер шифрования на основе AES-256-GCM
class CryptoManager {
private:
    std::vector<uint8_t> aesKey;  // 256-битный ключ AES

public:
    // Конструктор: деривация ключа из пароля
    explicit CryptoManager(const std::string& password);
    
    // Шифрование строки. Возвращает: IV (12 байт) + Tag (16 байт) + Ciphertext
    std::vector<uint8_t> encrypt(const std::string& plaintext);
    
    // Дешифрование данных. Ожидает формат: IV + Tag + Ciphertext
    std::string decrypt(const std::vector<uint8_t>& data);
    
    // Получение размера ключа
    size_t getKeySize() const { return aesKey.size(); }

private:
    // Деривация ключа из пароля через PBKDF2-SHA256
    void deriveKey(const std::string& password);
};

#endif