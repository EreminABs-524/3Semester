#include "Database.hpp"

#include <iostream>
#include <string>
#include <utility>
#include <vector>

using namespace std;

struct NamedQuery {
    string title;
    string sql;
};

static void interactiveSQL(Database& db) {
    cout << "\n=== Ввод собственных SQL-запросов ===\n";
    cout << "Вводите SQL и нажимайте Enter.\n";
    cout << "Многострочный запрос завершайте символом ';'.\n";
    cout << "Команды: \\q — выход, \\d — список таблиц.\n\n";

    string buffer;
    string line;

    while (true) {
        cout << "sql> ";
        if (!getline(cin, line)) break;

        if (line == "\\q" || line == "exit" || line == "quit") break;

        if (line == "\\d" || line == "\\dt") {
            db.execAny(
                "SELECT table_name FROM information_schema.tables "
                "WHERE table_schema = 'public' ORDER BY table_name;"
            );
            continue;
        }

        if (line.empty() && buffer.empty()) continue;

        if (!buffer.empty()) buffer += "\n";
        buffer += line;

        string trimmed = buffer;
        while (!trimmed.empty() &&
               (trimmed.back() == ' ' || trimmed.back() == '\t' ||
                trimmed.back() == '\r')) {
            trimmed.pop_back();
        }

        if (!trimmed.empty() && trimmed.back() == ';') {
            db.execAny(buffer);
            buffer.clear();
        }
    }
}

int main(int argc, char** argv) {
    string conninfo =
        "host=127.0.0.1 port=5432 dbname=arena_db user=postgres password=postgres";

    string singleSql;
    bool hasSingleSql = false;

    for (int i = 1; i < argc; ++i) {
        string arg = argv[i];

        if (arg == "--sql" && i + 1 < argc) {
            singleSql = argv[++i];
            hasSingleSql = true;
        } else if (arg == "--help" || arg == "-h") {
            cout << "Использование:\n"
                 << "  " << argv[0]
                 << " [conninfo] [--sql \"SELECT ...\"]\n";
            return 0;
        } else if (arg.find('=') != string::npos) {
            conninfo = arg;
        }
    }

    Database db;

    if (!db.connect(conninfo)) {
        return 1;
    }

    if (hasSingleSql) {
        cout << "\n=== Выполнение пользовательского запроса ===\n";
        db.execAny(singleSql);
        return 0;
    }

    vector<NamedQuery> queries = {
        {"1. INNER JOIN: игроки и их команды",
         "SELECT p.nickname, p.role, t.team_name, t.rating "
         "FROM players p INNER JOIN teams t ON p.team_id = t.team_id "
         "ORDER BY t.rating DESC, p.nickname;"},

        {"2. LEFT JOIN: все команды и число матчей",
         "SELECT t.team_name, COUNT(m.match_id) AS total_matches "
         "FROM teams t LEFT JOIN matches m "
         "ON t.team_id = m.team1_id OR t.team_id = m.team2_id "
         "GROUP BY t.team_id, t.team_name "
         "ORDER BY total_matches DESC, t.team_name;"},

        {"3. WHERE: турниры с призовым фондом > 200000",
         "SELECT title, game, start_date, prize_pool "
         "FROM tournaments WHERE prize_pool > 200000 "
         "ORDER BY prize_pool DESC;"},

        {"4. GROUP BY + HAVING: регионы с >1 командой",
         "SELECT region, COUNT(*) AS teams_count, "
         "ROUND(AVG(rating), 1) AS avg_rating, MAX(rating) AS max_rating "
         "FROM teams GROUP BY region HAVING COUNT(*) > 1 "
         "ORDER BY avg_rating DESC;"},

        {"5. Множественный JOIN + WHERE: матчи с победой команды 1",
         "SELECT tr.title AS tournament, t1.team_name AS team1, m.score1, "
         "t2.team_name AS team2, m.score2, m.match_date "
         "FROM matches m "
         "JOIN tournaments tr ON m.tournament_id = tr.tournament_id "
         "JOIN teams t1 ON m.team1_id = t1.team_id "
         "JOIN teams t2 ON m.team2_id = t2.team_id "
         "WHERE m.status = 'Finished' AND m.score1 > m.score2 "
         "ORDER BY m.match_date;"},

        {"6. Агрегатные функции: статистика призовых фондов",
         "SELECT COUNT(*) AS tournaments_count, SUM(prize_pool) AS total_pool, "
         "ROUND(AVG(prize_pool), 2) AS avg_pool, MIN(prize_pool) AS min_pool, "
         "MAX(prize_pool) AS max_pool FROM tournaments;"},

        {"7. Подзапрос IN: команды из турниров с фондом > 200000",
         "SELECT team_name, region, rating FROM teams "
         "WHERE team_id IN ("
         "  SELECT team1_id FROM matches WHERE tournament_id IN "
         "    (SELECT tournament_id FROM tournaments WHERE prize_pool > 200000) "
         "  UNION "
         "  SELECT team2_id FROM matches WHERE tournament_id IN "
         "    (SELECT tournament_id FROM tournaments WHERE prize_pool > 200000)"
         ") ORDER BY rating DESC;"},

        {"8. LEFT JOIN + IS NULL: команды без игроков",
         "SELECT t.team_name, t.region FROM teams t "
         "LEFT JOIN players p ON t.team_id = p.team_id "
         "WHERE p.player_id IS NULL;"},

        {"9. CASE + JOIN: спонсоры по сферам",
         "SELECT s.sphere, COUNT(DISTINCT s.sponsor_id) AS sponsors_cnt, "
         "SUM(s.contract_amount) AS total_contracts, "
         "CASE WHEN SUM(s.contract_amount) >= 150000 "
         "     THEN 'Крупный бюджет' ELSE 'Средний бюджет' END AS budget_level "
         "FROM sponsors s "
         "JOIN tournament_sponsors ts ON ts.sponsor_id = s.sponsor_id "
         "GROUP BY s.sphere HAVING SUM(s.contract_amount) > 0 "
         "ORDER BY total_contracts DESC;"},

        {"10. Сложный запрос: сводка по турнирам и спонсорам",
         "SELECT tr.title, tr.game, tr.prize_pool, "
         "COUNT(DISTINCT m.match_id) AS matches_cnt, "
         "COUNT(DISTINCT ts.sponsor_id) AS sponsors_cnt, "
         "COALESCE(SUM(s.contract_amount), 0) AS sponsor_money, "
         "ROUND(100.0 * COALESCE(SUM(DISTINCT s.contract_amount), 0) "
         "      / tr.prize_pool, 1) AS coverage_pct "
         "FROM tournaments tr "
         "LEFT JOIN matches m ON m.tournament_id = tr.tournament_id "
         "LEFT JOIN tournament_sponsors ts ON ts.tournament_id = tr.tournament_id "
         "LEFT JOIN sponsors s ON s.sponsor_id = ts.sponsor_id "
         "GROUP BY tr.tournament_id, tr.title, tr.game, tr.prize_pool "
         "ORDER BY tr.prize_pool DESC;"}
    };

    for (const auto& q : queries) {
        db.printQuery(q.title, q.sql);
    }

    cout << "\n=== CRUD-операции ===\n";

    int newId = db.addPlayer("TestPro", "Тестов Тест", "Rifler", 20, 1);
    cout << "Добавлен игрок с ID: " << newId << "\n";

    if (db.updateTeamRating(1, 25)) {
        cout << "Рейтинг команды 1 увеличен на 25.\n";
    }

    if (db.deleteCanceledMatches()) {
        cout << "Отменённые матчи удалены.\n";
    }

    db.printQuery(
        "Проверка: игроки команды 1",
        "SELECT nickname, role, age FROM players WHERE team_id = 1;"
    );

    cout << "\n=== SQL-инъекция ===\n";
    db.runVulnerableSearch("' OR '1'='1");

    interactiveSQL(db);

    return 0;
}