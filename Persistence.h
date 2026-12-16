#ifndef GRADE_RECORDS_PERSISTENCE_H
#define GRADE_RECORDS_PERSISTENCE_H

#include <string>

class GradeManager;

namespace Persistence {
    bool saveData(const GradeManager& manager,
                  const std::string& directory);
    bool loadData(GradeManager& manager,
                  const std::string& directory);
}

#endif
