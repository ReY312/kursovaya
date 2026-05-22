#include "room.h"
#include <algorithm>

Room::Room()
    : m_id(0), m_gender(Gender::Male), m_capacity(0), m_occupiedPlaces(0)
{
}

Room::Room(int id, const std::string& number, Gender gender, int capacity)
    : m_id(id), m_number(number), m_gender(gender),
      m_capacity(capacity), m_occupiedPlaces(0)
{
}

bool Room::canAccommodate(const Student& student) const
{
    return !isFull() && m_gender == student.getGender();
}

void Room::addStudent(int studentId)
{
    if (!isFull()) {
        auto it = std::find(m_studentIds.begin(), m_studentIds.end(), studentId);
        if (it == m_studentIds.end()) {
            m_studentIds.push_back(studentId);
            m_occupiedPlaces++;
        }
    }
}

void Room::removeStudent(int studentId)
{
    auto it = std::find(m_studentIds.begin(), m_studentIds.end(), studentId);
    if (it != m_studentIds.end()) {
        m_studentIds.erase(it);
        m_occupiedPlaces--;
    }
}

void Room::clear()
{
    m_studentIds.clear();
    m_occupiedPlaces = 0;
}

std::string Room::getGenderString() const
{
    return m_gender == Gender::Male ? "М" : "Ж";
}
