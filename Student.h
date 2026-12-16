#ifndef GRADE_RECORDS_STUDENT_H
#define GRADE_RECORDS_STUDENT_H

#include <string>

class Student {
private:
    std::string studentId;
    std::string name;
public:
    Student(const std::string& studentId,
            const std::string& name);
    const std::string& getId() const;
    const std::string& getName() const;
    bool updateName(const std::string& newName);
    static bool isValidId(const std::string& id);
    static bool isValidName(const std::string& name);
};

#endif
