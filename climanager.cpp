#include "climanager.h"
#include "csvmanager.h"
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <limits>

#ifdef _WIN32
#include <windows.h>
#include <conio.h>
#else
#include <unistd.h>
#endif

// ANSI color codes
const std::string CLIManager::RESET = "\033[0m";
const std::string CLIManager::BOLD = "\033[1m";
const std::string CLIManager::RED = "\033[31m";
const std::string CLIManager::GREEN = "\033[32m";
const std::string CLIManager::YELLOW = "\033[33m";
const std::string CLIManager::BLUE = "\033[34m";
const std::string CLIManager::MAGENTA = "\033[35m";
const std::string CLIManager::CYAN = "\033[36m";
const std::string CLIManager::WHITE = "\033[37m";
const std::string CLIManager::BG_RED = "\033[41m";
const std::string CLIManager::BG_GREEN = "\033[42m";
const std::string CLIManager::BG_YELLOW = "\033[43m";

CLIManager::CLIManager()
{
#ifdef _WIN32
    // Enable ANSI colors on Windows
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(hOut, dwMode);

    // Set UTF-8 encoding
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
}

void CLIManager::clearScreen()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void CLIManager::printSeparator(char ch, int length)
{
    std::cout << CYAN << std::string(length, ch) << RESET << std::endl;
}

void CLIManager::printHeader(const std::string& title)
{
    clearScreen();
    printSeparator('=', 120);
    std::cout << BOLD << CYAN << "  " << title << RESET << std::endl;
    printSeparator('=', 120);
    std::cout << std::endl;
}

void CLIManager::printSuccess(const std::string& message)
{
    std::cout << GREEN << "✓ " << message << RESET << std::endl;
}

void CLIManager::printError(const std::string& message)
{
    std::cout << RED << "✗ " << message << RESET << std::endl;
}

void CLIManager::printInfo(const std::string& message)
{
    std::cout << BLUE << "ℹ " << message << RESET << std::endl;
}

void CLIManager::printWarning(const std::string& message)
{
    std::cout << YELLOW << "⚠ " << message << RESET << std::endl;
}

void CLIManager::waitForEnter()
{
    std::cout << std::endl << CYAN << "Нажмите Enter для продолжения..." << RESET;
    std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
    std::cin.get();
}

void CLIManager::run()
{
    while (true) {
        showMainMenu();
    }
}

void CLIManager::showMainMenu()
{
    printHeader("СИСТЕМА РАСПРЕДЕЛЕНИЯ СТУДЕНТОВ В ОБЩЕЖИТИИ");

    std::cout << BOLD << "  Статус данных:" << RESET << std::endl;
    std::cout << "    Студентов загружено: " << YELLOW << m_students.size() << RESET << std::endl;
    std::cout << "    Комнат загружено: " << YELLOW << m_rooms.size() << RESET << std::endl;
    std::cout << std::endl;

    printSeparator('-', 120);
    std::cout << BOLD << "  Меню:" << RESET << std::endl;
    std::cout << "    " << GREEN << "1" << RESET << " - Загрузить студентов из файла" << std::endl;
    std::cout << "    " << GREEN << "2" << RESET << " - Загрузить комнаты из файла" << std::endl;
    std::cout << "    " << GREEN << "3" << RESET << " - Выполнить распределение" << std::endl;
    std::cout << "    " << GREEN << "4" << RESET << " - Показать список студентов" << std::endl;
    std::cout << "    " << GREEN << "5" << RESET << " - Показать список комнат" << std::endl;
    std::cout << "    " << GREEN << "6" << RESET << " - Показать статистику" << std::endl;
    std::cout << "    " << GREEN << "7" << RESET << " - Сохранить отчет" << std::endl;
    std::cout << "    " << GREEN << "8" << RESET << " - Очистить распределение" << std::endl;
    std::cout << "    " << RED << "0" << RESET << " - Выход" << std::endl;
    printSeparator('-', 120);

    std::cout << std::endl << CYAN << "Выберите действие: " << RESET;

    int choice;
    std::cin >> choice;

    if (std::cin.fail()) {
        std::cin.clear();
        std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
        printError("Неверный ввод!");
        waitForEnter();
        return;
    }

    std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');

    switch (choice) {
        case 1: loadStudentsFromFile(); break;
        case 2: loadRoomsFromFile(); break;
        case 3: performDistribution(); break;
        case 4: showStudents(); break;
        case 5: showRooms(); break;
        case 6: showStatistics(); break;
        case 7: saveResults(); break;
        case 8: clearDistribution(); break;
        case 0:
            printHeader("ЗАВЕРШЕНИЕ РАБОТЫ");
            printInfo("Спасибо за использование программы!");
            exit(0);
        default:
            printError("Неверный выбор!");
            waitForEnter();
    }
}

void CLIManager::loadStudentsFromFile()
{
    printHeader("ЗАГРУЗКА СТУДЕНТОВ");

    std::cout << CYAN << "Введите путь к файлу CSV: " << RESET;
    std::string filename;
    std::getline(std::cin, filename);

    std::string error;
    m_students = CSVManager::loadStudents(filename, error);

    if (!error.empty()) {
        printError(error);
    }

    if (!m_students.empty()) {
        printSuccess("Загружено студентов: " + std::to_string(m_students.size()));
    } else {
        printWarning("Студенты не загружены");
    }

    waitForEnter();
}

void CLIManager::loadRoomsFromFile()
{
    printHeader("ЗАГРУЗКА КОМНАТ");

    std::cout << CYAN << "Введите путь к файлу CSV: " << RESET;
    std::string filename;
    std::getline(std::cin, filename);

    std::string error;
    m_rooms = CSVManager::loadRooms(filename, error);

    if (!error.empty()) {
        printError(error);
    }

    if (!m_rooms.empty()) {
        printSuccess("Загружено комнат: " + std::to_string(m_rooms.size()));
    } else {
        printWarning("Комнаты не загружены");
    }

    waitForEnter();
}

void CLIManager::performDistribution()
{
    printHeader("ВЫПОЛНЕНИЕ РАСПРЕДЕЛЕНИЯ");

    if (m_students.empty() || m_rooms.empty()) {
        printError("Загрузите студентов и комнаты перед распределением!");
        waitForEnter();
        return;
    }

    printInfo("Выполняется распределение...");
    Distributor::DistributionResult result = m_distributor.distribute(m_students, m_rooms);

    std::cout << std::endl;
    printSeparator('-', 120);
    std::cout << BOLD << GREEN << "  РЕЗУЛЬТАТ РАСПРЕДЕЛЕНИЯ:" << RESET << std::endl;
    printSeparator('-', 120);
    std::cout << result.message << std::endl;
    printSeparator('-', 120);

    printSuccess("Распределение выполнено успешно!");
    waitForEnter();
}

void CLIManager::showStudents()
{
    printHeader("СПИСОК СТУДЕНТОВ");

    if (m_students.empty()) {
        printWarning("Список студентов пуст. Загрузите данные из файла.");
        waitForEnter();
        return;
    }

    std::cout << BOLD;
    std::cout << std::left << std::setw(6) << "ID"
              << std::setw(35) << "ФИО"
              << std::setw(8) << "Пол"
              << std::setw(30) << "Льгота"
              << std::setw(12) << "Группа"
              << std::setw(15) << "Дата рожд."
              << std::setw(10) << "Комната" << RESET << std::endl;
    printSeparator('-', 120);

    for (const Student& student : m_students) {
        if (student.hasPriority()) {
            std::cout << YELLOW;
        }

        std::cout << std::left << std::setw(6) << student.getId()
                  << std::setw(35) << student.getFullName()
                  << std::setw(8) << student.getGenderString()
                  << std::setw(30) << student.getPriorityString()
                  << std::setw(12) << student.getGroup()
                  << std::setw(15) << student.getBirthDate().toString();

        if (student.getAssignedRoomId() > 0) {
            std::cout << GREEN << std::setw(10) << student.getAssignedRoomId();
        } else {
            std::cout << RED << std::setw(10) << "Нет";
        }

        std::cout << RESET << std::endl;
    }

    printSeparator('-', 120);
    std::cout << BOLD << "Всего студентов: " << m_students.size() << RESET << std::endl;

    waitForEnter();
}

void CLIManager::showRooms()
{
    printHeader("СПИСОК КОМНАТ");

    if (m_rooms.empty()) {
        printWarning("Список комнат пуст. Загрузите данные из файла.");
        waitForEnter();
        return;
    }

    std::cout << BOLD;
    std::cout << std::left << std::setw(6) << "ID"
              << std::setw(12) << "Номер"
              << std::setw(10) << "Пол"
              << std::setw(18) << "Вместимость"
              << std::setw(12) << "Занято"
              << std::setw(12) << "Свободно" << RESET << std::endl;
    printSeparator('-', 120);

    for (const Room& room : m_rooms) {
        std::cout << std::left << std::setw(6) << room.getId()
                  << std::setw(12) << room.getNumber()
                  << std::setw(10) << room.getGenderString()
                  << std::setw(18) << room.getCapacity();

        if (room.isFull()) {
            std::cout << RED << std::setw(12) << room.getOccupied() << RESET;
        } else if (room.getOccupied() > 0) {
            std::cout << YELLOW << std::setw(12) << room.getOccupied() << RESET;
        } else {
            std::cout << std::setw(12) << room.getOccupied();
        }

        std::cout << GREEN << std::setw(12) << room.getAvailablePlaces() << RESET << std::endl;
    }

    printSeparator('-', 120);
    std::cout << BOLD << "Всего комнат: " << m_rooms.size() << RESET << std::endl;

    waitForEnter();
}

void CLIManager::showStatistics()
{
    printHeader("СТАТИСТИКА РАСПРЕДЕЛЕНИЯ");

    if (m_students.empty() && m_rooms.empty()) {
        printWarning("Нет данных для отображения статистики.");
        waitForEnter();
        return;
    }

    int totalStudents = m_students.size();
    int assignedStudents = 0;
    int priorityStudents = 0;
    int priorityAssigned = 0;

    for (const Student& student : m_students) {
        if (student.getAssignedRoomId() > 0) {
            assignedStudents++;
            if (student.hasPriority()) {
                priorityAssigned++;
            }
        }
        if (student.hasPriority()) {
            priorityStudents++;
        }
    }

    int totalRooms = m_rooms.size();
    int occupiedRooms = 0;
    int totalPlaces = 0;
    int occupiedPlaces = 0;

    for (const Room& room : m_rooms) {
        totalPlaces += room.getCapacity();
        occupiedPlaces += room.getOccupied();
        if (room.getOccupied() > 0) {
            occupiedRooms++;
        }
    }

    std::cout << BOLD << CYAN << "  СТУДЕНТЫ:" << RESET << std::endl;
    printSeparator('-', 120);
    std::cout << "    Всего студентов: " << YELLOW << totalStudents << RESET << std::endl;
    std::cout << "    Распределено: " << GREEN << assignedStudents << RESET << std::endl;
    std::cout << "    Не распределено: " << RED << (totalStudents - assignedStudents) << RESET << std::endl;
    std::cout << "    Льготников всего: " << YELLOW << priorityStudents << RESET << std::endl;
    std::cout << "    Льготников распределено: " << GREEN << priorityAssigned << RESET << std::endl;

    std::cout << std::endl;
    std::cout << BOLD << CYAN << "  КОМНАТЫ:" << RESET << std::endl;
    printSeparator('-', 120);
    std::cout << "    Всего комнат: " << YELLOW << totalRooms << RESET << std::endl;
    std::cout << "    Занято комнат: " << GREEN << occupiedRooms << RESET << std::endl;
    std::cout << "    Всего мест: " << YELLOW << totalPlaces << RESET << std::endl;
    std::cout << "    Занято мест: " << GREEN << occupiedPlaces << RESET << std::endl;
    std::cout << "    Свободно мест: " << CYAN << (totalPlaces - occupiedPlaces) << RESET << std::endl;

    printSeparator('=', 120);

    waitForEnter();
}

void CLIManager::saveResults()
{
    printHeader("СОХРАНЕНИЕ ОТЧЕТА");

    if (m_students.empty() || m_rooms.empty()) {
        printError("Нет данных для сохранения!");
        waitForEnter();
        return;
    }

    std::cout << CYAN << "Введите имя файла для сохранения отчета: " << RESET;
    std::string filename;
    std::getline(std::cin, filename);

    if (filename.empty()) {
        filename = "report.txt";
    }

    std::string error;
    bool success = CSVManager::saveDistributionReport(filename, m_students, m_rooms, error);

    if (success) {
        printSuccess("Отчет успешно сохранен: " + filename);
    } else {
        printError(error);
    }

    waitForEnter();
}

void CLIManager::clearDistribution()
{
    printHeader("ОЧИСТКА РАСПРЕДЕЛЕНИЯ");

    if (m_students.empty() && m_rooms.empty()) {
        printWarning("Нет данных для очистки.");
        waitForEnter();
        return;
    }

    for (Room& room : m_rooms) {
        room.clear();
    }

    for (Student& student : m_students) {
        student.setAssignedRoomId(0);
    }

    printSuccess("Распределение очищено!");
    waitForEnter();
}
