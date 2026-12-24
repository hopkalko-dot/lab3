#include "program.h"
#ifdef _WIN32
#include <windows.h>
#endif

int main(int argc, char **argv)
{
#ifdef _WIN32
    UINT old_page = GetConsoleOutputCP();
    SetConsoleOutputCP(CP_UTF8);
#endif

    int result = run(argc, argv);

#ifdef _WIN32
    if (old_page != 0) {
        SetConsoleOutputCP(old_page);
    }
#endif
    return result;
}
