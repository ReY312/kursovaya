#include "csvmanager.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <ctime>
#include <set>

CSVManager::CSVManager()
{
}

std::string CSVManager::trim(const std::string& str)
{
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, last - first + 1);
}

std::vector<std::string> CSVManager::split(const std::string& str, char delimiter)
{
    std::vector<std::string> tokens;
    std::string token;
    bool inQuotes = false;

    for (size_t i = 0; i < str.length(); ++i) {
        char c = str[i];

        if (c == '"') {
            inQuotes = !inQuotes;
        } else if (c == delimiter && !inQuotes) {
            tokens.push_back(token);
            token.clear();
        } else {
            token += c;
        }
    }

    tokens.push_back(token);
    return tokens;
}

std::vector<Student> CSVManager::loadStudents(const std::string& filename, std::string& error)
{
    std::vector<Student> students;
    std::ifstream file(filename);

    if (!file.is_open()) {
        error = "Не удалось открыть файл: " + filename;
        return students;
    }

    std::string line;
    bool firstLine = true;
    int lineNumber = 0;
    std::string lastError;
    std::set<int> usedIds;

    while (std::getline(file, line)) {
        lineNumber++;

        if (firstLine) {
            if (line.length() >= 3 &&
                static_cast<unsigned char>(line[0]) == 0xEF &&
                static_cast<unsigned char>(line[1]) == 0xBB &&
                static_cast<unsigned char>(line[2]) == 0xBF) {
                line = line.substr(3);
            }
            firstLine = false;
            continue;
        }

        line = trim(line);
        if (line.empty()) continue;

        std::vector<std::string> fields = split(line, ',');
        if (fields.size() < 6) {
            lastError = "Ошибка в строке " + std::to_string(lineNumber) + ": недостаточно полей";
            continue;
        }

        try {
            int id = std::stoi(trim(fields[0]));

            if (usedIds.find(id) != usedIds.end()) {
                lastError = "Ошибка в строке " + std::to_string(lineNumber) + ": дублирующийся ID " + std::to_string(id);
                continue;
            }

            std::string fullName = trim(fields[1]);
            Gender gender = parseGender(trim(fields[2]));
            PriorityLevel priority = parsePriority(trim(fields[3]));
            std::string group = trim(fields[4]);
            Date birthDate = Date::fromString(trim(fields[5]));

            students.push_back(Student(id, fullName, gender, priority, group, birthDate));
            usedIds.insert(id);
        } catch (const std::exception& e) {
            lastError = "Ошибка в строке " + std::to_string(lineNumber) + ": " + e.what();
            continue;
        }
    }

    file.close();

    if (!lastError.empty() && students.empty()) {
        error = lastError;
    }

    return students;
}

std::vector<Room> CSVManager::loadRooms(const std::string& filename, std::string& error)
{
    std::vector<Room> rooms;
    std::ifstream file(filename);

    if (!file.is_open()) {
        error = "Не удалось открыть файл: " + filename;
        return rooms;
    }

    std::string line;
    bool firstLine = true;
    int lineNumber = 0;
    std::string lastError;
    std::set<int> usedIds;

    while (std::getline(file, line)) {
        lineNumber++;

        if (firstLine) {
            if (line.length() >= 3 &&
                static_cast<unsigned char>(line[0]) == 0xEF &&
                static_cast<unsigned char>(line[1]) == 0xBB &&
                static_cast<unsigned char>(line[2]) == 0xBF) {
                line = line.substr(3);
            }
            firstLine = false;
            continue;
        }

        line = trim(line);
        if (line.empty()) continue;

        std::vector<std::string> fields = split(line, ',');
        if (fields.size() < 4) {
            lastError = "Ошибка в строке " + std::to_string(lineNumber) + ": недостаточно полей";
            continue;
        }

        try {
            int id = std::stoi(trim(fields[0]));

            if (usedIds.find(id) != usedIds.end()) {
                lastError = "Ошибка в строке " + std::to_string(lineNumber) + ": дублирующийся ID " + std::to_string(id);
                continue;
            }

            std::string number = trim(fields[1]);
            Gender gender = parseGender(trim(fields[2]));
            int capacity = std::stoi(trim(fields[3]));

            if (capacity <= 0) {
                lastError = "Ошибка в строке " + std::to_string(lineNumber) + ": вместимость должна быть больше 0";
                continue;
            }

            rooms.push_back(Room(id, number, gender, capacity));
            usedIds.insert(id);
        } catch (const std::exception& e) {
            lastError = "Ошибка в строке " + std::to_string(lineNumber) + ": " + e.what();
            continue;
        }
    }

    file.close();

    if (!lastError.empty() && rooms.empty()) {
        error = lastError;
    }

    return rooms;
}

bool CSVManager::saveStudents(const std::string& filename, const std::vector<Student>& students, std::string& error)
{
    std::ofstream file(filename);

    if (!file.is_open()) {
        error = "Не удалось создать файл: " + filename;
        return false;
    }

    file << "ID,ФИО,Пол,Льгота,Группа,Дата рождения,Комната\n";

    for (const Student& student : students) {
        file << student.getId() << ","
             << escapeCSV(student.getFullName()) << ","
             << student.getGenderString() << ","
             << escapeCSV(student.getPriorityString()) << ","
             << student.getGroup() << ","
             << student.getBirthDate().toString() << ","
             << (student.getAssignedRoomId() > 0 ? std::to_string(student.getAssignedRoomId()) : "") << "\n";
    }

    file.close();
    return true;
}

bool CSVManager::saveRooms(const std::string& filename, const std::vector<Room>& rooms, std::string& error)
{
    std::ofstream file(filename);

    if (!file.is_open()) {
        error = "Не удалось создать файл: " + filename;
        return false;
    }

    file << "ID,Номер,Пол,Вместимость\n";

    for (const Room& room : rooms) {
        file << room.getId() << ","
             << room.getNumber() << ","
             << room.getGenderString() << ","
             << room.getCapacity() << "\n";
    }

    file.close();
    return true;
}

bool CSVManager::saveDistributionReport(const std::string& filename,
                                       const std::vector<Student>& students,
                                       const std::vector<Room>& rooms,
                                       std::string& error)
{
    std::ofstream file(filename);

    if (!file.is_open()) {
        error = "Не удалось создать файл: " + filename;
        return false;
    }

    file << "ОТЧЕТ О РАСПРЕДЕЛЕНИИ СТУДЕНТОВ В ОБЩЕЖИТИИ\n";

    time_t now = time(0);
    tm ltm_buf;
#ifdef _WIN32
    localtime_s(&ltm_buf, &now);
#else
    localtime_r(&now, &ltm_buf);
#endif
    file << "Дата: " << ltm_buf.tm_mday << "."
         << (1 + ltm_buf.tm_mon) << "."
         << (1900 + ltm_buf.tm_year) << "\n\n";

    for (const Room& room : rooms) {
        file << "Комната " << room.getNumber()
             << " (Пол: " << room.getGenderString()
             << ", Вместимость: " << room.getCapacity()
             << ", Занято: " << room.getOccupied() << ")\n";

        std::vector<int> studentIds = room.getStudentIds();
        if (studentIds.empty()) {
            file << "  Пусто\n";
        } else {
            for (int studentId : studentIds) {
                for (const Student& student : students) {
                    if (student.getId() == studentId) {
                        file << "  - " << student.getFullName()
                             << " (Группа: " << student.getGroup();
                        if (student.hasPriority()) {
                            file << ", Льгота: " << student.getPriorityString();
                        }
                        file << ")\n";
                        break;
                    }
                }
            }
        }
        file << "\n";
    }

    int unassigned = 0;
    file << "НЕРАСПРЕДЕЛЕННЫЕ СТУДЕНТЫ:\n";
    for (const Student& student : students) {
        if (student.getAssignedRoomId() <= 0) {
            file << "  - " << student.getFullName()
                 << " (Пол: " << student.getGenderString()
                 << ", Группа: " << student.getGroup();
            if (student.hasPriority()) {
                file << ", Льгота: " << student.getPriorityString();
            }
            file << ")\n";
            unassigned++;
        }
    }

    if (unassigned == 0) {
        file << "  Все студенты распределены\n";
    }

    file.close();
    return true;
}

Gender CSVManager::parseGender(const std::string& str)
{
    std::string s = str;
    std::transform(s.begin(), s.end(), s.begin(), ::toupper);
    if (s == "М" || s == "M" || s == "MALE") {
        return Gender::Male;
    }
    return Gender::Female;
}

PriorityLevel CSVManager::parsePriority(const std::string& str)
{
    std::string s = str;
    std::transform(s.begin(), s.end(), s.begin(), ::tolower);

    if (s.find("сво") != std::string::npos || s.find("svo") != std::string::npos) {
        return PriorityLevel::SVO;
    } else if (s.find("сирот") != std::string::npos || s.find("кормил") != std::string::npos || s.find("orphan") != std::string::npos) {
        return PriorityLevel::Orphan;
    } else if (s.find("инвалид") != std::string::npos || s.find("disability") != std::string::npos) {
        return PriorityLevel::Disability;
    } else if (s.find("многодет") != std::string::npos || s.find("large") != std::string::npos) {
        return PriorityLevel::LargeFamily;
    }
    return PriorityLevel::None;
}

std::string CSVManager::escapeCSV(const std::string& str)
{
    if (str.find(',') != std::string::npos ||
        str.find('"') != std::string::npos ||
        str.find('\n') != std::string::npos) {
        std::string escaped = str;
        size_t pos = 0;
        while ((pos = escaped.find('"', pos)) != std::string::npos) {
            escaped.replace(pos, 1, "\"\"");
            pos += 2;
        }
        return "\"" + escaped + "\"";
    }
    return str;
}
