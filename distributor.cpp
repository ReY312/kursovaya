#include "distributor.h"
#include <algorithm>
#include <sstream>

Distributor::Distributor()
{
}

Distributor::DistributionResult Distributor::distribute(std::vector<Student>& students, std::vector<Room>& rooms)
{
    DistributionResult result;
    result.totalStudents = students.size();
    result.assignedStudents = 0;
    result.unassignedStudents = 0;
    result.priorityAssigned = 0;
    result.regularAssigned = 0;

    for (Room& room : rooms) {
        room.clear();
    }

    for (Student& student : students) {
        student.setAssignedRoomId(0);
    }

    sortStudentsByPriority(students);

    for (Student& student : students) {
        Room* room = findAvailableRoom(rooms, student);

        if (room != nullptr) {
            room->addStudent(student.getId());
            student.setAssignedRoomId(room->getId());
            result.assignedStudents++;

            if (student.hasPriority()) {
                result.priorityAssigned++;
            } else {
                result.regularAssigned++;
            }
        } else {
            result.unassignedStudents++;
        }
    }

    std::ostringstream oss;
    oss << "Распределено: " << result.assignedStudents << " из " << result.totalStudents << " студентов\n"
        << "Льготники: " << result.priorityAssigned << "\n"
        << "Обычные: " << result.regularAssigned << "\n"
        << "Не распределено: " << result.unassignedStudents;

    result.message = oss.str();

    return result;
}

void Distributor::sortStudentsByPriority(std::vector<Student>& students)
{
    std::sort(students.begin(), students.end(), [](const Student& a, const Student& b) {
        if (a.getPriorityValue() != b.getPriorityValue()) {
            return a.getPriorityValue() > b.getPriorityValue();
        }
        Date dateA = a.getBirthDate();
        Date dateB = b.getBirthDate();
        if (dateA.year != dateB.year) return dateA.year < dateB.year;
        if (dateA.month != dateB.month) return dateA.month < dateB.month;
        if (dateA.day != dateB.day) return dateA.day < dateB.day;
        return a.getId() < b.getId();
    });
}

Room* Distributor::findAvailableRoom(std::vector<Room>& rooms, const Student& student)
{
    for (Room& room : rooms) {
        if (room.canAccommodate(student)) {
            return &room;
        }
    }
    return nullptr;
}
