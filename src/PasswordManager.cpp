#include "PasswordManager.h"
#include "Exception.h"
#include "Serializer.h"

#include <algorithm>
#include <fstream>
#include <iostream>
#include <limits>
#include <map>

namespace passman {

PasswordManager::PasswordManager(const MasterKey& masterKey, AuditLogger* logger)
    : repository(), undoStack(), masterKey(masterKey), logger(logger), nextId(1) {}

int PasswordManager::findVectorIndexById(int id) const {
    for (std::size_t i = 0; i < repository.size(); ++i) {
        if (repository[i].getId() == id) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

void PasswordManager::addWebsite(const std::string& name, const std::string& url, const std::string& login,
                                 const std::string& password, const std::string& category,
                                 const std::vector<std::string>& tags) {
    auto record = std::make_unique<WebsiteRecord>(nextId++, name, url, login, password, category, tags, masterKey);
    undoStack.push(UndoAction(UndoAction::Type::Added, repository.size(), record->clone()));
    repository.add(std::move(record));
    if (logger) logger->log("Добавлена запись сайта");
}

void PasswordManager::addApplication(const std::string& name, const std::string& platform, const std::string& login,
                                     const std::string& password, const std::string& category,
                                     const std::vector<std::string>& tags) {
    auto record = std::make_unique<AppRecord>(nextId++, name, platform, login, password, category, tags, masterKey);
    undoStack.push(UndoAction(UndoAction::Type::Added, repository.size(), record->clone()));
    repository.add(std::move(record));
    if (logger) logger->log("Добавлена запись приложения");
}

void PasswordManager::displayAll() const {
    if (repository.empty()) {
        std::cout << "Записей пока нет.\n";
        return;
    }

    for (auto it = repository.begin(); it != repository.end(); ++it) { // STL-итераторы
        (*it)->display(masterKey); // полиморфизм через указатель на базовый класс

        if (const WebsiteRecord* site = dynamic_cast<const WebsiteRecord*>(it->get())) {
            std::cout << "  Проверка dynamic_cast: это сайт с URL " << site->getUrl() << '\n';
        } else if (const AppRecord* app = dynamic_cast<const AppRecord*>(it->get())) {
            std::cout << "  Проверка dynamic_cast: это приложение для " << app->getPlatform() << '\n';
        }
    }
}

void PasswordManager::editById(int id) {
    int index = findVectorIndexById(id);
    if (index < 0) {
        throw PasswordManagerException("Запись с таким ID не найдена");
    }

    PasswordRecord& record = repository[static_cast<std::size_t>(index)];
    std::string input;

    std::cout << "Новое название (Enter - оставить текущее): ";
    std::getline(std::cin, input);
    if (!input.empty()) record.setName(input);

    std::cout << "Новый логин (Enter - оставить текущий): ";
    std::getline(std::cin, input);
    if (!input.empty()) record.setLogin(input);

    std::cout << "Новый пароль (Enter - оставить текущий): ";
    std::getline(std::cin, input);
    if (!input.empty()) record.setPassword(input, masterKey);

    std::cout << "Новая категория (Enter - оставить текущую): ";
    std::getline(std::cin, input);
    if (!input.empty()) record.setCategory(input);

    if (WebsiteRecord* site = dynamic_cast<WebsiteRecord*>(&record)) {
        std::cout << "Новый URL (Enter - оставить текущий): ";
        std::getline(std::cin, input);
        if (!input.empty()) site->setUrl(input);
    } else if (AppRecord* app = dynamic_cast<AppRecord*>(&record)) {
        std::cout << "Новая платформа (Enter - оставить текущую): ";
        std::getline(std::cin, input);
        if (!input.empty()) app->setPlatform(input);
    }

    if (logger) logger->log("Запись отредактирована");
}

void PasswordManager::removeById(int id) {
    int index = findVectorIndexById(id);
    if (index < 0) {
        throw PasswordManagerException("Запись с таким ID не найдена");
    }
    auto removed = repository.removeAt(static_cast<std::size_t>(index));
    undoStack.push(UndoAction(UndoAction::Type::Deleted, static_cast<std::size_t>(index), std::move(removed)));
    if (logger) logger->log("Запись удалена");
}

void PasswordManager::search(const std::string& query) const {
    bool found = false;
    for (const auto& item : repository.getItems()) {
        bool tagMatches = false;
        for (const auto& tag : item->getTags()) {
            if (tag.find(query) != std::string::npos) tagMatches = true;
        }
        if (item->getName().find(query) != std::string::npos ||
            item->getLogin().find(query) != std::string::npos ||
            item->getCategory().find(query) != std::string::npos || tagMatches) {
            item->display(masterKey);
            found = true;
        }
    }
    if (!found) std::cout << "Совпадений не найдено.\n";
}

void PasswordManager::sortByName() {
    auto& items = repository.getItems();
    std::sort(items.begin(), items.end(), [](const std::unique_ptr<PasswordRecord>& a,
                                             const std::unique_ptr<PasswordRecord>& b) {
        return a->getName() < b->getName();
    }); // лямбда-функция
    if (logger) logger->log("Записи отсортированы по названию");
}

void PasswordManager::undoLastAction() {
    UndoAction action = undoStack.pop();
    if (action.type == UndoAction::Type::Added) {
        int index = findVectorIndexById(action.record->getId());
        if (index >= 0) {
            repository.removeAt(static_cast<std::size_t>(index));
            std::cout << "Отменено добавление записи.\n";
        }
    } else if (action.type == UndoAction::Type::Deleted) {
        repository.add(std::move(action.record));
        std::cout << "Отменено удаление записи.\n";
    }
    if (logger) logger->log("Выполнена отмена действия");
}

void PasswordManager::saveToFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file) {
        throw PasswordManagerException("Не удалось открыть файл для сохранения");
    }
    for (const auto& item : repository.getItems()) {
        file << item->serialize() << '\n';
    }
    std::cout << "Данные сохранены в файл " << filename << "\n";
}

std::unique_ptr<PasswordRecord> PasswordManager::parseLine(const std::string& line) {
    std::vector<std::string> fields = splitEscaped(line);
    if (fields.size() != 8) {
        throw PasswordManagerException("Некорректная строка файла данных");
    }

    std::string type = fields[0];
    int id = std::stoi(fields[1]);
    const std::string& name = fields[2];
    const std::string& extra = fields[3];
    const std::string& login = fields[4];
    const std::string& encrypted = fields[5];
    const std::string& category = fields[6];
    std::vector<std::string> tags = splitTags(fields[7]);

    std::string plain = CryptoEngine().decrypt(encrypted, masterKey);
    if (id >= nextId) nextId = id + 1;

    if (type == "website") {
        return std::make_unique<WebsiteRecord>(id, name, extra, login, plain, category, tags, masterKey);
    }
    if (type == "application") {
        return std::make_unique<AppRecord>(id, name, extra, login, plain, category, tags, masterKey);
    }
    throw PasswordManagerException("Неизвестный тип записи в файле");
}

void PasswordManager::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file) {
        std::cout << "Файл данных не найден, будет создан при сохранении.\n";
        return;
    }

    repository.clear();
    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty()) {
            repository.add(parseLine(line));
        }
    }
    std::cout << "Загружено записей: " << repository.size() << "\n";
}

void PasswordManager::statistics() const {
    std::map<std::string, int> byCategory;
    for (const auto& item : repository.getItems()) {
        ++byCategory[item->getCategory()];
    }

    std::cout << "Всего записей в хранилище: " << repository.size() << '\n';
    std::cout << "Всего созданных объектов PasswordRecord: " << PasswordRecord::getTotalCreated() << '\n';
    for (const auto& pair : byCategory) {
        std::cout << "Категория '" << pair.first << "': " << pair.second << "\n";
    }
}

} // namespace passman
