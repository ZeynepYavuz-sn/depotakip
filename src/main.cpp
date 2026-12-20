#ifdef _WIN32
#include <windows.h>
#endif


#include <iostream>

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    std::cout << "Depo Takip Programı başlıyor.\n";
    return 0;
}