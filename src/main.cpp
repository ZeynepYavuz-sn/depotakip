#ifdef _WIN32
#include <windows.h>
#endif

#include <iostream>

#include "depo.hpp"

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

void menuYazdir() {
    std::cout << "\n====== DepoTakip ======\n";
    std::cout << "1) Ürün ekle  2) Listele  3) Stok giriş  4) Stok çıkış\n";
    std::cout << "5) Son hareketi geri al  6) Sipariş ver  7) Sipariş teslim al\n";
    std::cout << "8) Raporlar  9) Örnek veri yükle  0) Çıkış\n";
    std::cout << "Seçiminiz: ";
}

void yerTutucu() {
    std::cout << "Bu özellik henüz hazır değil.\n";
}

void urunleriListele(const depo::Depo& market) {
    if (market.urunler().empty()) {
        std::cout << "Depo boş.\n";
        return;
    }
    for (const auto& u : market.urunler()) {
        std::cout << "[" << u->kategori() << "] " << u->barkod() << " " << u->ad()
                  << " " << u->birimFiyat() << " stok " << u->stok() << '\n';
    }
}

void secimiIsle(int secim, depo::Depo& market) {
    switch (secim) {
    case 0:
        break;
    case 2:
        urunleriListele(market);
        break;
    case 1: case 3: case 4: case 5:
    case 6: case 7: case 8:
        yerTutucu();
        break;
    case 9:
        market.ornekVeriEkle();
        std::cout << "Örnek veri yüklendi.\n";
        break;
    default:
        std::cout << "Geçersiz seçim. 0-9 arası bir sayı girin.\n";
        break;
    }
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    depo::Depo market;
    int secim = -1;
    while (secim != 0) {
        menuYazdir();
        secim = menuSecimiOku();
        secimiIsle(secim, market);
    }
    std::cout << "Programdan çıkılıyor.\n";
    return 0;
}