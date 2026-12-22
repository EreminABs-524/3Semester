#include "Database.h"
#include "Auth.h"
#include "Utils.h"
#include <iostream>
#include <algorithm>
#include <iomanip>
#include <sstream>

static std::string bytesToHexStr(const std::vector<uint8_t>& bytes) {
    std::ostringstream oss;
    oss << std::hex << std::setfill('0');
    for (uint8_t b : bytes) oss << std::setw(2) << static_cast<int>(b);
    return oss.str();
}

static std::vector<uint8_t> hexStrToBytes(const std::string& hex) {
    std::vector<uint8_t> bytes;
    bytes.reserve(hex.size() / 2);
    for (size_t i = 0; i + 1 < hex.size(); i += 2) {
        bytes.push_back(static_cast<uint8_t>(std::stoi(hex.substr(i, 2), nullptr, 16)));
    }
    return bytes;
}

Database::Database(const std::string& connString, const std::string& password)
    : conn(connString), crypto(password) {
    if (!conn.is_open()) {
        throw std::runtime_error("Не удалось подключиться к базе данных");
    }
    audit = new AuditManager("system", &conn);
}
bool Database::exportAuditLog(const std::string& outputFile, int limit) {
    auto entries = getAuditLog(limit);
    if (entries.empty()) {
        statusMessage = "Журнал аудита пуст, экспорт не выполнен";
        return false;
    }

    FILE* f = fopen(outputFile.c_str(), "w");
    if (!f) {
        statusMessage = "Ошибка создания файла: " + outputFile;
        return false;
    }

    fprintf(f, "                          ЖУРНАЛ АУДИТА ОПЕРАЦИЙ\n\n");
    fprintf(f, "Программа: Персональная база данных контактов (contacts_db)\n");
    fprintf(f, "Пользователь: %s\n", currentUser.c_str());
    fprintf(f, "Дата экспорта: %s\n", __DATE__);
    fprintf(f, "Время экспорта: %s\n", __TIME__);
    fprintf(f, "Количество записей: %d\n", (int)entries.size());
    fprintf(f, "================================================================================\n\n");

    fprintf(f, "%-5s | %-20s | %-15s | %-10s | %-12s | %-7s | %s\n",
            "ID", "Дата и время", "Пользователь", "Операция", "Таблица", "ID зап.", "Детали");
    fprintf(f, "------+----------------------+-----------------+------------+--------------+---------+------------------\n");

    for (const auto& e : entries) {
        fprintf(f, "%-5d | %-20s | %-15s | %-10s | %-12s | %-7d | %s\n",
                e.id,
                e.actionTime.c_str(),
                e.username.c_str(),
                e.operation.c_str(),
                e.tableName.c_str(),
                e.recordId,
                e.details.c_str());
    }

    fclose(f);
    statusMessage = "Журнал экспортирован: " + outputFile + " (" + std::to_string(entries.size()) + " записей)";
    return true;
}

bool Database::exportAuditLogCsv(const std::string& outputFile, int limit) {
    auto entries = getAuditLog(limit);
    if (entries.empty()) {
        statusMessage = "Журнал аудита пуст";
        return false;
    }

    FILE* f = fopen(outputFile.c_str(), "w");
    if (!f) {
        statusMessage = "Ошибка создания файла";
        return false;
    }

    fprintf(f, "ID;Дата и время;Пользователь;Операция;Таблица;ID записи;Детали\n");
    for (const auto& e : entries) {
        fprintf(f, "%d;%s;%s;%s;%s;%d;%s\n",
                e.id,
                e.actionTime.c_str(),
                e.username.c_str(),
                e.operation.c_str(),
                e.tableName.c_str(),
                e.recordId,
                e.details.c_str());
    }

    fclose(f);
    statusMessage = "CSV экспортирован: " + outputFile;
    return true;
}

Database::~Database() {
    delete audit;
    if (conn.is_open()) conn.close();
}

void Database::setCurrentUser(const std::string& user) {
    currentUser = user;
    if (audit) audit->setUsername(user);
}

Contact Database::decryptRow(const pqxx::row& row) {
    Contact c;
    c.id = row["id"].as<int>();
    c.isDeleted = row["is_deleted"].as<bool>();
    c.createdBy = row["created_by"].as<std::string>();

    auto readBytes = [](const pqxx::field& f) -> std::vector<uint8_t> {
        std::string hex = f.as<std::string>();
        return hexStrToBytes(hex);
    };

    c.name  = crypto.decrypt(readBytes(row["name_hex"]));
    c.phone = crypto.decrypt(readBytes(row["phone_hex"]));
    c.email = crypto.decrypt(readBytes(row["email_hex"]));
    c.city  = crypto.decrypt(readBytes(row["city_hex"]));
    return c;
}

bool Database::isEmailUnique(pqxx::work& txn, const std::string& email, int excludeId) {
    pqxx::result res = txn.exec(
        "SELECT id, encode(email_enc,'hex') AS email_hex "
        "FROM contacts WHERE is_deleted = FALSE");
    for (const auto& row : res) {
        if (row["id"].as<int>() == excludeId) continue;
        try {
            std::vector<uint8_t> enc = hexStrToBytes(row["email_hex"].as<std::string>());
            if (crypto.decrypt(enc) == email) return false;
        } catch (...) {}
    }
    return true;
}

bool Database::addContact(const std::string& name, const std::string& phone,
                         const std::string& email, const std::string& city) {
    if (currentUser.empty()) {
        statusMessage = "Ошибка: пользователь не авторизован";
        return false;
    }

    std::string cleanName  = sanitizeUtf8(name);
    std::string cleanPhone = sanitizeUtf8(phone);
    std::string cleanEmail = sanitizeUtf8(email);
    std::string cleanCity  = sanitizeUtf8(city);

    std::string error;
    if (!isValidName(cleanName, error))   { statusMessage = "ФИО: " + error; return false; }
    if (!isValidPhone(cleanPhone, error)) { statusMessage = "Телефон: " + error; return false; }
    if (!isValidEmail(cleanEmail, error)) { statusMessage = "Email: " + error; return false; }
    if (!isValidCity(cleanCity, error))   { statusMessage = "Город: " + error; return false; }

    try {
        pqxx::work txn(conn);

        if (!isEmailUnique(txn, cleanEmail)) {
            txn.abort();
            statusMessage = "Ошибка: email уже используется";
            return false;
        }

        std::string nameHex  = bytesToHexStr(crypto.encrypt(cleanName));
        std::string phoneHex = bytesToHexStr(crypto.encrypt(cleanPhone));
        std::string emailHex = bytesToHexStr(crypto.encrypt(cleanEmail));
        std::string cityHex  = bytesToHexStr(crypto.encrypt(cleanCity));

        pqxx::result res = txn.exec_params(
            "INSERT INTO contacts (name_enc, phone_enc, email_enc, city_enc, created_by) "
            "VALUES (decode($1,'hex')::bytea, decode($2,'hex')::bytea, "
            "decode($3,'hex')::bytea, decode($4,'hex')::bytea, $5) RETURNING id",
            nameHex, phoneHex, emailHex, cityHex, currentUser);

        int newId = res[0][0].as<int>();
        txn.commit();

        if (audit) audit->log("INSERT", "contacts", newId, "Добавлен: " + cleanName);
        statusMessage = "Запись добавлена";
        return true;
    } catch (const std::exception& e) {
        statusMessage = std::string("Ошибка БД: ") + e.what();
        return false;
    }
}

bool Database::deleteContact(int id) {
    try {
        pqxx::work txn(conn);
        pqxx::result res = txn.exec_params(
            "UPDATE contacts SET is_deleted = TRUE "
            "WHERE id = $1 AND is_deleted = FALSE RETURNING id", id);
        if (res.empty()) {
            txn.abort();
            statusMessage = "Запись не найдена";
            return false;
        }
        txn.commit();
        if (audit) audit->log("DELETE", "contacts", id, "Логическое удаление");
        statusMessage = "Запись удалена";
        return true;
    } catch (const std::exception& e) {
        statusMessage = std::string("Ошибка: ") + e.what();
        return false;
    }
}

bool Database::modifyContact(int id, const std::string& name, const std::string& phone,
                            const std::string& email, const std::string& city) {
    std::string cleanName  = sanitizeUtf8(name);
    std::string cleanPhone = sanitizeUtf8(phone);
    std::string cleanEmail = sanitizeUtf8(email);
    std::string cleanCity  = sanitizeUtf8(city);

    std::string error;
    if (!cleanName.empty()  && !isValidName(cleanName, error))   { statusMessage = "ФИО: " + error; return false; }
    if (!cleanPhone.empty() && !isValidPhone(cleanPhone, error)) { statusMessage = "Телефон: " + error; return false; }
    if (!cleanEmail.empty() && !isValidEmail(cleanEmail, error)) { statusMessage = "Email: " + error; return false; }
    if (!cleanCity.empty()  && !isValidCity(cleanCity, error))   { statusMessage = "Город: " + error; return false; }

    try {
        pqxx::work txn(conn);
        pqxx::result check = txn.exec_params(
            "SELECT id FROM contacts WHERE id = $1 AND is_deleted = FALSE", id);
        if (check.empty()) {
            txn.abort();
            statusMessage = "Запись не найдена";
            return false;
        }
        if (!cleanEmail.empty() && !isEmailUnique(txn, cleanEmail, id)) {
            txn.abort();
            statusMessage = "Email уже используется";
            return false;
        }

        std::vector<std::string> sets, params;
        int idx = 1;
        if (!cleanName.empty())  { sets.push_back("name_enc  = decode($" + std::to_string(idx) + ",'hex')::bytea"); params.push_back(bytesToHexStr(crypto.encrypt(cleanName)));  idx++; }
        if (!cleanPhone.empty()) { sets.push_back("phone_enc = decode($" + std::to_string(idx) + ",'hex')::bytea"); params.push_back(bytesToHexStr(crypto.encrypt(cleanPhone))); idx++; }
        if (!cleanEmail.empty()) { sets.push_back("email_enc = decode($" + std::to_string(idx) + ",'hex')::bytea"); params.push_back(bytesToHexStr(crypto.encrypt(cleanEmail))); idx++; }
        if (!cleanCity.empty())  { sets.push_back("city_enc  = decode($" + std::to_string(idx) + ",'hex')::bytea"); params.push_back(bytesToHexStr(crypto.encrypt(cleanCity)));  idx++; }

        if (sets.empty()) { txn.abort(); statusMessage = "Нет полей для изменения"; return false; }

        std::string query = "UPDATE contacts SET " + sets[0];
        for (size_t i = 1; i < sets.size(); i++) query += ", " + sets[i];
        query += " WHERE id = $" + std::to_string(idx);

        std::vector<const char*> raw;
        for (const auto& p : params) raw.push_back(p.c_str());
        std::string idStr = std::to_string(id);
        raw.push_back(idStr.c_str());

        txn.exec_params(query.c_str(), raw);
        txn.commit();
        if (audit) audit->log("UPDATE", "contacts", id, "Изменение");
        statusMessage = "Запись изменена";
        return true;
    } catch (const std::exception& e) {
        statusMessage = std::string("Ошибка: ") + e.what();
        return false;
    }
}

std::vector<Contact> Database::getAllContacts() {
    std::vector<Contact> contacts;
    try {
        pqxx::work txn(conn);
        pqxx::result res = txn.exec(
            "SELECT id, "
            "       encode(name_enc,'hex')  AS name_hex, "
            "       encode(phone_enc,'hex') AS phone_hex, "
            "       encode(email_enc,'hex') AS email_hex, "
            "       encode(city_enc,'hex')  AS city_hex, "
            "       is_deleted, created_by "
            "FROM contacts WHERE is_deleted = FALSE ORDER BY id");

        int displayNum = 1;
        for (const auto& row : res) {
            try {
                Contact c = decryptRow(row);
                c.displayNumber = displayNum++;
                contacts.push_back(c);
            } catch (const std::exception& e) {
                std::cerr << "Пропуск записи: " << e.what() << "\n";
            }
        }
    } catch (const std::exception& e) {
        std::cerr << "Ошибка getAllContacts: " << e.what() << "\n";
    }
    return contacts;
}

std::vector<Contact> Database::searchByName(const std::string& name) {
    auto all = getAllContacts();
    std::vector<Contact> result;
    std::string q = sanitizeUtf8(name);
    for (const auto& c : all)
        if (containsIgnoreCase(c.name, q)) result.push_back(c);
    return result;
}

std::vector<Contact> Database::sortByField(int field, bool ascending) {
    auto contacts = getAllContacts();
    std::sort(contacts.begin(), contacts.end(),
        [field, ascending](const Contact& a, const Contact& b) {
            std::string sA, sB;
            switch(field) {
                case 1: sA=a.name;  sB=b.name;  break;
                case 2: sA=a.phone; sB=b.phone; break;
                case 3: sA=a.email; sB=b.email; break;
                case 4: sA=a.city;  sB=b.city;  break;
                default: sA=a.name; sB=b.name;
            }
            return ascending ? (sA < sB) : (sA > sB);
        });
    return contacts;
}

std::vector<Contact> Database::filterByCondition(int field, const std::string& value) {
    auto all = getAllContacts();
    std::vector<Contact> result;
    std::string v = sanitizeUtf8(value);
    for (const auto& c : all) {
        std::string f;
        switch(field) {
            case 1: f=c.name;  break;
            case 2: f=c.phone; break;
            case 3: f=c.email; break;
            case 4: f=c.city;  break;
        }
        if (containsIgnoreCase(f, v)) result.push_back(c);
    }
    return result;
}

void Database::exportToSecondFile(const std::string& city, const std::string& outputFile) {
    auto contacts = getAllContacts();
    std::string c = sanitizeUtf8(city);
    int count = 0;
    FILE* f = fopen(outputFile.c_str(), "wb");
    if (!f) { statusMessage = "Ошибка создания файла"; return; }
    for (const auto& ct : contacts) {
        if (containsIgnoreCase(ct.city, c)) {
            fwrite(&ct.id, sizeof(int), 1, f);
            size_t len;
            len=ct.name.length();  fwrite(&len,sizeof(size_t),1,f); fwrite(ct.name.c_str(),1,len,f);
            len=ct.phone.length(); fwrite(&len,sizeof(size_t),1,f); fwrite(ct.phone.c_str(),1,len,f);
            len=ct.email.length(); fwrite(&len,sizeof(size_t),1,f); fwrite(ct.email.c_str(),1,len,f);
            len=ct.city.length();  fwrite(&len,sizeof(size_t),1,f); fwrite(ct.city.c_str(),1,len,f);
            count++;
        }
    }
    fclose(f);
    statusMessage = "Экспорт завершён. Записей: " + std::to_string(count);
}

bool Database::importFromFile(const std::string& inputFile) {
    FILE* f = fopen(inputFile.c_str(), "rb");
    if (!f) {
        statusMessage = "Ошибка открытия файла";
        return false;
    }

    int imported = 0;
    int skipped = 0;

    while (!feof(f)) {
        int dummyId;
        if (fread(&dummyId, sizeof(int), 1, f) != 1) break;

        auto readString = [&]() -> std::string {
            size_t len = 0;
            if (fread(&len, sizeof(size_t), 1, f) != 1) return "";
            if (len == 0) return "";
            std::string s(len, '\0');
            if (fread(&s[0], 1, len, f) != len) return "";
            return s;
        };

        std::string name  = readString();
        std::string phone = readString();
        std::string email = readString();
        std::string city  = readString();

        if (name.empty() && phone.empty() && email.empty() && city.empty()) break;

        std::string cleanName  = sanitizeUtf8(name);
        std::string cleanPhone = sanitizeUtf8(phone);
        std::string cleanEmail = sanitizeUtf8(email);
        std::string cleanCity  = sanitizeUtf8(city);

        std::string error;
        if (!isValidName(cleanName, error))   { skipped++; continue; }
        if (!isValidPhone(cleanPhone, error)) { skipped++; continue; }
        if (!isValidEmail(cleanEmail, error)) { skipped++; continue; }
        if (!isValidCity(cleanCity, error))   { skipped++; continue; }

        try {
            pqxx::work txn(conn);

            if (!isEmailUnique(txn, cleanEmail)) {
                txn.abort();
                skipped++;
                continue;
            }

            std::string nameHex  = bytesToHexStr(crypto.encrypt(cleanName));
            std::string phoneHex = bytesToHexStr(crypto.encrypt(cleanPhone));
            std::string emailHex = bytesToHexStr(crypto.encrypt(cleanEmail));
            std::string cityHex  = bytesToHexStr(crypto.encrypt(cleanCity));

            pqxx::result res = txn.exec_params(
                "INSERT INTO contacts (name_enc, phone_enc, email_enc, city_enc, created_by) "
                "VALUES (decode($1,'hex')::bytea, decode($2,'hex')::bytea, "
                "decode($3,'hex')::bytea, decode($4,'hex')::bytea, $5) RETURNING id",
                nameHex, phoneHex, emailHex, cityHex, currentUser);

            int newId = res[0][0].as<int>();
            txn.commit();

            if (audit) audit->log("IMPORT", "contacts", newId, "Импорт: " + cleanName);
            imported++;
        } catch (const std::exception&) {
            skipped++;
        }
    }

    fclose(f);
    statusMessage = "Импортировано: " + std::to_string(imported) + ", пропущено: " + std::to_string(skipped);
    return imported > 0;
}

int Database::findRealIdByDisplayNumber(int displayNumber) {
    auto contacts = getAllContacts();
    for (const auto& c : contacts)
        if (c.displayNumber == displayNumber) return c.id;
    return -1;
}

int Database::findRealIdByEmail(const std::string& email) {
    auto contacts = getAllContacts();
    for (const auto& c : contacts)
        if (c.email == email) return c.id;
    return -1;
}

int Database::findRealIdByPhone(const std::string& phone) {
    auto contacts = getAllContacts();
    for (const auto& c : contacts)
        if (c.phone == phone) return c.id;
    return -1;
}

bool Database::registerUser(const std::string& user, const std::string& pass) {
    if (user.empty() || pass.length() < 4) return false;
    std::string hash, salt;
    AuthManager::generatePasswordHash(pass, hash, salt);
    try {
        pqxx::work txn(conn);
        txn.exec_params("INSERT INTO users (username, password_hash, salt) VALUES ($1,$2,$3)",
                        user, hash, salt);
        txn.commit();
        return true;
    } catch (const pqxx::unique_violation&) { return false; }
      catch (const std::exception& e) { std::cerr << e.what() << "\n"; return false; }
}

bool Database::loginUser(const std::string& user, const std::string& pass) {
    try {
        pqxx::work txn(conn);
        pqxx::result res = txn.exec_params(
            "SELECT password_hash, salt FROM users WHERE username = $1", user);
        if (res.empty()) { statusMessage="Пользователь не найден"; return false; }
        std::string h = res[0]["password_hash"].as<std::string>();
        std::string s = res[0]["salt"].as<std::string>();
        if (h.empty()) { statusMessage="Пароль не установлен. Зарегистрируйтесь."; return false; }
        if (AuthManager::verifyPassword(pass, h, s)) {
            setCurrentUser(user);
            txn.commit();
            statusMessage = "Вход выполнен";
            return true;
        }
        statusMessage = "Неверный пароль";
        return false;
    } catch (const std::exception& e) {
        statusMessage = std::string("Ошибка: ") + e.what();
        return false;
    }
}

std::vector<AuditEntry> Database::getAuditLog(int limit) {
    std::vector<AuditEntry> result;
    try {
        pqxx::work txn(conn);
        pqxx::result res = txn.exec_params(
            "SELECT id, to_char(action_time,'YYYY-MM-DD HH24:MI:SS') AS ts, username, "
            "operation, COALESCE(table_name,'') AS tn, COALESCE(record_id,0) AS rid, "
            "COALESCE(details,'') AS det FROM audit_log ORDER BY action_time DESC LIMIT $1", limit);
        for (const auto& row : res) {
            AuditEntry e;
            e.id = row["id"].as<int>();
            e.actionTime = row["ts"].as<std::string>();
            e.username = row["username"].as<std::string>();
            e.operation = row["operation"].as<std::string>();
            e.tableName = row["tn"].as<std::string>();
            e.recordId = row["rid"].as<int>();
            e.details = row["det"].as<std::string>();
            result.push_back(e);
        }
    } catch (const std::exception& e) {
        std::cerr << e.what() << "\n";
    }
    return result;
}