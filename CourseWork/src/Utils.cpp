#include "Utils.h"
#include <algorithm>
#include <cctype>
#include <cstring>
#include <random>
#include <sstream>
#include <iomanip>

bool containsIgnoreCase(const std::string& str, const std::string& substr) {
    if (substr.empty()) return true;
    if (substr.length() > str.length()) return false;
    
    std::string strLower = str;
    std::string subLower = substr;
    
    std::transform(strLower.begin(), strLower.end(), strLower.begin(),
                   [](unsigned char c) { return std::tolower(c); });
    std::transform(subLower.begin(), subLower.end(), subLower.begin(),
                   [](unsigned char c) { return std::tolower(c); });
    
    return strLower.find(subLower) != std::string::npos;
}

void copyToFixedArray(uint8_t* dest, const std::string& src, size_t maxSize) {
    if (!dest || maxSize == 0) return;
    std::fill(dest, dest + maxSize, 0);
    size_t copyLen = std::min(src.length(), maxSize - 1);
    std::copy(src.begin(), src.begin() + copyLen, dest);
}

std::string getFixedArrayString(const uint8_t* src, size_t maxSize) {
    if (!src) return "";
    return std::string(reinterpret_cast<const char*>(src));
}

std::string generateSalt(size_t length) {
    static const char charset[] =
        "abcdefghijklmnopqrstuvwxyz"
        "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
        "0123456789";
    
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, sizeof(charset) - 2);
    
    std::string salt;
    salt.reserve(length);
    for (size_t i = 0; i < length; i++) {
        salt += charset[dis(gen)];
    }
    return salt;
}

std::string bytesToHex(const std::vector<uint8_t>& bytes) {
    std::stringstream ss;
    ss << std::hex << std::setfill('0');
    for (uint8_t b : bytes) {
        ss << std::setw(2) << static_cast<int>(b);
    }
    return ss.str();
}

std::vector<uint8_t> hexToBytes(const std::string& hex) {
    std::vector<uint8_t> bytes;
    bytes.reserve(hex.length() / 2);
    for (size_t i = 0; i < hex.length(); i += 2) {
        uint8_t byte = static_cast<uint8_t>(
            std::stoi(hex.substr(i, 2), nullptr, 16));
        bytes.push_back(byte);
    }
    return bytes;
}

std::string escapeForConsole(const std::string& str) {
    std::string result;
    result.reserve(str.length());
    for (char c : str) {
        if (c == '\n' || c == '\r' || c == '\t') {
            result += ' ';
        } else {
            result += c;
        }
    }
    return result;
}


// ОЧИСТКА ОТ НЕВАЛИДНЫХ UTF-8 БАЙТОВ

std::string sanitizeUtf8(const std::string& input) {
    std::string result;
    result.reserve(input.size());
    
    size_t i = 0;
    while (i < input.size()) {
        unsigned char c = static_cast<unsigned char>(input[i]);
        int expectedLength = 0;
        
        if (c < 0x80) {
            expectedLength = 1;
        } else if ((c & 0xE0) == 0xC0) {
            expectedLength = 2;
        } else if ((c & 0xF0) == 0xE0) {
            expectedLength = 3;
        } else if ((c & 0xF8) == 0xF0) {
            expectedLength = 4;
        } else {
            // Невалидный байт — пропускаем
            i++;
            continue;
        }
        
        if (i + expectedLength > input.size()) {
            break;
        }
        
        bool valid = true;
        for (int j = 1; j < expectedLength; j++) {
            if ((static_cast<unsigned char>(input[i + j]) & 0xC0) != 0x80) {
                valid = false;
                break;
            }
        }
        
        if (valid) {
            result.append(input, i, expectedLength);
        }
        
        i += expectedLength;
    }
    
    return result;
}


// ВАЛИДАЦИЯ ФИО

bool isValidName(const std::string& name, std::string& error) {
    if (name.empty()) {
        error = "не может быть пустым";
        return false;
    }
    if (name.length() > 50) {
        error = "не должно превышать 50 символов";
        return false;
    }
    
    for (size_t i = 0; i < name.length(); i++) {
        unsigned char c = static_cast<unsigned char>(name[i]);
        
        // ASCII буквы
        if (std::isalpha(c)) continue;
        
        // Пробел, дефис, точка, апостроф
        if (c == ' ' || c == '-' || c == '.' || c == '\'') continue;
        
        // Кириллица (UTF-8): 2 байта, начинаются с 0xD0 или 0xD1
        if ((c == 0xD0 || c == 0xD1) && i + 1 < name.length()) {
            unsigned char next = static_cast<unsigned char>(name[i + 1]);
            if (next >= 0x80 && next <= 0xBF) {
                i++;
                continue;
            }
        }
        
        error = "содержит недопустимые символы (только буквы, пробелы, дефисы, точки)";
        return false;
    }
    
    return true;
}


// ВАЛИДАЦИЯ ТЕЛЕФОНА

bool isValidPhone(const std::string& phone, std::string& error) {
    if (phone.empty()) {
        error = "не может быть пустым";
        return false;
    }
    if (phone.length() > 20) {
        error = "не должен превышать 20 символов";
        return false;
    }
    
    size_t start = 0;
    if (phone[0] == '+') {
        start = 1;
    }
    
    for (size_t i = start; i < phone.length(); i++) {
        if (!std::isdigit(static_cast<unsigned char>(phone[i]))) {
            error = "должен содержать только цифры (и опционально + в начале)";
            return false;
        }
    }
    
    if (phone.length() - start < 7) {
        error = "должен содержать минимум 7 цифр";
        return false;
    }
    
    return true;
}


// ВАЛИДАЦИЯ EMAIL

bool isValidEmail(const std::string& email, std::string& error) {
    if (email.empty()) {
        error = "не может быть пустым";
        return false;
    }
    if (email.length() > 50) {
        error = "не должен превышать 50 символов";
        return false;
    }
    
    auto atPos = email.find('@');
    if (atPos == std::string::npos || atPos == 0 || atPos == email.length() - 1) {
        error = "неверный формат (должен содержать @)";
        return false;
    }
    
    auto dotPos = email.find('.', atPos + 1);
    if (dotPos == std::string::npos || dotPos == email.length() - 1) {
        error = "неверный формат (должен содержать точку после @)";
        return false;
    }
    
    for (char c : email) {
        if (!std::isalnum(static_cast<unsigned char>(c)) && 
            c != '@' && c != '.' && c != '-' && c != '_' && c != '+') {
            error = "содержит недопустимые символы";
            return false;
        }
    }
    
    return true;
}


// ВАЛИДАЦИЯ ГОРОДА

bool isValidCity(const std::string& city, std::string& error) {
    if (city.empty()) {
        error = "не может быть пустым";
        return false;
    }
    if (city.length() > 30) {
        error = "не должно превышать 30 символов";
        return false;
    }
    
    for (size_t i = 0; i < city.length(); i++) {
        unsigned char c = static_cast<unsigned char>(city[i]);
        
        if (std::isalpha(c)) continue;
        if (c == ' ' || c == '-') continue;
        
        // Кириллица
        if ((c == 0xD0 || c == 0xD1) && i + 1 < city.length()) {
            unsigned char next = static_cast<unsigned char>(city[i + 1]);
            if (next >= 0x80 && next <= 0xBF) {
                i++;
                continue;
            }
        }
        
        error = "содержит недопустимые символы (только буквы, пробелы, дефисы)";
        return false;
    }
    
    return true;
}