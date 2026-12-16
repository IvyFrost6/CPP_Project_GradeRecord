#ifndef GRADE_RECORDS_COURSE_H
#define GRADE_RECORDS_COURSE_H

#include <string>

class Course {
private:
    std::string courseId;
    std::string courseName;
    double credits;
    double homeworkWeight;
    double midtermWeight;
    double finalWeight;
public:
    Course(const std::string& courseId,
           const std::string& courseName,
           double credits, double homeworkWeight,
           double midtermWeight, double finalWeight);
    const std::string& getId() const;
    const std::string& getName() const;
    double getCredits() const;
    double getHomeworkWeight() const;
    double getMidtermWeight() const;
    double getFinalWeight() const;
    bool updateName(const std::string& newName);
    bool updateCredits(double newCredits);
    bool updateWeights(double homework, double midterm,
                       double finalExam);
    static bool isValidId(const std::string& id);
    static bool isValidName(const std::string& name);
    static bool isValidCredits(double credits);
    static bool areValidWeights(double homework, double midterm,
                                double finalExam);
};

#endif
