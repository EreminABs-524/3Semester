#ifndef DATABASE_H
#define DATABASE_H

#include <pqxx/pqxx>
#include <string>
#include <vector>
#include <cstdint>
#include "Crypto.h"
#include "Audit.h"

struct Contact {
    int id;
    int displayNumber;
    std::string name, phone, email, city;
    bool isDeleted;
    std::string createdBy;
};

struct AuditEntry {
    int id;
    std::string actionTime, username, operation, tableName, details;
    int recordId;
};

extern std::string statusMessage;

class Database {
private:
    pqxx::connection conn;
    CryptoManager crypto;
    AuditManager* audit;
    std::string currentUser;

    Contact decryptRow(const pqxx::row& row);
    bool isEmailUnique(pqxx::work& txn, const std::string& email, int excludeId = -1);

public:
    Database(const std::string& connString, const std::string& password);
    void setCurrentUser(const std::string& user);
    AuditManager* getAudit() { return audit; }
    std::string getCurrentUser() const { return currentUser; }

    bool addContact(const std::string& name, const std::string& phone,
                   const std::string& email, const std::string& city);
    bool deleteContact(int id);
    bool modifyContact(int id, const std::string& name, const std::string& phone,
                      const std::string& email, const std::string& city);
    std::vector<Contact> getAllContacts();
    std::vector<Contact> searchByName(const std::string& name);
    std::vector<Contact> sortByField(int field, bool ascending);
    std::vector<Contact> filterByCondition(int field, const std::string& value);
    void exportToSecondFile(const std::string& city, const std::string& outputFile);
    bool importFromFile(const std::string& inputFile);
    bool registerUser(const std::string& username, const std::string& password);
    bool loginUser(const std::string& username, const std::string& password);
    std::vector<AuditEntry> getAuditLog(int limit = 50);

    int findRealIdByDisplayNumber(int displayNumber);
    int findRealIdByEmail(const std::string& email);
    int findRealIdByPhone(const std::string& phone);

    bool exportAuditLog(const std::string& outputFile, int limit = 50);
    bool exportAuditLogCsv(const std::string& outputFile, int limit = 50);

    ~Database();
};

#endif