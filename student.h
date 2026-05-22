#ifndef STUDENT_H
#define STUDENT_H

#include <string>
#include <ctime>

enum class Gender {
    Male,
    Female
};

enum class PriorityLevel {
    None = 0,           // Обычный студент
    Orphan = 1,         // Потерявшие кормильца
    SVO = 2,            // Дети участников СВО
    Disability = 3,     // Инвалиды
    LargeFamily = 4     // Из многодетных семей
};

struct Date {
    int year;
    int month;
    int day;

    Date() : year(2000), month(1), day(1) {}
    Date(int y, int m, int d) : year(y), month(m), day(d) {}

    std::string toString() const;
    static Date fromString(const std::string& str);
};

class Student
{
public:
    Student();
    Student(int id, const std::string& fullName, Gender gender,
            PriorityLevel priority, const std::string& group,
            const Date& birthDate);

    int getId() const { return m_id; }
    std::string getFullName() const { return m_fullName; }
    Gender getGender() const { return m_gender; }
    PriorityLevel getPriority() const { return m_priority; }
    std::string getGroup() const { return m_group; }
    Date getBirthDate() const { return m_birthDate; }
    int getAssignedRoomId() const { return m_assignedRoomId; }

    void setAssignedRoomId(int roomId) { m_assignedRoomId = roomId; }

    std::string getGenderString() const;
    std::string getPriorityString() const;

    bool hasPriority() const { return m_priority != PriorityLevel::None; }
    int getPriorityValue() const { return static_cast<int>(m_priority); }

private:
    int m_id;
    std::string m_fullName;
    Gender m_gender;
    PriorityLevel m_priority;
    std::string m_group;
    Date m_birthDate;
    int m_assignedRoomId;
};

#endif // STUDENT_H
