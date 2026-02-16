#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <windows.h>
#include <iomanip>
#include <cctype>
#include <sstream>
#include <locale>

void setRussianConsole() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
}

enum class ServiceClass {
    Economy,
    Business,
    First
};

std::string serviceClassToString(ServiceClass sClass) {
    switch (sClass) {
    case ServiceClass::Economy: return "Эконом";
    case ServiceClass::Business: return "Бизнес";
    case ServiceClass::First: return "Первый";
    default: return "Неизвестно";
    }
}

bool isDigitSafe(char c) {
    return c >= '0' && c <= '9';
}

bool isValidPassport(const std::string& passport) {
    if (passport.length() != 10) {
        return false;
    }

    for (char c : passport) {
        if (!isDigitSafe(c)) {
            return false;
        }
    }

    return true;
}

bool isRussianLetter(char c) {
    unsigned char uc = static_cast<unsigned char>(c);
    return (uc >= 192 && uc <= 255) || (uc >= 128 && uc <= 175);
}

bool isRussianUpper(char c) {
    unsigned char uc = static_cast<unsigned char>(c);
    return (uc >= 192 && uc <= 223) || uc == 168;
}

bool isValidName(const std::string& name) {
    if (name.empty()) {
        return false;
    }

    if (!isRussianUpper(name[0])) {
        return false;
    }

    for (size_t i = 1; i < name.length(); i++) {
        if (!isRussianLetter(name[i])) {
            return false;
        }
    }

    return true;
}

bool isValidPrice(double price) {
    return price >= 0.01 && price <= 1000000.0;
}

int inputMenuChoice() {
    std::string input;
    int choice;

    while (true) {
        std::cout << "Выберите опцию: ";
        std::getline(std::cin, input);

        if (input.length() == 1 && input[0] >= '1' && input[0] <= '9') {
            choice = input[0] - '0';
            return choice;
        }
        else {
            std::cout << "Ошибка: Введите число от 1 до 9!\n";
        }
    }
}

class Tariff {
public:
    std::string destination;
    ServiceClass serviceClass;
    double price;

    Tariff(const std::string& dest, ServiceClass sClass, double p)
        : destination(dest), serviceClass(sClass), price(p) {
    }
};

class Ticket {
public:
    Tariff* tariff;
    std::string passengerName;
    std::string passportData;

    Ticket(Tariff* t, const std::string& name, const std::string& passport)
        : tariff(t), passengerName(name), passportData(passport) {
    }

    double getPrice() const {
        return tariff->price;
    }

    void displayInfo() const {
        std::cout << "Пассажир: " << passengerName
            << ", Паспорт: " << passportData
            << ", Направление: " << tariff->destination
            << ", Класс: " << serviceClassToString(tariff->serviceClass)
            << ", Цена: " << std::fixed << std::setprecision(2) << tariff->price << " руб.\n";
    }
};

class Airport {
private:
    static Airport* instance;
    std::vector<Tariff*> tariffs;
    std::vector<Ticket*> tickets;

    Airport() = default;

public:
    static Airport* getInstance() {
        if (instance == nullptr) {
            instance = new Airport();
        }
        return instance;
    }

    void addTariff(const std::string& dest, ServiceClass sClass, double price) {
        if (!isValidPrice(price)) {
            std::cout << "Ошибка: Стоимость билета должна быть в диапазоне от 0.01 до 1000000 руб.!\n";
            return;
        }

        for (auto tariff : tariffs) {
            if (tariff->destination == dest && tariff->serviceClass == sClass) {
                std::cout << "Тариф для данного направления и класса уже существует!\n";
                return;
            }
        }
        tariffs.push_back(new Tariff(dest, sClass, price));
        std::cout << "Тариф успешно добавлен.\n";
    }

    void buyTicket(const std::string& dest, ServiceClass sClass, const std::string& name, const std::string& passport) {
        if (name.empty() || passport.empty() || dest.empty()) {
            std::cout << "Ошибка: Все поля должны быть заполнены!\n";
            return;
        }

        if (!isValidPassport(passport)) {
            std::cout << "Ошибка: Паспортные данные должны содержать ровно 10 цифр!\n";
            return;
        }

        if (!isValidName(name)) {
            std::cout << "Ошибка: Имя пассажира должно начинаться с заглавной русской буквы и содержать только русские буквы!\n";
            return;
        }

        if (isPassportExists(passport) && getPassengerNameByPassport(passport) != name) {
            std::cout << "Ошибка: Паспортные данные уже зарегистрированы на другого пассажира!\n";
            std::cout << "Текущий пассажир: " << getPassengerNameByPassport(passport) << "\n";
            return;
        }

        Tariff* selectedTariff = nullptr;
        for (auto tariff : tariffs) {
            if (tariff->destination == dest && tariff->serviceClass == sClass) {
                selectedTariff = tariff;
                break;
            }
        }
        if (selectedTariff != nullptr) {
            tickets.push_back(new Ticket(selectedTariff, name, passport));
            std::cout << "Билет успешно приобретен!\n";
            std::cout << "Стоимость билета: " << std::fixed << std::setprecision(2) << selectedTariff->price << " руб.\n";
        }
        else {
            std::cout << "Ошибка: Тариф не найден!\n";
            std::cout << "Проверьте правильность введенных данных или добавьте нужный тариф.\n";
        }
    }

    bool isPassportExists(const std::string& passport) const {
        for (auto ticket : tickets) {
            if (ticket->passportData == passport) {
                return true;
            }
        }
        return false;
    }

    std::string getPassengerNameByPassport(const std::string& passport) const {
        for (auto ticket : tickets) {
            if (ticket->passportData == passport) {
                return ticket->passengerName;
            }
        }
        return "Не найден";
    }

    double getPassengerTotal(const std::string& passport) const {
        double total = 0.0;
        bool passengerFound = false;

        if (!isValidPassport(passport)) {
            std::cout << "Ошибка: Неверный формат паспортных данных! Должно быть 10 цифр.\n";
            return 0.0;
        }

        std::cout << "Билеты пассажира (паспорт: " << passport << "):\n";
        for (auto ticket : tickets) {
            if (ticket->passportData == passport) {
                ticket->displayInfo();
                total += ticket->getPrice();
                passengerFound = true;
            }
        }

        if (!passengerFound) {
            std::cout << "Пассажир с указанными паспортными данными не найден.\n";
        }
        return total;
    }

    double getAllTicketsTotal() const {
        double total = 0.0;
        std::cout << "Все проданные билеты:\n";
        for (auto ticket : tickets) {
            ticket->displayInfo();
            total += ticket->getPrice();
        }
        return total;
    }

    void displayTariffs() const {
        if (tariffs.empty()) {
            std::cout << "Нет доступных тарифов.\n";
            return;
        }

        std::cout << "Доступные тарифы:\n";
        std::cout << "--------------------------------------------------\n";
        for (auto tariff : tariffs) {
            std::cout << "Направление: " << std::setw(15) << std::left << tariff->destination
                << " Класс: " << std::setw(10) << std::left << serviceClassToString(tariff->serviceClass)
                << " Цена: " << std::fixed << std::setprecision(2) << tariff->price << " руб.\n";
        }
        std::cout << "--------------------------------------------------\n";
    }

    void displayAllPassengers() const {
        if (tickets.empty()) {
            std::cout << "В системе нет зарегистрированных пассажиров.\n";
            return;
        }

        std::cout << "Список всех пассажиров:\n";
        std::cout << "--------------------------------------------------\n";

        std::vector<std::string> uniquePassports;
        for (auto ticket : tickets) {
            if (std::find(uniquePassports.begin(), uniquePassports.end(), ticket->passportData) == uniquePassports.end()) {
                uniquePassports.push_back(ticket->passportData);
                std::cout << "Пассажир: " << std::setw(15) << std::left << ticket->passengerName
                    << " Паспорт: " << ticket->passportData
                    << " Количество билетов: " << getTicketCountForPassenger(ticket->passportData) << "\n";
            }
        }
        std::cout << "--------------------------------------------------\n";
        std::cout << "Всего уникальных пассажиров: " << uniquePassports.size() << "\n";
    }

    size_t getTicketCountForPassenger(const std::string& passport) const {
        size_t count = 0;
        for (auto ticket : tickets) {
            if (ticket->passportData == passport) {
                count++;
            }
        }
        return count;
    }

    void displayPassengerTickets(const std::string& passport) const {
        if (!isValidPassport(passport)) {
            std::cout << "Ошибка: Паспортные данные должны состоять только из 10 цифр!\n";
            return;
        }

        if (!isPassportExists(passport)) {
            std::cout << "Пассажир с указанными паспортными данными не найден.\n";
            return;
        }

        std::cout << "Все билеты пассажира " << getPassengerNameByPassport(passport)
            << " (паспорт: " << passport << "):\n";
        std::cout << "--------------------------------------------------\n";

        bool found = false;
        for (auto ticket : tickets) {
            if (ticket->passportData == passport) {
                ticket->displayInfo();
                found = true;
            }
        }

        if (found) {
            std::cout << "--------------------------------------------------\n";
            std::cout << "Всего билетов: " << getTicketCountForPassenger(passport) << "\n";
            double total = 0.0;
            for (auto ticket : tickets) {
                if (ticket->passportData == passport) {
                    total += ticket->getPrice();
                }
            }
            std::cout << "Общая стоимость: " << std::fixed << std::setprecision(2)
                << total << " руб.\n";
        }
    }

    bool passengerExists(const std::string& passport) const {
        return isPassportExists(passport);
    }

    size_t getTariffsCount() const {
        return tariffs.size();
    }

    size_t getTicketsCount() const {
        return tickets.size();
    }

    size_t getUniquePassengersCount() const {
        std::vector<std::string> uniquePassports;
        for (auto ticket : tickets) {
            if (std::find(uniquePassports.begin(), uniquePassports.end(), ticket->passportData) == uniquePassports.end()) {
                uniquePassports.push_back(ticket->passportData);
            }
        }
        return uniquePassports.size();
    }

    ~Airport() {
        for (auto tariff : tariffs) delete tariff;
        for (auto ticket : tickets) delete ticket;
    }
};

Airport* Airport::instance = nullptr;

ServiceClass inputServiceClass() {
    std::string input;
    int choice;

    while (true) {
        std::cout << "Выберите класс обслуживания:\n";
        std::cout << "0 - Эконом\n";
        std::cout << "1 - Бизнес\n";
        std::cout << "2 - Первый\n";
        std::cout << "Ваш выбор: ";
        std::getline(std::cin, input);

        if (input.length() == 1 && input[0] >= '0' && input[0] <= '2') {
            choice = input[0] - '0';
            return static_cast<ServiceClass>(choice);
        }
        else {
            std::cout << "Ошибка: Введите целое число от 0 до 2!\n";
        }
    }
}

std::string inputName(const std::string& prompt) {
    std::string value;
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, value);

        if (isValidName(value)) {
            return value;
        }
        else {
            std::cout << "Ошибка: Имя должно начинаться с заглавной русской буквы и содержать только русские буквы!\n";
            std::cout << "Пример: Иван, Анна, Петр, Мария, Александр\n";
            std::cout << "Пожалуйста, введите снова: ";
        }
    }
}

std::string inputString(const std::string& prompt) {
    std::string value;
    std::cout << prompt;
    std::getline(std::cin, value);
    return value;
}

std::string inputPassport(const std::string& prompt) {
    std::string value;
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, value);

        if (isValidPassport(value)) {
            return value;
        }
        else {
            std::cout << "Ошибка: Паспортные данные должны состоять только из 10 цифр!\n";
            std::cout << "Пожалуйста, введите снова: ";
        }
    }
}

double inputDouble(const std::string& prompt) {
    std::string input;
    double value;

    while (true) {
        std::cout << prompt;
        std::getline(std::cin, input);

        if (input.empty()) {
            std::cout << "Ошибка: Введите число!\n";
            continue;
        }

        // Удаляем начальные и конечные пробелы
        input.erase(0, input.find_first_not_of(" \t"));
        input.erase(input.find_last_not_of(" \t") + 1);

        if (input.empty()) {
            std::cout << "Ошибка: Введите число!\n";
            continue;
        }

        // Проверяем, чтобы первый символ был цифра
        if (!(input[0] >= '0' && input[0] <= '9')) {
            std::cout << "Ошибка: Стоимость должна начинаться с цифры!\n";
            std::cout << "Пример: 1500, 2500.50, 3000,75\n";
            continue;
        }

        bool validInput = true;
        bool hasDecimalPoint = false;
        bool hasDigit = false;

        // Проверяем каждый символ
        for (size_t i = 0; i < input.length(); i++) {
            char c = input[i];

            if (c >= '0' && c <= '9') {
                hasDigit = true;
            }
            else if (c == '.' || c == ',') {
                if (hasDecimalPoint) {
                    validInput = false;
                    break;
                }
                hasDecimalPoint = true;

                // Проверяем, что после точки есть цифры
                if (i == input.length() - 1) {
                    validInput = false;
                    break;
                }

                // Проверяем, что после точки или запятой идет цифра
                if (i < input.length() - 1 && !(input[i + 1] >= '0' && input[i + 1] <= '9')) {
                    validInput = false;
                    break;
                }
            }
            else {
                validInput = false;
                break;
            }
        }

        if (!validInput || !hasDigit) {
            std::cout << "Ошибка: Введите корректное число (только цифры, точка или запятая для дробной части)!\n";
            std::cout << "Пример: 1500, 2500.50, 3000,75\n";
            continue;
        }

        // Заменяем запятую на точку для корректного преобразования
        std::replace(input.begin(), input.end(), ',', '.');

        try {
            value = std::stod(input);

            // ПРОВЕРКА ДИАПАЗОНА СТОИМОСТИ - от 0.01 до 1000000
            if (value < 0.01) {
                std::cout << "Ошибка: Стоимость не может быть меньше 0.01 рубля!\n";
                std::cout << "Пожалуйста, введите значение от 0.01 до 1000000\n";
                continue;
            }

            if (value > 1000000.0) {
                std::cout << "Ошибка: Стоимость не может превышать 1,000,000 рублей!\n";
                std::cout << "Пожалуйста, введите значение от 0.01 до 1000000\n";
                continue;
            }

            return value;
        }
        catch (const std::exception& e) {
            std::cout << "Ошибка: Введите корректное число!\n";
            std::cout << "Пример: 1500, 2500.50, 3000,75\n";
        }
    }
}

void displayMenu() {
    std::cout << "\n========================================\n";
    std::cout << "         СИСТЕМА АЭРОПОРТА\n";
    std::cout << "========================================\n";
    std::cout << "1. Добавить тариф\n";
    std::cout << "2. Показать все тарифы\n";
    std::cout << "3. Купить билет\n";
    std::cout << "4. Общая стоимость билетов пассажира\n";
    std::cout << "5. Общая стоимость всех проданных билетов\n";
    std::cout << "6. Статистика\n";
    std::cout << "7. Список всех пассажиров\n";
    std::cout << "8. Показать все билеты пассажира\n";
    std::cout << "9. Выход\n";
    std::cout << "========================================\n";
}

int main() {
    setRussianConsole();

    Airport* airport = Airport::getInstance();
    int choice;

    std::cout << "Добро пожаловать в систему управления аэропортом!\n";

    do {
        displayMenu();
        choice = inputMenuChoice();

        switch (choice) {
        case 1: {
            std::string dest = inputString("Введите направление: ");
            ServiceClass sClass = inputServiceClass();
            double price = inputDouble("Введите цену (руб.): ");
            airport->addTariff(dest, sClass, price);
            break;
        }
        case 2:
            airport->displayTariffs();
            break;
        case 3: {
            if (airport->getTariffsCount() == 0) {
                std::cout << "Ошибка: Нет доступных тарифов. Сначала добавьте тарифы.\n";
                break;
            }
            std::string dest = inputString("Введите направление: ");
            ServiceClass sClass = inputServiceClass();
            std::string name = inputName("Введите имя пассажира: ");
            std::string passport = inputPassport("Введите паспортные данные (10 цифр): ");
            airport->buyTicket(dest, sClass, name, passport);
            break;
        }
        case 4: {
            std::string passport = inputPassport("Введите паспортные данные (10 цифр): ");
            double total = airport->getPassengerTotal(passport);
            if (total > 0) {
                std::cout << "========================================\n";
                std::cout << "ОБЩАЯ СТОИМОСТЬ БИЛЕТОВ ПАССАЖИРА: " << std::fixed << std::setprecision(2) << total << " руб.\n";
                std::cout << "========================================\n";
            }
            break;
        }
        case 5: {
            double total = airport->getAllTicketsTotal();
            std::cout << "========================================\n";
            std::cout << "ОБЩАЯ СТОИМОСТЬ ВСЕХ ПРОДАННЫХ БИЛЕТОВ: " << std::fixed << std::setprecision(2) << total << " руб.\n";
            std::cout << "========================================\n";
            break;
        }
        case 6: {
            std::cout << "========================================\n";
            std::cout << "СТАТИСТИКА СИСТЕМЫ:\n";
            std::cout << "Количество тарифов: " << airport->getTariffsCount() << "\n";
            std::cout << "Количество проданных билетов: " << airport->getTicketsCount() << "\n";
            std::cout << "Количество уникальных пассажиров: " << airport->getUniquePassengersCount() << "\n";
            std::cout << "========================================\n";
            break;
        }
        case 7:
            airport->displayAllPassengers();
            break;
        case 8: {
            std::string passport = inputPassport("Введите паспортные данные (10 цифр): ");
            airport->displayPassengerTickets(passport);
            break;
        }
        case 9:
            std::cout << "Выход из системы...\n";
            break;
        }
    } while (choice != 9);

    delete airport;
    return 0;
}