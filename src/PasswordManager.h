#ifndef PASSMAN_PASSWORD_MANAGER_H
#define PASSMAN_PASSWORD_MANAGER_H

#include "AppRecord.h"
#include "AuditLogger.h"
#include "Repository.h"
#include "Stack.h"
#include "WebsiteRecord.h"

#include <memory>
#include <string>

namespace passman {

struct UndoAction {
    enum class Type { Added, Deleted };
    Type type;
    std::size_t index;
    std::unique_ptr<PasswordRecord> record;

    UndoAction(Type type, std::size_t index, std::unique_ptr<PasswordRecord> record)
        : type(type), index(index), record(std::move(record)) {}
};

class PasswordManager {
private:
    Repository<PasswordRecord> repository;
    Stack<UndoAction> undoStack;
    const MasterKey& masterKey;      // агрегация: ключ создан снаружи и не принадлежит менеджеру
    AuditLogger* logger;             // агрегация: менеджер использует внешний журнал
    int nextId;

    int findVectorIndexById(int id) const;
    std::unique_ptr<PasswordRecord> parseLine(const std::string& line);

public:
    PasswordManager(const MasterKey& masterKey, AuditLogger* logger);

    void addWebsite(const std::string& name, const std::string& url, const std::string& login,
                    const std::string& password, const std::string& category,
                    const std::vector<std::string>& tags);
    void addApplication(const std::string& name, const std::string& platform, const std::string& login,
                        const std::string& password, const std::string& category,
                        const std::vector<std::string>& tags);

    void displayAll() const;
    void editById(int id);
    void removeById(int id);
    void search(const std::string& query) const;
    void sortByName();
    void undoLastAction();
    void saveToFile(const std::string& filename) const;
    void loadFromFile(const std::string& filename);
    void statistics() const;
};

} // namespace passman

#endif
