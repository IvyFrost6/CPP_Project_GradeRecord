#include "Student.h"

#include <stdexcept>

namespace {
std::string trimName(const std::string& value) {
    const std::size_t first = value.find_first_not_of(' ');
    if (first == std::string::npos) return "";
    return value.substr(first, value.find_last_not_of(' ') - first + 1);
}
}

Student::Student(const std::string& id, const std::string& title)
    : studentId(id), name(trimName(title)) {
    if (!isValidId(id) || !isValidName(title)) {
        throw std::invalid_argument("Invalid student data");
    }
}

const std::string& Student::getId() const { return studentId; }
const std::string& Student::getName() const { return name; }

bool Student::isValidId(const std::string& id) {
    if (id.empty()) return false;
    for (char ch : id) {
        if (!(ch >= 'A' && ch <= 'Z') && !(ch >= 'a' && ch <= 'z') &&
            !(ch >= '0' && ch <= '9') && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool Student::isValidName(const std::string& value) {
    for (unsigned char ch : value) {
        if (ch < 32 || ch == 127 || ch == '|') return false;
    }
    return value.find_first_not_of(' ') != std::string::npos;
}

bool Student::updateName(const std::string& newName) {
    if (!isValidName(newName)) return false;
    name = trimName(newName);
    return true;
}
