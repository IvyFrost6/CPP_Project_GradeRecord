#include "Student.h"
#include "Course.h"

#include <cassert>
#include <cmath>
#include <iostream>
#include <limits>
#include <stdexcept>

#ifdef NDEBUG
#error "Member A tests require assertions"
#endif

namespace {
const double nanValue = std::numeric_limits<double>::quiet_NaN();
const double infinity = std::numeric_limits<double>::infinity();
const std::string badIds[] = {"", "A B", " A", "X@", "A|B", "\xC3\xA9"};
const std::string badNames[] = {"", "   ", "A|B", "A\nB", "\rAlice", "Bob\t",
                                "\x7f", std::string("A\0B", 3)};

void expectBadStudent(const std::string& id, const std::string& name) {
    try {
        Student student(id, name);
        assert(false && "Invalid student accepted");
    } catch (const std::invalid_argument&) {}
}

void expectBadCourse(const std::string& id, const std::string& name, double credits,
                     double h, double m, double f) {
    try {
        Course course(id, name, credits, h, m, f);
        assert(false && "Invalid course accepted");
    } catch (const std::invalid_argument&) {}
}

void checkCourse(const Course& c, const std::string& name, double credits,
                 double h, double m, double f) {
    assert(c.getId() == "01_C-x" && c.getName() == name);
    assert(c.getCredits() == credits);
    assert(std::abs(c.getHomeworkWeight() - h) < 1e-12);
    assert(std::abs(c.getMidtermWeight() - m) < 1e-12);
    assert(std::abs(c.getFinalWeight() - f) < 1e-12);
}

const double badWeights[][3] = {
    {0.4, 0.4, 0.5}, {0, 0, 0}, {0.2, 0.3, 0.500002}, {0.2, 0.3, 0.499998},
    {-0.1, 0.6, 0.5}, {0.6, -0.1, 0.5}, {0.5, 0.6, -0.1},
    {1.0000005, 0, 0}, {0, 1.0000005, 0}, {0, 0, 1.0000005},
    {nanValue, 0.3, 0.7}, {0.3, nanValue, 0.7}, {0.3, 0.7, nanValue},
    {infinity, 0, 0}, {0, infinity, 0}, {0, 0, infinity}
};

void TA01() {
    const Student s("001", "  Alice Smith  ");
    assert(s.getId() == "001" && s.getName() == "Alice Smith");
    const Student other("A_b-9", "Bob");
    assert(other.getId() == "A_b-9");
}

void TA02() {
    for (const auto& id : badIds) {
        assert(!Student::isValidId(id));
        expectBadStudent(id, "Alice");
    }
    for (const auto& name : badNames) {
        assert(!Student::isValidName(name));
        expectBadStudent("001", name);
    }
}

void TA03() {
    Student s("001", "Alice");
    bool ok = s.updateName("  Alice Brown ");
    assert(ok && s.getId() == "001" && s.getName() == "Alice Brown");
}

void TA04() {
    Student s("001", "Alice");
    for (const auto& name : badNames) {
        bool ok = s.updateName(name);
        assert(!ok && s.getId() == "001" && s.getName() == "Alice");
    }
}

void TA05() {
    Course c("01_C-x", "  C++ Programming ", 3, 0.2, 0.3, 0.5);
    checkCourse(c, "C++ Programming", 3, 0.2, 0.3, 0.5);
    bool ok = c.updateName(" Modern C++ ");
    assert(ok);
    checkCourse(c, "Modern C++", 3, 0.2, 0.3, 0.5);
}

void TA06() {
    Course c("01_C-x", "Math", 3, 0.2, 0.3, 0.5);
    for (const auto& id : badIds) {
        assert(!Course::isValidId(id));
        expectBadCourse(id, "Math", 3, 0.2, 0.3, 0.5);
    }
    for (const auto& name : badNames) {
        assert(!Course::isValidName(name));
        expectBadCourse("01_C-x", name, 3, 0.2, 0.3, 0.5);
        bool ok = c.updateName(name);
        assert(!ok);
        checkCourse(c, "Math", 3, 0.2, 0.3, 0.5);
    }
    const double badCredits[] = {0, -1, nanValue, infinity, -infinity};
    for (double value : badCredits) {
        assert(!Course::isValidCredits(value));
        expectBadCourse("01_C-x", "Math", value, 0.2, 0.3, 0.5);
        bool ok = c.updateCredits(value);
        assert(!ok);
        checkCourse(c, "Math", 3, 0.2, 0.3, 0.5);
    }
    for (const auto& w : badWeights) {
        expectBadCourse("01_C-x", "Math", 3, w[0], w[1], w[2]);
    }
}

void TA07() {
    Course c("01_C-x", "Math", 3, 0.2, 0.3, 0.5);
    const double validCredits[] = {4, 0.5};
    for (double value : validCredits) {
        bool ok = c.updateCredits(value);
        assert(ok);
        checkCourse(c, "Math", value, 0.2, 0.3, 0.5);
    }
}

void TA08() {
    Course c("01_C-x", "Math", 3, 0.2, 0.3, 0.5);
    const double weights[][3] = {{0.3, 0.3, 0.4}, {0, 0, 1}, {1, 0, 0}, {0, 1, 0},
                                 {0.2, 0.3, 0.5000005}, {0.2, 0.3, 0.4999995}};
    for (const auto& w : weights) {
        bool ok = c.updateWeights(w[0], w[1], w[2]);
        assert(ok);
        checkCourse(c, "Math", 3, w[0], w[1], w[2]);
    }
}

void TA09() {
    Course c("01_C-x", "Math", 3, 0.2, 0.3, 0.5);
    for (const auto& w : badWeights) {
        assert(!Course::areValidWeights(w[0], w[1], w[2]));
        bool ok = c.updateWeights(w[0], w[1], w[2]);
        assert(!ok);
        checkCourse(c, "Math", 3, 0.2, 0.3, 0.5);
    }
}
}

int main() {
    TA01(); std::cout << "TA01 PASS" << std::endl;
    TA02(); std::cout << "TA02 PASS" << std::endl;
    TA03(); std::cout << "TA03 PASS" << std::endl;
    TA04(); std::cout << "TA04 PASS" << std::endl;
    TA05(); std::cout << "TA05 PASS" << std::endl;
    TA06(); std::cout << "TA06 PASS" << std::endl;
    TA07(); std::cout << "TA07 PASS" << std::endl;
    TA08(); std::cout << "TA08 PASS" << std::endl;
    TA09(); std::cout << "TA09 PASS" << std::endl;
    return 0;
}
