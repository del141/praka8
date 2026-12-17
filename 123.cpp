#include <climits>
#include <iostream>
#include <map>
#include <sstream>
#include <string>

#ifdef _WIN32
#include <windows.h>
#endif

struct Sneaker {
    std::string model;
    double size;
    int quantity;
};

template <typename T>
bool readNumber(const char* prompt, T& number) {
    std::cout << prompt;
    std::string line;
    std::getline(std::cin, line);
    std::istringstream input(line);

    if (!(input >> number)) return false;
    char extra;
    return !(input >> extra);
}

int main() {
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif

    std::map<int, Sneaker> stock;
    int lastId = 0;

    while (std::cin) {
        std::cout << "\nСклад магазина кроссовок\n"
                     "1. Добавить\n2. Показать склад\n3. Изменить\n4. Удалить\n"
                     "5. Выдать одну пару\n6. Пополнить запас\n0. Выход\n";

        int choice;
        if (!readNumber("Ваш выбор: ", choice) || choice < 0 || choice > 6) {
            std::cout << "Введите номер от 0 до 6.\n";
            continue;
        }
        if (choice == 0) break;

        if (choice == 2 || (choice > 2 && stock.empty())) {
            if (stock.empty()) std::cout << "Склад пуст.\n";
            for (const auto& [id, item] : stock) {
                std::cout << "ID " << id << " | " << item.model
                          << " | EU " << item.size << " | Пар: " << item.quantity << '\n';
            }
            continue;
        }

        int id = 0;
        if (choice > 2 && (!readNumber("ID позиции: ", id) || stock.count(id) == 0)) {
            std::cout << "Позиция с таким ID не найдена.\n";
            continue;
        }

        if (choice == 1 || choice == 3) {
            Sneaker item;
            std::cout << "Модель: ";
            std::getline(std::cin, item.model);

            if (item.model.find_first_not_of(" \t\r") == std::string::npos) {
                std::cout << "Введите название модели.\n";
                continue;
            }
            if (!readNumber("Размер EU (например 42.5): ", item.size)
                || item.size < 1 || item.size > 100) {
                std::cout << "Размер должен быть от 1 до 100.\n";
                continue;
            }
            if (!readNumber("Количество пар: ", item.quantity) || item.quantity < 0) {
                std::cout << "Количество пар должно быть целым числом от нуля.\n";
                continue;
            }

            if (choice == 1) {
                if (lastId == INT_MAX) {
                    std::cout << "Достигнут предел идентификаторов.\n";
                    continue;
                }
                id = ++lastId;
            }
            stock[id] = item;
            std::cout << "Позиция сохранена. ID " << id << '\n';
            continue;
        }

        if (choice == 4) {
            stock.erase(id);
            std::cout << "Позиция удалена.\n";
            continue;
        }

        int& quantity = stock[id].quantity;

        if (choice == 5) {
            if (quantity == 0) {
                std::cout << "Пар на складе нет.\n";
            } else {
                --quantity;
                std::cout << "Выдана одна пара. Осталось: " << quantity << '\n';
            }
            continue;
        }

        int amount;
        if (!readNumber("Сколько пар добавить: ", amount) || amount <= 0) {
            std::cout << "Недопустимое количество пар.\n";
            continue;
        }
        if (amount > INT_MAX - quantity) {
            std::cout << "Недопустимое количество пар.\n";
            continue;
        }
        quantity += amount;
        std::cout << "Запас пополнен. Теперь пар: " << quantity << '\n';
    }
}
