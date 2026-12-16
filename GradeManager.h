#ifndef GRADE_RECORDS_GRADEMANAGER_H
#define GRADE_RECORDS_GRADEMANAGER_H

#include <cstddef>
#include <string>
#include <vector>

#include "Course.h"
#include "GradeRecord.h"
#include "Student.h"

class GradeManager {
private:
    std::vector<Student> students;
    std::vector<Course> courses;
    std::vector<GradeRecord> records;
public:
    bool addStudent(const std::string& id,
                    const std::string& name);
    bool updateStudentName(const std::string& id,
                           const std::string& newName);
    bool deleteStudent(const std::string& id);
    const Student* findStudent(const std::string& id) const;
    std::size_t countStudentRecords(const std::string& id) const;

    bool addCourse(const std::string& id,
                   const std::string& name, double credits,
                   double homeworkWeight, double midtermWeight,
                   double finalWeight);
    bool updateCourseName(const std::string& id,
                          const std::string& newName);
    bool updateCourseCredits(const std::string& id,
                             double newCredits);
    bool updateCourseWeights(const std::string& id,
                             double homework, double midterm,
                             double finalExam);
    bool deleteCourse(const std::string& id);
    const Course* findCourse(const std::string& id) const;
    std::size_t countCourseRecords(const std::string& id) const;

    bool addGradeRecord(const std::string& studentId,
                        const std::string& courseId,
                        double homework, double midterm,
                        double finalExam);
    bool updateGradeRecord(const std::string& studentId,
                           const std::string& courseId,
                           double homework, double midterm,
                           double finalExam);
    bool deleteGradeRecord(const std::string& studentId,
                           const std::string& courseId);
    const GradeRecord* findGradeRecord(
        const std::string& studentId,
        const std::string& courseId) const;

    std::vector<GradeRecord> getRecordsByStudent(
        const std::string& studentId) const;
    std::vector<GradeRecord> getRecordsByCourse(
        const std::string& courseId) const;
    bool calculateStudentAverage(const std::string& studentId,
                                 double& result) const;
    bool calculateCourseAverage(const std::string& courseId,
                                double& result) const;
    const std::vector<Student>& getStudents() const;
    const std::vector<Course>& getCourses() const;
    const std::vector<GradeRecord>& getGradeRecords() const;
};

#endif
