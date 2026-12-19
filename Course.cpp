#include "Course.h"

#include <cmath>
#include <stdexcept>

namespace {
std::string trimName(const std::string& value) {
    const std::size_t first = value.find_first_not_of(' ');
    if (first == std::string::npos) return "";
    return value.substr(first, value.find_last_not_of(' ') - first + 1);
}
}

Course::Course(const std::string& id, const std::string& title,
               double credits, double homework, double midterm, double finalExam)
    : courseId(id), courseName(trimName(title)), credits(credits),
      homeworkWeight(homework), midtermWeight(midterm), finalWeight(finalExam) {
    if (!isValidId(id) || !isValidName(title) || !isValidCredits(credits) ||
        !areValidWeights(homework, midterm, finalExam)) {
        throw std::invalid_argument("Invalid course data");
    }
}

const std::string& Course::getId() const { return courseId; }
const std::string& Course::getName() const { return courseName; }
double Course::getCredits() const { return credits; }
double Course::getHomeworkWeight() const { return homeworkWeight; }
double Course::getMidtermWeight() const { return midtermWeight; }
double Course::getFinalWeight() const { return finalWeight; }

bool Course::isValidId(const std::string& id) {
    if (id.empty()) return false;
    for (char ch : id) {
        if (!(ch >= 'A' && ch <= 'Z') && !(ch >= 'a' && ch <= 'z') &&
            !(ch >= '0' && ch <= '9') && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool Course::isValidName(const std::string& value) {
    for (unsigned char ch : value) {
        if (ch < 32 || ch == 127 || ch == '|') return false;
    }
    return value.find_first_not_of(' ') != std::string::npos;
}

bool Course::updateName(const std::string& newName) {
    if (!isValidName(newName)) return false;
    courseName = trimName(newName);
    return true;
}

bool Course::isValidCredits(double value) {
    return std::isfinite(value) && value > 0.0;
}

bool Course::updateCredits(double newCredits) {
    if (!isValidCredits(newCredits)) return false;
    credits = newCredits;
    return true;
}

bool Course::areValidWeights(double homework, double midterm, double finalExam) {
    return std::isfinite(homework) && std::isfinite(midterm) && std::isfinite(finalExam) &&
           homework >= 0 && homework <= 1 && midterm >= 0 && midterm <= 1 &&
           finalExam >= 0 && finalExam <= 1 &&
           std::abs(homework + midterm + finalExam - 1.0) <= 1e-6;
}

bool Course::updateWeights(double homework, double midterm, double finalExam) {
    if (!areValidWeights(homework, midterm, finalExam)) return false;
    homeworkWeight = homework;
    midtermWeight = midterm;
    finalWeight = finalExam;
    return true;
}
