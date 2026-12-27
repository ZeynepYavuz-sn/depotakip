#ifdef _WIN32
#include <windows.h>
#endif

#include <iostream>

int menuSecimiOku() {
    int secim = -1;
    while (!(std::cin >> secim)) {
        if (std::cin.eof()) {
            return 0;
        }
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        std::cout << "Lütfen bir sayı girin: ";
    }
    std::cin.ignore(10000, '\n');
    return secim;
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    std::cout << "Depo Takip Programı başlıyor.\n";
    std::cout << "Seçiminiz: ";
    int secim = menuSecimiOku();
    std::cout << "Girdiğiniz sayı: " << secim << '\n';
    return 0;
}
