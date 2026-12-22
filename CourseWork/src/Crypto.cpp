#include "Crypto.h"
#include "Utils.h"
#include <openssl/evp.h>
#include <openssl/rand.h>
#include <openssl/kdf.h>
#include <stdexcept>
#include <cstring>

CryptoManager::CryptoManager(const std::string& password) {
    deriveKey(password);
}

void CryptoManager::deriveKey(const std::string& password) {
    // Соль для деривации ключа (фиксированная для проекта)
    const char* salt = "contacts_db_salt_2026";
    aesKey.resize(32);
    
    // PBKDF2 с 100000 итерациями
    if (!PKCS5_PBKDF2_HMAC(
            password.c_str(), password.size(),
            reinterpret_cast<const unsigned char*>(salt), strlen(salt),
            100000, EVP_sha256(),
            32, aesKey.data())) {
        throw std::runtime_error("Ошибка деривации ключа (PBKDF2)");
    }
}

std::vector<uint8_t> CryptoManager::encrypt(const std::string& plaintext) {
    // Генерация случайного IV
    unsigned char iv[12];
    if (RAND_bytes(iv, 12) != 1) {
        throw std::runtime_error("Ошибка генерации IV");
    }
    
    EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
    if (!ctx) {
        throw std::runtime_error("Ошибка создания EVP_CIPHER_CTX");
    }
    
    // Инициализация шифрования AES-256-GCM
    if (EVP_EncryptInit_ex(ctx, EVP_aes_256_gcm(), nullptr, nullptr, nullptr) != 1) {
        EVP_CIPHER_CTX_free(ctx);
        throw std::runtime_error("Ошибка инициализации шифрования");
    }
    
    // Установка длины IV
    if (EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_SET_IVLEN, 12, nullptr) != 1) {
        EVP_CIPHER_CTX_free(ctx);
        throw std::runtime_error("Ошибка установки длины IV");
    }
    
    // Установка ключа и IV
    if (EVP_EncryptInit_ex(ctx, nullptr, nullptr, aesKey.data(), iv) != 1) {
        EVP_CIPHER_CTX_free(ctx);
        throw std::runtime_error("Ошибка установки ключа/IV");
    }
    
    // Шифрование данных
    std::vector<uint8_t> ciphertext(plaintext.size() + 16);
    int len = 0;
    if (EVP_EncryptUpdate(ctx, ciphertext.data(), &len,
                          reinterpret_cast<const unsigned char*>(plaintext.c_str()),
                          plaintext.size()) != 1) {
        EVP_CIPHER_CTX_free(ctx);
        throw std::runtime_error("Ошибка шифрования");
    }
    
    int finalLen = 0;
    if (EVP_EncryptFinal_ex(ctx, ciphertext.data() + len, &finalLen) != 1) {
        EVP_CIPHER_CTX_free(ctx);
        throw std::runtime_error("Ошибка завершения шифрования");
    }
    
    // Получение authentication tag
    unsigned char tag[16];
    if (EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_GET_TAG, 16, tag) != 1) {
        EVP_CIPHER_CTX_free(ctx);
        throw std::runtime_error("Ошибка получения тега");
    }
    
    EVP_CIPHER_CTX_free(ctx);
    
    // Формирование результата
    std::vector<uint8_t> result;
    result.reserve(12 + 16 + len + finalLen);
    result.insert(result.end(), iv, iv + 12);
    result.insert(result.end(), tag, tag + 16);
    result.insert(result.end(), ciphertext.begin(), ciphertext.begin() + len + finalLen);
    
    return result;
}

std::string CryptoManager::decrypt(const std::vector<uint8_t>& data) {
    // Проверка минимального размера
    if (data.size() < 28) {
        throw std::runtime_error("Неверный размер зашифрованных данных");
    }
    
    // Извлечение IV и Tag
    unsigned char iv[12], tag[16];
    std::copy(data.begin(), data.begin() + 12, iv);
    std::copy(data.begin() + 12, data.begin() + 28, tag);
    
    EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
    if (!ctx) {
        throw std::runtime_error("Ошибка создания EVP_CIPHER_CTX");
    }
    
    // Инициализация дешифрования
    if (EVP_DecryptInit_ex(ctx, EVP_aes_256_gcm(), nullptr, nullptr, nullptr) != 1) {
        EVP_CIPHER_CTX_free(ctx);
        throw std::runtime_error("Ошибка инициализации дешифрования");
    }
    
    if (EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_SET_IVLEN, 12, nullptr) != 1) {
        EVP_CIPHER_CTX_free(ctx);
        throw std::runtime_error("Ошибка установки длины IV");
    }
    
    if (EVP_DecryptInit_ex(ctx, nullptr, nullptr, aesKey.data(), iv) != 1) {
        EVP_CIPHER_CTX_free(ctx);
        throw std::runtime_error("Ошибка установки ключа/IV");
    }
    
    // Дешифрование данных
    std::vector<uint8_t> plaintext(data.size() - 28);
    int len = 0;
    if (EVP_DecryptUpdate(ctx, plaintext.data(), &len,
                          data.data() + 28, data.size() - 28) != 1) {
        EVP_CIPHER_CTX_free(ctx);
        throw std::runtime_error("Ошибка дешифрования");
    }
    
    if (EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_SET_TAG, 16, tag) != 1) {
        EVP_CIPHER_CTX_free(ctx);
        throw std::runtime_error("Ошибка установки тега");
    }
    
    int finalLen = 0;
    int ret = EVP_DecryptFinal_ex(ctx, plaintext.data() + len, &finalLen);
    EVP_CIPHER_CTX_free(ctx);
    
    if (ret <= 0) {
        throw std::runtime_error("Ошибка проверки тега (неверный ключ или повреждённые данные)");
    }
    return std::string(plaintext.begin(), plaintext.begin() + len + finalLen);
}