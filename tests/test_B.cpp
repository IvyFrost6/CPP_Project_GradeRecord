#include "Course.h"
#include "GradeRecord.h"

#include <cassert>
#include <cmath>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

#ifdef NDEBUG
#error GradeRecord tests require assertions. Remove NDEBUG.
#endif

namespace {
const double invalidScores[] = {
    -0.01, 100.01, std::numeric_limits<double>::quiet_NaN(),
    std::numeric_limits<double>::infinity(),
    -std::numeric_limits<double>::infinity()
};

bool nearScore(double actual, double expected) {
    return std::abs(actual - expected) <= 1e-6;
}

void checkRecord(const GradeRecord& record, double homework,
                 double midterm, double finalExam) {
    assert(record.getStudentId() == "S001");
    assert(record.getCourseId() == "CS101");
    assert(nearScore(record.getHomeworkScore(), homework));
    assert(nearScore(record.getMidtermScore(), midterm));
    assert(nearScore(record.getFinalScore(), finalExam));
}

void expectInvalidRecord(const std::string& studentId, const std::string& courseId,
                         double homework, double midterm, double finalExam) {
    bool rejected = false;
    try {
        GradeRecord record(studentId, courseId, homework, midterm, finalExam);
    } catch (const std::invalid_argument&) {
        rejected = true;
    }
    assert(rejected);
}

void testConstruction() {
    const GradeRecord record("S001", "CS101", 90, 80, 95);
    checkRecord(record, 90, 80, 95);
    expectInvalidRecord("", "CS101", 90, 80, 95);
    expectInvalidRecord("S 001", "CS101", 90, 80, 95);
    expectInvalidRecord("S001", "", 90, 80, 95);
    expectInvalidRecord("S001", "CS|101", 90, 80, 95);
    for (double invalid : invalidScores) {
        expectInvalidRecord("S001", "CS101", invalid, 80, 95);
        expectInvalidRecord("S001", "CS101", 90, invalid, 95);
        expectInvalidRecord("S001", "CS101", 90, 80, invalid);
    }
}

void testBoundary(double score) {
    assert(GradeRecord::isValidScore(score));
    assert(GradeRecord::areValidScores(score, score, score));
}

void testInvalidScores() {
    for (double invalid : invalidScores) {
        assert(!GradeRecord::isValidScore(invalid));
        assert(!GradeRecord::areValidScores(invalid, 80, 95));
        assert(!GradeRecord::areValidScores(90, invalid, 95));
        assert(!GradeRecord::areValidScores(90, 80, invalid));
    }
}

void testUpdate() {
    GradeRecord record("S001", "CS101", 90, 80, 95);
    const bool updated = record.updateScores(0, 86.25, 100);
    assert(updated);
    checkRecord(record, 0, 86.25, 100);
    const bool repeated = record.updateScores(0, 86.25, 100);
    assert(repeated);
    checkRecord(record, 0, 86.25, 100);
}

void testRejectedUpdate() {
    for (double invalid : invalidScores) {
        for (int position = 0; position < 3; ++position) {
            GradeRecord record("S001", "CS101", 90, 80, 95);
            double scores[] = {10, 20, 30};
            scores[position] = invalid;
            const bool updated = record.updateScores(scores[0], scores[1], scores[2]);
            assert(!updated);
            checkRecord(record, 90, 80, 95);
        }
    }
}

void testOverall() {
    const Course course("CS101", "C++ Programming", 3, 0.2, 0.3, 0.5);
    const GradeRecord record("S001", "CS101", 90, 80, 95);
    const GradeRecord fractional("S001", "CS101", 90.125, 80, 95);
    assert(nearScore(record.calculateGrade(course), 89.50));
    assert(nearScore(fractional.calculateGrade(course), 89.525));
}

void testWeightChange() {
    Course course("CS101", "C++ Programming", 3, 0.2, 0.3, 0.5);
    const GradeRecord record("S001", "CS101", 90, 80, 95);
    assert(nearScore(record.calculateGrade(course), 89.50));
    const bool updated = course.updateWeights(0.3, 0.3, 0.4);
    assert(updated);
    assert(nearScore(record.calculateGrade(course), 89.00));
    checkRecord(record, 90, 80, 95);
}

void testWrongCourse() {
    const Course other("MA101", "Discrete Mathematics", 4, 0.1, 0.4, 0.5);
    const GradeRecord record("S001", "CS101", 90, 80, 95);
    bool rejected = false;
    try {
        record.calculateGrade(other);
    } catch (const std::invalid_argument&) {
        rejected = true;
    }
    assert(rejected);
    checkRecord(record, 90, 80, 95);
}
} // namespace

int main() {
    testConstruction();
    std::cout << "TB01 PASS" << std::endl;
    testBoundary(0);
    std::cout << "TB02 PASS" << std::endl;
    testBoundary(100);
    std::cout << "TB03 PASS" << std::endl;
    testInvalidScores();
    std::cout << "TB04 PASS" << std::endl;
    testUpdate();
    std::cout << "TB05 PASS" << std::endl;
    testRejectedUpdate();
    std::cout << "TB06 PASS" << std::endl;
    testOverall();
    std::cout << "TB07 PASS" << std::endl;
    testWeightChange();
    std::cout << "TB08 PASS" << std::endl;
    testWrongCourse();
    std::cout << "TB09 PASS" << std::endl;
    return 0;
}
