#ifndef GRADE_RECORDS_GRADERECORD_H
#define GRADE_RECORDS_GRADERECORD_H

#include <string>

class Course;

class GradeRecord {
private:
    std::string studentId;
    std::string courseId;
    double homeworkScore;
    double midtermScore;
    double finalScore;
public:
    GradeRecord(const std::string& studentId,
                const std::string& courseId,
                double homeworkScore, double midtermScore,
                double finalScore);
    const std::string& getStudentId() const;
    const std::string& getCourseId() const;
    double getHomeworkScore() const;
    double getMidtermScore() const;
    double getFinalScore() const;
    bool updateScores(double homework, double midterm,
                      double finalExam);
    double calculateGrade(const Course& course) const;
    static bool isValidScore(double score);
    static bool areValidScores(double homework, double midterm,
                               double finalExam);
};

#endif
