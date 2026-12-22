#ifndef UTILS_H
#define UTILS_H

#include <string>
#include <vector>
#include <cstdint>

// Поиск подстроки без учёта регистра
bool containsIgnoreCase(const std::string& str, const std::string& substr);

// Копирование строки в массив байт фиксированного размера
void copyToFixedArray(uint8_t* dest, const std::string& src, size_t maxSize);

// Получение строки из массива байт
std::string getFixedArrayString(const uint8_t* src, size_t maxSize);

// Генерация случайной соли
std::string generateSalt(size_t length = 16);

// Преобразование байтов в hex
std::string bytesToHex(const std::vector<uint8_t>& bytes);
std::vector<uint8_t> hexToBytes(const std::string& hex);

// Экранирование для консоли
std::string escapeForConsole(const std::string& str);

// Очистка строки от невалидных UTF-8 байтов
std::string sanitizeUtf8(const std::string& input);

// Валидация ФИО: только буквы, пробелы, дефисы, точки
bool isValidName(const std::string& name, std::string& error);

// Валидация телефона: только цифры и опционально + в начале
bool isValidPhone(const std::string& phone, std::string& error);

// Валидация email: формат user@domain.tld
bool isValidEmail(const std::string& email, std::string& error);

// Валидация города: только буквы, пробелы, дефисы
bool isValidCity(const std::string& city, std::string& error);

#endif // UTILS_H