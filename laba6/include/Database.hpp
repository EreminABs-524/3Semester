#pragma once

#include <libpq-fe.h>
#include <string>
#include <vector>

class Database {
    PGconn* conn_ = nullptr;

public:
    Database() = default;
    ~Database();

    Database(const Database&) = delete;
    Database& operator=(const Database&) = delete;

    bool connect(const std::string& conninfo);
    void disconnect();

    void execSimple(const std::string& sql);
    void printQuery(const std::string& title, const std::string& sql);

    // Новый метод: выполняет любой SQL и печатает результат/статус
    bool execAny(const std::string& sql);

    PGresult* execParams(const std::string& sql,
                         const std::vector<std::string>& params);

    void runVulnerableSearch(const std::string& userInput);

    int addPlayer(const std::string& nickname,
                  const std::string& fullName,
                  const std::string& role,
                  int age,
                  int teamId);
    bool updateTeamRating(int teamId, int delta);
    bool deleteCanceledMatches();
};