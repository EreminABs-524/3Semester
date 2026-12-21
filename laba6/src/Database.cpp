#include "Database.hpp"

#include <algorithm>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

Database::~Database() {
    disconnect();
}

bool Database::connect(const string& conninfo) {
    disconnect();

    conn_ = PQconnectdb(conninfo.c_str());

    if (!conn_ || PQstatus(conn_) != CONNECTION_OK) {
        cerr << "Ошибка подключения: "
             << (conn_ ? PQerrorMessage(conn_) : "не удалось создать соединение")
             << "\n";
        disconnect();
        return false;
    }

    cout << "Подключение к PostgreSQL успешно.\n";
    return true;
}

void Database::disconnect() {
    if (conn_) {
        PQfinish(conn_);
        conn_ = nullptr;
    }
}

void Database::execSimple(const string& sql) {
    if (!conn_) return;

    PGresult* res = PQexec(conn_, sql.c_str());
    if (!res) {
        cerr << "Ошибка выполнения SQL: " << PQerrorMessage(conn_) << "\n";
        return;
    }

    ExecStatusType st = PQresultStatus(res);
    if (st != PGRES_COMMAND_OK && st != PGRES_TUPLES_OK) {
        cerr << "SQL error: " << PQerrorMessage(conn_) << "\n";
    }

    PQclear(res);
}

void Database::printQuery(const string& title, const string& sql) {
    cout << "\n============================================================\n";
    cout << title << "\n";
    cout << "------------------------------------------------------------\n";

    if (!conn_) {
        cerr << "Нет подключения к БД.\n";
        return;
    }

    PGresult* res = PQexec(conn_, sql.c_str());
    if (!res) {
        cerr << "Ошибка выполнения запроса: " << PQerrorMessage(conn_) << "\n";
        return;
    }

    ExecStatusType st = PQresultStatus(res);
    if (st != PGRES_TUPLES_OK) {
        cerr << "Ошибка запроса: " << PQerrorMessage(conn_) << "\n";
        PQclear(res);
        return;
    }

    int rows = PQntuples(res);
    int cols = PQnfields(res);

    vector<int> widths(cols, 0);
    vector<vector<string>> data(rows, vector<string>(cols));

    for (int c = 0; c < cols; ++c) {
        widths[c] = static_cast<int>(string(PQfname(res, c)).size());
    }

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            data[r][c] = PQgetisnull(res, r, c)
                             ? "NULL"
                             : string(PQgetvalue(res, r, c));
            widths[c] = max(widths[c], static_cast<int>(data[r][c].size()));
        }
    }

    for (int c = 0; c < cols; ++c) {
        cout << left << setw(widths[c] + 2) << PQfname(res, c);
    }
    cout << "\n";

    for (int c = 0; c < cols; ++c) {
        cout << string(widths[c] + 2, '-');
    }
    cout << "\n";

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            cout << left << setw(widths[c] + 2) << data[r][c];
        }
        cout << "\n";
    }

    cout << "Строк: " << rows << "\n";

    PQclear(res);
}

bool Database::execAny(const string& sql) {
    if (!conn_) {
        cerr << "Нет подключения к БД.\n";
        return false;
    }

    PGresult* res = PQexec(conn_, sql.c_str());
    if (!res) {
        cerr << "Ошибка выполнения SQL: " << PQerrorMessage(conn_) << "\n";
        return false;
    }

    ExecStatusType st = PQresultStatus(res);

    // SELECT / RETURNING / SHOW / VALUES и любые запросы с выборкой
    if (st == PGRES_TUPLES_OK) {
        int rows = PQntuples(res);
        int cols = PQnfields(res);

        vector<int> widths(cols, 0);
        vector<vector<string>> data(rows, vector<string>(cols));

        for (int c = 0; c < cols; ++c) {
            widths[c] = static_cast<int>(string(PQfname(res, c)).size());
        }

        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < cols; ++c) {
                data[r][c] = PQgetisnull(res, r, c)
                                 ? "NULL"
                                 : string(PQgetvalue(res, r, c));
                widths[c] = max(widths[c], static_cast<int>(data[r][c].size()));
            }
        }

        for (int c = 0; c < cols; ++c) {
            cout << left << setw(widths[c] + 2) << PQfname(res, c);
        }
        cout << "\n";

        for (int c = 0; c < cols; ++c) {
            cout << string(widths[c] + 2, '-');
        }
        cout << "\n";

        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < cols; ++c) {
                cout << left << setw(widths[c] + 2) << data[r][c];
            }
            cout << "\n";
        }

        cout << "Строк: " << rows << "\n";
        PQclear(res);
        return true;
    }

    // INSERT / UPDATE / DELETE / CREATE / DROP и другие команды
    if (st == PGRES_COMMAND_OK) {
        cout << "Команда выполнена успешно.";

        const char* affected = PQcmdTuples(res);
        if (affected && string(affected).size() > 0) {
            cout << " Затронуто строк: " << affected;
        }

        cout << "\n";
        PQclear(res);
        return true;
    }

    // Ошибка выполнения
    cerr << "SQL error: " << PQerrorMessage(conn_) << "\n";
    PQclear(res);
    return false;
}

PGresult* Database::execParams(const string& sql,
                               const vector<string>& params) {
    if (!conn_) return nullptr;

    vector<const char*> values;
    values.reserve(params.size());

    for (const auto& p : params) {
        values.push_back(p.c_str());
    }

    return PQexecParams(
        conn_,
        sql.c_str(),
        static_cast<int>(params.size()),
        nullptr,
        values.empty() ? nullptr : values.data(),
        nullptr,
        nullptr,
        0
    );
}

void Database::runVulnerableSearch(const string& userInput) {
    cout << "\n=== Демонстрация SQL-инъекции (уязвимый вариант) ===\n";

    if (!conn_) return;

    string unsafeSql =
        "SELECT nickname, role FROM players WHERE nickname = '" + userInput + "';";

    cout << "Сформированный SQL:\n" << unsafeSql << "\n\n";

    PGresult* res = PQexec(conn_, unsafeSql.c_str());
    if (!res) {
        cerr << "Ошибка выполнения: " << PQerrorMessage(conn_) << "\n";
        return;
    }

    if (PQresultStatus(res) == PGRES_TUPLES_OK) {
        int rows = PQntuples(res);
        cout << "Получено строк: " << rows << "\n";

        for (int r = 0; r < rows; ++r) {
            cout << "  " << PQgetvalue(res, r, 0)
                 << " — " << PQgetvalue(res, r, 1) << "\n";
        }
    } else {
        cout << "Ошибка: " << PQerrorMessage(conn_) << "\n";
    }

    PQclear(res);
}

int Database::addPlayer(const string& nickname,
                        const string& fullName,
                        const string& role,
                        int age,
                        int teamId) {
    const string sql =
        "INSERT INTO players (nickname, full_name, role, age, team_id) "
        "VALUES ($1, $2, $3, $4, $5) RETURNING player_id;";

    vector<string> params = {
        nickname,
        fullName,
        role,
        to_string(age),
        to_string(teamId)
    };

    PGresult* res = execParams(sql, params);
    if (!res) {
        cerr << "Ошибка добавления игрока.\n";
        return -1;
    }

    if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        cerr << "Ошибка добавления игрока: " << PQerrorMessage(conn_) << "\n";
        PQclear(res);
        return -1;
    }

    int id = stoi(PQgetvalue(res, 0, 0));
    PQclear(res);
    return id;
}

bool Database::updateTeamRating(int teamId, int delta) {
    const string sql =
        "UPDATE teams SET rating = rating + $1 WHERE team_id = $2;";

    vector<string> params = {to_string(delta), to_string(teamId)};

    PGresult* res = execParams(sql, params);
    if (!res) return false;

    bool ok = (PQresultStatus(res) == PGRES_COMMAND_OK);
    if (!ok) {
        cerr << "Ошибка обновления рейтинга: " << PQerrorMessage(conn_) << "\n";
    }

    PQclear(res);
    return ok;
}

bool Database::deleteCanceledMatches() {
    if (!conn_) return false;

    const string sql = "DELETE FROM matches WHERE status = 'Canceled';";

    PGresult* res = PQexec(conn_, sql.c_str());
    if (!res) return false;

    bool ok = (PQresultStatus(res) == PGRES_COMMAND_OK);
    if (!ok) {
        cerr << "Ошибка удаления матчей: " << PQerrorMessage(conn_) << "\n";
    }

    PQclear(res);
    return ok;
}