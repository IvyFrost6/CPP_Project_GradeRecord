#include "GradeRecord.h"
#include "Student.h"
#include "Course.h"

#include <cmath>
#include <stdexcept>

GradeRecord::GradeRecord(const std::string& studentId,
                         const std::string& courseId,
                         double homeworkScore, double midtermScore,
                         double finalScore)
    : studentId(studentId), courseId(courseId),
      homeworkScore(homeworkScore), midtermScore(midtermScore),
      finalScore(finalScore) {
    if (!Student::isValidId(studentId)) {
        throw std::invalid_argument("Invalid student ID");
    }
    if (!Course::isValidId(courseId)) {
        throw std::invalid_argument("Invalid course ID");
    }
    if (!areValidScores(homeworkScore, midtermScore, finalScore)) {
        throw std::invalid_argument("Scores must be finite and between 0 and 100");
    }
}

const std::string& GradeRecord::getStudentId() const {
    return studentId;
}

const std::string& GradeRecord::getCourseId() const {
    return courseId;
}

double GradeRecord::getHomeworkScore() const {
    return homeworkScore;
}

double GradeRecord::getMidtermScore() const {
    return midtermScore;
}

double GradeRecord::getFinalScore() const {
    return finalScore;
}

bool GradeRecord::updateScores(double homework, double midterm,
                               double finalExam) {
    if (!areValidScores(homework, midterm, finalExam)) {
        return false;
    }

    this->homeworkScore = homework;
    this->midtermScore = midterm;
    this->finalScore = finalExam;
    return true;
}

double GradeRecord::calculateGrade(const Course& course) const {
    if (course.getId() != this->courseId) {
        throw std::invalid_argument("Course ID does not match the grade record");
    }

    return this->homeworkScore * course.getHomeworkWeight()
         + this->midtermScore * course.getMidtermWeight()
         + this->finalScore * course.getFinalWeight();
}

bool GradeRecord::isValidScore(double score) {
    return std::isfinite(score) && score >= 0.0 && score <= 100.0;
}

bool GradeRecord::areValidScores(double homework, double midterm,
                                 double finalExam) {
    return isValidScore(homework)
        && isValidScore(midterm)
        && isValidScore(finalExam);
}
