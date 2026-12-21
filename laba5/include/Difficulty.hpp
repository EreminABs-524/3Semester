#pragma once

#include <memory>
#include <string>

struct DifficultyConfig {
    int rows;
    int cols;
    int mines;
    std::string name;
};

class IDifficultyStrategy {
public:
    virtual ~IDifficultyStrategy() = default;
    virtual DifficultyConfig getConfig() const = 0;
};

class EasyStrategy : public IDifficultyStrategy {
public:
    DifficultyConfig getConfig() const override {
        return {9, 9, 10, "Лёгкий (9x9, 10 мин)"};
    }
};

class MediumStrategy : public IDifficultyStrategy {
public:
    DifficultyConfig getConfig() const override {
        return {16, 16, 40, "Средний (16x16, 40 мин)"};
    }
};

class HardStrategy : public IDifficultyStrategy {
public:
    DifficultyConfig getConfig() const override {
        return {16, 30, 99, "Сложный (16x30, 99 мин)"};
    }
};

class CustomStrategy : public IDifficultyStrategy {
    DifficultyConfig cfg_;
public:
    CustomStrategy(int rows, int cols, int mines)
        : cfg_{rows, cols, mines, "Пользовательский"} {}
    DifficultyConfig getConfig() const override { return cfg_; }
};

class DifficultyFactory {
public:
    static std::unique_ptr<IDifficultyStrategy> create(int choice);
    static std::unique_ptr<IDifficultyStrategy> createCustom(int rows, int cols, int mines);
};