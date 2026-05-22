#ifndef CLIMANAGER_H
#define CLIMANAGER_H

#include <string>
#include <vector>
#include "student.h"
#include "room.h"
#include "distributor.h"

class CLIManager
{
public:
    CLIManager();
    void run();

private:
    std::vector<Student> m_students;
    std::vector<Room> m_rooms;
    Distributor m_distributor;

    void showMainMenu();
    void loadStudentsFromFile();
    void loadRoomsFromFile();
    void performDistribution();
    void showStudents();
    void showRooms();
    void showStatistics();
    void saveResults();
    void clearDistribution();

    void printHeader(const std::string& title);
    void printSeparator(char ch = '=', int length = 80);
    void printSuccess(const std::string& message);
    void printError(const std::string& message);
    void printInfo(const std::string& message);
    void printWarning(const std::string& message);
    void waitForEnter();
    void clearScreen();

    // ANSI color codes
    static const std::string RESET;
    static const std::string BOLD;
    static const std::string RED;
    static const std::string GREEN;
    static const std::string YELLOW;
    static const std::string BLUE;
    static const std::string MAGENTA;
    static const std::string CYAN;
    static const std::string WHITE;
    static const std::string BG_RED;
    static const std::string BG_GREEN;
    static const std::string BG_YELLOW;
};

#endif // CLIMANAGER_H
