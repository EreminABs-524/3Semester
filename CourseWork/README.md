# Персональная база данных контактов с модулем шифрования

Консольное приложение на C++ для безопасного хранения и обработки персональных данных с использованием PostgreSQL.

## Требования

- Ubuntu 20.04+ / Windows 10+ (с WSL или MinGW)
- PostgreSQL 12+
- CMake 3.10+
- Компилятор C++17 (g++ 9+ или MSVC 2019+)

## Установка зависимостей

### Ubuntu/Debian:
```bash
sudo apt update
sudo apt install postgresql postgresql-contrib libpqxx-dev libssl-dev cmake g++