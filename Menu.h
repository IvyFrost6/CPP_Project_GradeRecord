#ifndef GRADE_RECORDS_MENU_H
#define GRADE_RECORDS_MENU_H

#include <string>

class GradeManager;

namespace Menu {
    void run(GradeManager& manager,
             const std::string& dataDirectory);
}

#endif
