#ifndef ROOM_H
#define ROOM_H

#include <string>
#include <vector>
#include "student.h"

class Room
{
public:
    Room();
    Room(int id, const std::string& number, Gender gender, int capacity);

    int getId() const { return m_id; }
    std::string getNumber() const { return m_number; }
    Gender getGender() const { return m_gender; }
    int getCapacity() const { return m_capacity; }
    int getOccupied() const { return m_occupiedPlaces; }
    int getAvailablePlaces() const { return m_capacity - m_occupiedPlaces; }

    bool isFull() const { return m_occupiedPlaces >= m_capacity; }
    bool canAccommodate(const Student& student) const;

    void addStudent(int studentId);
    void removeStudent(int studentId);
    void clear();

    std::string getGenderString() const;
    std::vector<int> getStudentIds() const { return m_studentIds; }

private:
    int m_id;
    std::string m_number;
    Gender m_gender;
    int m_capacity;
    int m_occupiedPlaces;
    std::vector<int> m_studentIds;
};

#endif // ROOM_H
