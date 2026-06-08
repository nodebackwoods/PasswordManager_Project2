#include "Exception.h"
#include "PasswordManager.h"

#include <iostream>
#ifdef _WIN32
#include <windows.h>
#endif
#include <limits>
#include <sstream>
#include <vector>

using namespace passman;

std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string value;
    std::getline(std::cin, value);
    return value;
}

std::vector<std::string> readTags() {
    std::string line = readLine("Теги через запятую: ");
    std::vector<std::string> tags;
    std::stringstream ss(line);
    std::string tag;
    while (std::getline(ss, tag, ',')) {
        if (!tag.empty()) tags.push_back(tag);
    }
    return tags;
}

int readInt(const std::string& prompt) {
    std::cout << prompt;
    int value;
    if (!(std::cin >> value)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        throw PasswordManagerException("Ожидалось целое число");
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return value;
}

void showMenu() {
    std::cout << "\n===== Менеджер паролей =====\n"
              << "1. Добавить логин/пароль от сайта\n"
              << "2. Добавить логин/пароль от приложения\n"
              << "3. Показать все записи\n"
              << "4. Редактировать запись по ID\n"
              << "5. Удалить запись по ID\n"
              << "6. Поиск по названию/логину/категории/тегам\n"
              << "7. Сортировать по названию\n"
              << "8. Сохранить в файл\n"
              << "9. Статистика\n"
              << "10. Отменить последнее добавление/удаление\n"
              << "0. Выход\n";
}

int main() {
    #ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    try {
        std::cout << "Введите мастер-ключ для шифрования/расшифровки: ";
        std::string key;
        std::getline(std::cin, key);
        MasterKey masterKey(key);
        AuditLogger logger;
        PasswordManager manager(masterKey, &logger);

        manager.loadFromFile("data.txt");

        // Демонстрация конструктора копирования: создаём временную запись и копию.
        WebsiteRecord demo(0, "Demo", "https://demo.local", "demo", "demo-pass", "demo", {}, masterKey);
        WebsiteRecord demoCopy(demo);
        (void)demoCopy;

        bool running = true;
        while (running) {
            try {
                showMenu();
                int choice = readInt("Выберите пункт: ");

                switch (choice) {
                    case 1: {
                        std::string name = readLine("Название сайта: ");
                        std::string url = readLine("URL: ");
                        std::string login = readLine("Логин: ");
                        std::string password = readLine("Пароль: ");
                        std::string category = readLine("Категория: ");
                        manager.addWebsite(name, url, login, password, category, readTags());
                        break;
                    }
                    case 2: {
                        std::string name = readLine("Название приложения: ");
                        std::string platform = readLine("Платформа: ");
                        std::string login = readLine("Логин: ");
                        std::string password = readLine("Пароль: ");
                        std::string category = readLine("Категория: ");
                        manager.addApplication(name, platform, login, password, category, readTags());
                        break;
                    }
                    case 3:
                        manager.displayAll();
                        break;
                    case 4:
                        manager.editById(readInt("ID для редактирования: "));
                        break;
                    case 5:
                        manager.removeById(readInt("ID для удаления: "));
                        break;
                    case 6:
                        manager.search(readLine("Строка поиска: "));
                        break;
                    case 7:
                        manager.sortByName();
                        std::cout << "Сортировка выполнена.\n";
                        break;
                    case 8:
                        manager.saveToFile("data.txt");
                        break;
                    case 9:
                        manager.statistics();
                        break;
                    case 10:
                        manager.undoLastAction();
                        break;
                    case 0:
                        manager.saveToFile("data.txt");
                        running = false;
                        break;
                    default:
                        std::cout << "Нет такого пункта меню.\n";
                }
            } catch (const PasswordManagerException& ex) {
                std::cout << "Ошибка: " << ex.what() << '\n';
            } catch (const std::exception& ex) {
                std::cout << "Непредвиденная ошибка: " << ex.what() << '\n';
            }
        }
    } catch (const std::exception& ex) {
        std::cout << "Критическая ошибка: " << ex.what() << '\n';
        return 1;
    }
    return 0;
}
