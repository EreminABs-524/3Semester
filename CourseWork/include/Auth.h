#ifndef AUTH_H
#define AUTH_H

#include <string>

// Менеджер аутентификации
class AuthManager {
public:
    // Хеширование пароля с солью (SHA-256)
    static std::string hashPassword(const std::string& password, const std::string& salt);
    
    // Генерация нового хеша и соли для пароля
    static void generatePasswordHash(const std::string& password,
                                     std::string& outHash,
                                     std::string& outSalt);
    
    // Проверка пароля
    static bool verifyPassword(const std::string& password,
                               const std::string& storedHash,
                               const std::string& storedSalt);
};

#endif // AUTH_H