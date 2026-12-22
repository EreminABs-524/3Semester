#include "Database.h"
#include "Auth.h"
#include "Utils.h"
#include <ftxui/component/component.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>
#include <ftxui/dom/table.hpp>
#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <clocale>

using namespace ftxui;

#ifdef _WIN32
#include <windows.h>
#endif

#define DEFAULT_CONN_STRING "dbname=contacts_db user=admin password=admin_secure_password_2026 host=localhost client_encoding=UTF8"

std::string username, password;
bool showPassword = false;
std::string statusMessage = "Ожидание авторизации...";
std::unique_ptr<Database> db;

enum Tab { TAB_AUTH=0, TAB_MENU, TAB_LIST, TAB_ADD, TAB_SEARCH,
           TAB_SORT, TAB_FILTER, TAB_EXPORT, TAB_IMPORT, TAB_AUDIT,
           TAB_EXPORT_AUDIT, TAB_MODIFY, TAB_DELETE, TAB_COUNT };
int currentTab = TAB_AUTH;

std::vector<Contact> lastResults;
std::vector<AuditEntry> lastAudit;
std::string searchQuery, filterValue, exportCity, importFile;
std::string addName, addPhone, addEmail, addCity;
std::string modIdStr, modName, modPhone, modEmail, modCity;
std::string delIdStr;
std::string auditExportFile = "audit_log.txt";
int sortField = 0, filterField = 0, auditLimit = 50;
std::vector<std::string> fieldNames = {"ФИО", "Телефон", "Email", "Город"};
int menuSelection = 0;
std::vector<std::string> menuItems = {
    "Просмотреть все записей", "Добавить запись", "Изменить запись",
    "Удалить запись", "Поиск по ФИО", "Сортировка", "Фильтрация",
    "Экспорт по городу", "Импорт из файла", "Журнал аудита",
    "Экспорт журнала", "Сменить пользователя", "Выход",
};

Element makeHeader(const std::string& title) {
    return vbox({text(title) | bold | center, separator()});
}

Element makeStatus() {
    return hbox({text("Статус: ") | bold, text(statusMessage)});
}

Element renderContactsTable(const std::vector<Contact>& contacts) {
    if (contacts.empty()) return text("Записи не найдены") | center;
    std::vector<std::vector<std::string>> data;
    std::vector<std::string> header;
    header.push_back("  №  ");
    header.push_back("        ФИО        ");
    header.push_back("    Телефон    ");
    header.push_back("       Email       ");
    header.push_back("     Город     ");
    data.push_back(header);
    for (const auto& c : contacts) {
        std::vector<std::string> row;
        row.push_back("  " + std::to_string(c.displayNumber) + "  ");
        row.push_back("  " + escapeForConsole(c.name) + "  ");
        row.push_back("  " + escapeForConsole(c.phone) + "  ");
        row.push_back("  " + escapeForConsole(c.email) + "  ");
        row.push_back("  " + escapeForConsole(c.city) + "  ");
        data.push_back(row);
    }
    auto table = ftxui::Table(data);
    table.SelectAll().Border(LIGHT);
    table.SelectRow(0).Decorate(bold);
    table.SelectAll().Decorate(hcenter);
    return table.Render() | flex;
}

Element renderAuditTable(const std::vector<AuditEntry>& entries) {
    if (entries.empty()) return text("Журнал аудита пуст") | center;
    std::vector<std::vector<std::string>> data;
    std::vector<std::string> header;
    header.push_back("  ID  ");
    header.push_back("       Время       ");
    header.push_back("  Пользователь  ");
    header.push_back(" Операция ");
    header.push_back("  Таблица  ");
    header.push_back(" ID зап. ");
    header.push_back("      Детали      ");
    data.push_back(header);
    for (const auto& e : entries) {
        std::vector<std::string> row;
        row.push_back("  " + std::to_string(e.id) + "  ");
        row.push_back("  " + e.actionTime + "  ");
        row.push_back("  " + e.username + "  ");
        row.push_back("  " + e.operation + "  ");
        row.push_back("  " + e.tableName + "  ");
        row.push_back("  " + std::to_string(e.recordId) + "  ");
        row.push_back("  " + escapeForConsole(e.details) + "  ");
        data.push_back(row);
    }
    auto table = ftxui::Table(data);
    table.SelectAll().Border(LIGHT);
    table.SelectRow(0).Decorate(bold);
    table.SelectAll().Decorate(hcenter);
    return table.Render() | flex;
}

Element renderPasswordField() {
    if (showPassword) return text(password) | flex;
    return text(std::string(password.size(), '*')) | flex;
}

Component makeAuthScreen() {
    auto uIn = Input(&username, "логин");
    auto pIn = Input(&password, "пароль");
    auto cb = Checkbox("Показать пароль", &showPassword);
    auto loginBtn = Button("Войти", []() {
        if (username.empty() || password.empty()) { statusMessage = "Заполните поля"; return; }
        try {
            db = std::make_unique<Database>(DEFAULT_CONN_STRING, password);
            if (db->loginUser(username, password)) {
                statusMessage = "Вход выполнен";
                currentTab = TAB_MENU;
            } else {
                statusMessage = "Неверный пароль";
                db.reset();
            }
        } catch (const std::exception& e) {
            statusMessage = std::string("Ошибка: ") + e.what();
            db.reset();
        }
    });
    auto regBtn = Button("Регистрация", []() {
        if (username.empty() || password.empty()) { statusMessage = "Заполните поля"; return; }
        try {
            Database tmp(DEFAULT_CONN_STRING, password);
            if (tmp.registerUser(username, password)) statusMessage = "Регистрация успешна. Войдите.";
            else statusMessage = "Пользователь уже существует";
        } catch (const std::exception& e) { statusMessage = std::string("Ошибка: ") + e.what(); }
    });
    auto cont = Container::Vertical({uIn, pIn, cb, loginBtn, regBtn});
    return Renderer(cont, [=]() {
        return vbox({
            makeHeader("Персональная база данных контактов"), text(""),
            text("АВТОРИЗАЦИЯ") | bold | center, text(""),
            hbox({text("Логин:  ") | bold, uIn->Render() | flex}),
            hbox({text("Пароль: ") | bold, renderPasswordField() | flex}),
            hbox({text(""), cb->Render()}), text(""),
            hbox({loginBtn->Render() | flex, text("  "), regBtn->Render() | flex}),
            text(""), makeStatus(),
        }) | border;
    });
}

Component makeMainMenu() {
    auto menu = Menu(&menuItems, &menuSelection);
    return Renderer(menu, [=]() {
        return vbox({
            makeHeader("Главное меню"), text(""),
            text("Пользователь: ") | bold, text(username), text(""),
            menu->Render() | flex, text(""),
            text("Enter — выбрать, Esc — выход"), makeStatus(),
        }) | border;
    });
}

Component makeListView() {
    auto back = Button("Назад", []() { currentTab = TAB_MENU; });
    return Renderer(back, [=]() {
        std::vector<Contact> contacts;
        if (db) {
            try { contacts = db->getAllContacts(); }
            catch (const std::exception& e) { statusMessage = std::string("Ошибка: ") + e.what(); }
        }
        return vbox({
            makeHeader("Просмотр всех записей"), text(""),
            renderContactsTable(contacts) | flex, text(""),
            text("Всего записей: " + std::to_string(contacts.size())) | center, text(""),
            back->Render() | center, makeStatus(),
        }) | border;
    });
}

Component makeAddView() {
    auto n = Input(&addName, "ФИО"), p = Input(&addPhone, "Телефон"),
         e = Input(&addEmail, "Email"), ct = Input(&addCity, "Город");
    auto addBtn = Button("Добавить", []() {
        addName = sanitizeUtf8(addName); addPhone = sanitizeUtf8(addPhone);
        addEmail = sanitizeUtf8(addEmail); addCity = sanitizeUtf8(addCity);
        std::string err;
        if (!isValidName(addName, err)) { statusMessage = "ФИО: " + err; return; }
        if (!isValidPhone(addPhone, err)) { statusMessage = "Телефон: " + err; return; }
        if (!isValidEmail(addEmail, err)) { statusMessage = "Email: " + err; return; }
        if (!isValidCity(addCity, err)) { statusMessage = "Город: " + err; return; }
        try {
            if (db->addContact(addName, addPhone, addEmail, addCity)) {
                addName.clear(); addPhone.clear(); addEmail.clear(); addCity.clear();
            }
        } catch (const std::exception& ex) {
            statusMessage = std::string("Ошибка: ") + ex.what();
        }
    });
    auto back = Button("Назад", []() { currentTab = TAB_MENU; });
    auto cont = Container::Vertical({n, p, e, ct, addBtn, back});
    return Renderer(cont, [=]() {
        return vbox({makeHeader("Добавление записей"), text(""),
            hbox({text("ФИО:     ") | bold, n->Render() | flex}),
            hbox({text("Телефон: ") | bold, p->Render() | flex}),
            hbox({text("Email:   ") | bold, e->Render() | flex}),
            hbox({text("Город:   ") | bold, ct->Render() | flex}), text(""),
            hbox({addBtn->Render() | flex, text("  "), back->Render() | flex}),
            makeStatus()}) | border;
    });
}

Component makeModifyView() {
    auto idIn = Input(&modIdStr, "Номер/email/телефон записи *");
    auto n = Input(&modName, "новое ФИО"),
         p = Input(&modPhone, "новый телефон"),
         e = Input(&modEmail, "новый email"),
         ct = Input(&modCity, "новый город");
    auto modBtn = Button("Изменить", []() {
        if (modIdStr.empty()) {
            statusMessage = "Введите номер, email или телефон записи";
            return;
        }

        int realId = -1;
        try {
            int displayNum = std::stoi(modIdStr);
            realId = db->findRealIdByDisplayNumber(displayNum);
        } catch (...) {
            realId = db->findRealIdByEmail(modIdStr);
            if (realId == -1) {
                realId = db->findRealIdByPhone(modIdStr);
            }
        }

        if (realId == -1) {
            statusMessage = "Запись не найдена";
            return;
        }

        modName = sanitizeUtf8(modName);
        modPhone = sanitizeUtf8(modPhone);
        modEmail = sanitizeUtf8(modEmail);
        modCity = sanitizeUtf8(modCity);

        if (modName.empty() && modPhone.empty() && modEmail.empty() && modCity.empty()) {
            statusMessage = "Заполните хотя бы одно поле для изменения";
            return;
        }

        std::string err;
        if (!modName.empty() && !isValidName(modName, err)) { statusMessage = "ФИО: " + err; return; }
        if (!modPhone.empty() && !isValidPhone(modPhone, err)) { statusMessage = "Телефон: " + err; return; }
        if (!modEmail.empty() && !isValidEmail(modEmail, err)) { statusMessage = "Email: " + err; return; }
        if (!modCity.empty() && !isValidCity(modCity, err)) { statusMessage = "Город: " + err; return; }

        try {
            if (db->modifyContact(realId, modName, modPhone, modEmail, modCity)) {
                modIdStr.clear();
                modName.clear();
                modPhone.clear();
                modEmail.clear();
                modCity.clear();
            }
        } catch (const std::exception& ex) {
            statusMessage = std::string("Ошибка: ") + ex.what();
        }
    });
    auto back = Button("Назад", []() { currentTab = TAB_MENU; });
    auto cont = Container::Vertical({idIn, n, p, e, ct, modBtn, back});
    return Renderer(cont, [=]() {
        return vbox({makeHeader("Изменение записей"), text(""),
            text("Обязательно: номер/email/телефон записи"), text(""),
            text("Заполните хотя бы одно поле для изменения"), text(""),
            hbox({text("Номер/email/телефон: ") | bold, idIn->Render() | flex}),
            hbox({text("ФИО:     ") | bold, n->Render() | flex}),
            hbox({text("Телефон: ") | bold, p->Render() | flex}),
            hbox({text("Email:   ") | bold, e->Render() | flex}),
            hbox({text("Город:   ") | bold, ct->Render() | flex}), text(""),
            hbox({modBtn->Render() | flex, text("  "), back->Render() | flex}),
            makeStatus()}) | border;
    });
}

Component makeDeleteView() {
    auto idIn = Input(&delIdStr, "Номер записи (или email/телефон)");
    auto delBtn = Button("Удалить", []() {
        if (delIdStr.empty()) { statusMessage = "Введите номер, email или телефон"; return; }
        int realId = -1;
        try {
            int displayNum = std::stoi(delIdStr);
            realId = db->findRealIdByDisplayNumber(displayNum);
        } catch (...) {
            realId = db->findRealIdByEmail(delIdStr);
            if (realId == -1) realId = db->findRealIdByPhone(delIdStr);
        }
        if (realId == -1) { statusMessage = "Запись не найдена"; return; }
        try {
            if (db->deleteContact(realId)) {
                delIdStr.clear();
            }
        } catch (const std::exception& ex) { statusMessage = std::string("Ошибка: ") + ex.what(); }
    });
    auto back = Button("Назад", []() { currentTab = TAB_MENU; });
    auto cont = Container::Vertical({idIn, delBtn, back});
    return Renderer(cont, [=]() {
        return vbox({makeHeader("Удаление записей"), text(""),
            hbox({text("Номер/email/телефон: ") | bold, idIn->Render() | flex}), text(""),
            hbox({delBtn->Render() | flex, text("  "), back->Render() | flex}),
            makeStatus()}) | border;
    });
}

Component makeSearchView() {
    auto in = Input(&searchQuery, "часть ФИО");
    auto btn = Button("Поиск", []() {
        if (searchQuery.empty()) { statusMessage = "Введите запрос"; return; }
        try { lastResults = db->searchByName(searchQuery);
              statusMessage = "Найдено: " + std::to_string(lastResults.size()); }
        catch (const std::exception& e) { statusMessage = std::string("Ошибка: ") + e.what(); }
    });
    auto back = Button("Назад", []() { currentTab = TAB_MENU; });
    auto cont = Container::Vertical({in, btn, back});
    return Renderer(cont, [=]() {
        return vbox({makeHeader("Поиск по ФИО"), text(""),
            hbox({text("Запрос: ") | bold, in->Render() | flex}), text(""),
            btn->Render() | center, text(""),
            renderContactsTable(lastResults) | flex, text(""),
            back->Render() | center, makeStatus()}) | border;
    });
}

Component makeSortView() {
    auto dd = Dropdown(&fieldNames, &sortField);
    auto asc = Button("По возрастанию", []() {
        try { lastResults = db->sortByField(sortField+1, true);
              statusMessage = "Сортировка: " + fieldNames[sortField] + " (возр.)"; } catch(...) {}
    });
    auto desc = Button("По убыванию", []() {
        try { lastResults = db->sortByField(sortField+1, false);
              statusMessage = "Сортировка: " + fieldNames[sortField] + " (убыв.)"; } catch(...) {}
    });
    auto back = Button("Назад", []() { currentTab = TAB_MENU; });
    auto cont = Container::Vertical({dd, asc, desc, back});
    return Renderer(cont, [=]() {
        return vbox({makeHeader("Сортировка"), text(""),
            hbox({text("Поле: ") | bold, dd->Render() | flex}), text(""),
            hbox({asc->Render() | flex, text("  "), desc->Render() | flex}), text(""),
            renderContactsTable(lastResults) | flex, text(""),
            back->Render() | center, makeStatus()}) | border;
    });
}

Component makeFilterView() {
    auto dd = Dropdown(&fieldNames, &filterField);
    auto in = Input(&filterValue, "значение");
    auto btn = Button("Фильтровать", []() {
        if (filterValue.empty()) { statusMessage = "Введите значение"; return; }
        try { lastResults = db->filterByCondition(filterField+1, filterValue);
              statusMessage = "Найдено: " + std::to_string(lastResults.size()); } catch(...) {}
    });
    auto back = Button("Назад", []() { currentTab = TAB_MENU; });
    auto cont = Container::Vertical({dd, in, btn, back});
    return Renderer(cont, [=]() {
        return vbox({makeHeader("Фильтрация"), text(""),
            hbox({text("Поле:     ") | bold, dd->Render() | flex}),
            hbox({text("Значение: ") | bold, in->Render() | flex}), text(""),
            btn->Render() | center, text(""),
            renderContactsTable(lastResults) | flex, text(""),
            back->Render() | center, makeStatus()}) | border;
    });
}

Component makeExportView() {
    auto cityIn = Input(&exportCity, "город");
    auto fileIn = Input(&importFile, "имя файла (например, filtered.dat)");
    auto btn = Button("Экспортировать", []() {
        if (exportCity.empty()) { statusMessage = "Введите город"; return; }
        if (importFile.empty()) { importFile = "filtered.dat"; }
        std::string fullPath = "exportCities/" + importFile;
        try {
            db->exportToSecondFile(exportCity, fullPath);
            statusMessage = "Экспорт завершён: " + fullPath;
        }
        catch (const std::exception& e) { statusMessage = std::string("Ошибка: ") + e.what(); }
    });
    auto back = Button("Назад", []() { currentTab = TAB_MENU; });
    auto cont = Container::Vertical({cityIn, fileIn, btn, back});
    return Renderer(cont, [=]() {
        return vbox({makeHeader("Экспорт по городу"), text(""),
            hbox({text("Город:     ") | bold, cityIn->Render() | flex}),
            hbox({text("Имя файла: ") | bold, fileIn->Render() | flex}), text(""),
            btn->Render() | center, text(""),
            back->Render() | center, makeStatus()}) | border;
    });
}

Component makeImportView() {
    auto in = Input(&importFile, "путь к файлу (filtered.dat)");
    auto btn = Button("Импортировать", []() {
        if (importFile.empty()) { statusMessage = "Введите путь к файлу"; return; }
        try {
            if (db->importFromFile(importFile)) {
                importFile.clear();
            }
        } catch (const std::exception& e) { statusMessage = std::string("Ошибка: ") + e.what(); }
    });
    auto back = Button("Назад", []() { currentTab = TAB_MENU; });
    auto cont = Container::Vertical({in, btn, back});
    return Renderer(cont, [=]() {
        return vbox({makeHeader("Импорт из файла"), text(""),
            text("Формат файла: бинарный filtered.dat"), text(""),
            hbox({text("Путь к файлу: ") | bold, in->Render() | flex}), text(""),
            hbox({btn->Render() | flex, text("  "), back->Render() | flex}),
            makeStatus()}) | border;
    });
}

Component makeAuditView() {
    auto btn = Button("Обновить журнал", []() {
        try {
            lastAudit = db->getAuditLog(auditLimit);
            statusMessage = "Записей в журнале: " + std::to_string(lastAudit.size());
        } catch (const std::exception& e) {
            statusMessage = std::string("Ошибка: ") + e.what();
        }
    });
    auto back = Button("Назад", []() { currentTab = TAB_MENU; });
    auto cont = Container::Vertical({btn, back});
    return Renderer(cont, [=]() {
        return vbox({
            makeHeader("Журнал аудита"), text(""),
            btn->Render() | center, text(""),
            renderAuditTable(lastAudit) | flex, text(""),
            back->Render() | center, makeStatus()
        }) | border;
    });
}

Component makeExportAuditView() {
    auto fileIn = Input(&auditExportFile, "имя файла (audit_log.txt)");
    auto btnTxt = Button("Экспорт в TXT", []() {
        if (auditExportFile.empty()) { auditExportFile = "audit_log.txt"; }
        std::string fullPath = "exportAudit/" + auditExportFile;
        try {
            if (db->exportAuditLog(fullPath, auditLimit)) {
                statusMessage = "Экспорт TXT: " + fullPath;
            }
        } catch (const std::exception& e) {
            statusMessage = std::string("Ошибка: ") + e.what();
        }
    });
    auto btnCsv = Button("Экспорт в CSV", []() {
        std::string baseName = auditExportFile.empty() ? "audit_log" : auditExportFile;
        auto dotPos = baseName.rfind('.');
        if (dotPos != std::string::npos) baseName = baseName.substr(0, dotPos);
        std::string fullPath = "exportAudit/" + baseName + ".csv";
        try {
            if (db->exportAuditLogCsv(fullPath, auditLimit)) {
                statusMessage = "Экспорт CSV: " + fullPath;
            }
        } catch (const std::exception& e) {
            statusMessage = std::string("Ошибка: ") + e.what();
        }
    });
    auto back = Button("Назад", []() { currentTab = TAB_MENU; });
    auto cont = Container::Vertical({fileIn, btnTxt, btnCsv, back});
    return Renderer(cont, [=]() {
        return vbox({makeHeader("Экспорт журнала аудита"), text(""),
            text("Форматы экспорта:"), text(""),
            text("  TXT — читаемый текстовый файл с таблицей"), text(""),
            text("  CSV — для открытия в Excel/Google Sheets"), text(""),
            hbox({text("Имя файла: ") | bold, fileIn->Render() | flex}), text(""),
            hbox({btnTxt->Render() | flex, text("  "), btnCsv->Render() | flex}), text(""),
            hbox({back->Render() | flex}),
            makeStatus()}) | border;
    });
}

int main() {
    #ifdef _WIN32
    SetConsoleOutputCP(65001); SetConsoleCP(65001);
    #else
    setlocale(LC_ALL, "ru_RU.UTF-8");
    #endif

    auto screen = ScreenInteractive::FitComponent();

    std::vector<Component> ordered;
    ordered.push_back(makeAuthScreen());
    ordered.push_back(makeMainMenu());
    ordered.push_back(makeListView());
    ordered.push_back(makeAddView());
    ordered.push_back(makeSearchView());
    ordered.push_back(makeSortView());
    ordered.push_back(makeFilterView());
    ordered.push_back(makeExportView());
    ordered.push_back(makeImportView());
    ordered.push_back(makeAuditView());
    ordered.push_back(makeExportAuditView());
    ordered.push_back(makeModifyView());
    ordered.push_back(makeDeleteView());

    auto tabContainer = Container::Tab(ordered, &currentTab);

    auto app = CatchEvent(tabContainer, [&](Event event) {
        if (event == Event::Return && currentTab == TAB_MENU) {
            switch (menuSelection) {
                case 0: currentTab = TAB_LIST; break;
                case 1: currentTab = TAB_ADD; break;
                case 2: currentTab = TAB_MODIFY; break;
                case 3: currentTab = TAB_DELETE; break;
                case 4: currentTab = TAB_SEARCH; break;
                case 5: currentTab = TAB_SORT; break;
                case 6: currentTab = TAB_FILTER; break;
                case 7: currentTab = TAB_EXPORT; break;
                case 8: currentTab = TAB_IMPORT; break;
                case 9: currentTab = TAB_AUDIT; break;
                case 10: currentTab = TAB_EXPORT_AUDIT; break;
                case 11:
                    db.reset();
                    username.clear();
                    password.clear();
                    currentTab = TAB_AUTH;
                    statusMessage = "Введите учётные данные";
                    break;
                case 12: screen.ExitLoopClosure()(); break;
            }
            return true;
        }
        if (event == Event::Escape) {
            if (currentTab == TAB_MENU) { screen.ExitLoopClosure()(); }
            else if (currentTab != TAB_AUTH) { currentTab = TAB_MENU; }
            return true;
        }
        return false;
    });

    screen.Loop(app);
    return 0;
}