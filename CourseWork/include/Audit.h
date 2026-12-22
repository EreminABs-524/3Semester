#ifndef AUDIT_H
#define AUDIT_H

#include <string>

// Менеджер аудита (запись операций в журнал)
class AuditManager {
private:
    std::string username;
    void* dbConnection;

public:
    AuditManager(const std::string& user, void* connection);
    
    // Запись операции в журнал
    void log(const std::string& operation,
             const std::string& tableName = "",
             int recordId = -1,
             const std::string& details = "");
    
    // Установка имени пользователя
    void setUsername(const std::string& user);
};

#endif // AUDIT_H