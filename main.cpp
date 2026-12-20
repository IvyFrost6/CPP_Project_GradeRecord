#include "GradeManager.h"
#include "Menu.h"
#include <string>
using namespace std;

int main()
{
    GradeManager manager;

    const string dataDirectory = "data";

    Menu::run(manager, dataDirectory);

    return 0;
}