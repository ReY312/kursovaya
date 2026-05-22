#ifndef DISTRIBUTOR_H
#define DISTRIBUTOR_H

#include <vector>
#include <string>
#include "student.h"
#include "room.h"

class Distributor
{
public:
    Distributor();

    struct DistributionResult {
        int totalStudents;
        int assignedStudents;
        int unassignedStudents;
        int priorityAssigned;
        int regularAssigned;
        std::string message;
    };

    DistributionResult distribute(std::vector<Student>& students, std::vector<Room>& rooms);

private:
    void sortStudentsByPriority(std::vector<Student>& students);
    Room* findAvailableRoom(std::vector<Room>& rooms, const Student& student);
};

#endif // DISTRIBUTOR_H
