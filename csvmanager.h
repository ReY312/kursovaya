#ifndef CSVMANAGER_H
#define CSVMANAGER_H

#include <string>
#include <vector>
#include "student.h"
#include "room.h"

class CSVManager
{
public:
    CSVManager();

    static std::vector<Student> loadStudents(const std::string& filename, std::string& error);
    static std::vector<Room> loadRooms(const std::string& filename, std::string& error);

    static bool saveStudents(const std::string& filename, const std::vector<Student>& students, std::string& error);
    static bool saveRooms(const std::string& filename, const std::vector<Room>& rooms, std::string& error);

    static bool saveDistributionReport(const std::string& filename,
                                      const std::vector<Student>& students,
                                      const std::vector<Room>& rooms,
                                      std::string& error);

private:
    static Gender parseGender(const std::string& str);
    static PriorityLevel parsePriority(const std::string& str);
    static std::string escapeCSV(const std::string& str);
    static std::string trim(const std::string& str);
    static std::vector<std::string> split(const std::string& str, char delimiter);
};

#endif // CSVMANAGER_H
