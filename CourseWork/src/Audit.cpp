#include "Audit.h"
#include <pqxx/pqxx>
#include <iostream>

AuditManager::AuditManager(const std::string& user, void* connection)
    : username(user), dbConnection(connection) {}

void AuditManager::setUsername(const std::string& user) {
    username = user;
}

void AuditManager::log(const std::string& operation,
                       const std::string& tableName,
                       int recordId,
                       const std::string& details) {
    try {
        pqxx::connection* conn = static_cast<pqxx::connection*>(dbConnection);
        pqxx::work txn(*conn);

        if (recordId >= 0) {
            txn.exec_params(
                "INSERT INTO audit_log (username, operation, table_name, record_id, details) "
                "VALUES ($1, $2, $3, $4, $5)",
                username, operation, tableName, recordId, details
            );
        } else {
            txn.exec_params(
                "INSERT INTO audit_log (username, operation, table_name, record_id, details) "
                "VALUES ($1, $2, $3, NULL, $4)",
                username, operation, tableName, details
            );
        }
        
        txn.commit();
    } catch (const std::exception& e) {
        std::cerr << "Ошибка записи в журнал аудита: " << e.what() << "\n";
    }
}