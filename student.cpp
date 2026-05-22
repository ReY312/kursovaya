#include "student.h"
#include <sstream>
#include <iomanip>

std::string Date::toString() const {
    std::ostringstream oss;
    oss << std::setfill('0') << std::setw(2) << day << "."
        << std::setw(2) << month << "."
        << year;
    return oss.str();
}

Date Date::fromString(const std::string& str) {
    Date date;
    char delim;
    std::istringstream iss(str);

    if (str.find('-') != std::string::npos) {
        iss >> date.year >> delim >> date.month >> delim >> date.day;
    } else {
        iss >> date.day >> delim >> date.month >> delim >> date.year;
    }

    if (date.month < 1 || date.month > 12) {
        date.month = 1;
    }
    if (date.day < 1 || date.day > 31) {
        date.day = 1;
    }
    if (date.year < 1900 || date.year > 2100) {
        date.year = 2000;
    }

    return date;
}

Student::Student()
    : m_id(0), m_gender(Gender::Male), m_priority(PriorityLevel::None), m_assignedRoomId(0)
{
}

Student::Student(int id, const std::string& fullName, Gender gender,
                 PriorityLevel priority, const std::string& group,
                 const Date& birthDate)
    : m_id(id), m_fullName(fullName), m_gender(gender),
      m_priority(priority), m_group(group), m_birthDate(birthDate),
      m_assignedRoomId(0)
{
}

std::string Student::getGenderString() const
{
    return m_gender == Gender::Male ? "М" : "Ж";
}

std::string Student::getPriorityString() const
{
    switch (m_priority) {
    case PriorityLevel::SVO:
        return "Дети участников СВО";
    case PriorityLevel::Orphan:
        return "Потерявшие кормильца";
    case PriorityLevel::Disability:
        return "Инвалиды";
    case PriorityLevel::LargeFamily:
        return "Многодетная семья";
    default:
        return "Нет";
    }
}
