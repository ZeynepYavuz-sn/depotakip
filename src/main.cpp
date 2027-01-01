#ifdef _WIN32
#include <windows.h>
#endif

#include <iostream>
#include <string>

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
void stokIslemi(depo::Depo& market, bool giris) {
    std::string barkod;
    std::cout << "Barkod: ";
    std::getline(std::cin, barkod);
    std::cout << "Miktar: ";
    int miktar = menuSecimiOku();
    bool tamam = giris ? market.stokGiris(barkod, miktar)
                       : market.stokCikis(barkod, miktar);
    std::cout << (tamam ? "İşlem yapıldı.\n"
                        : "İşlem yapılamadı: barkod ya da miktar hatalı.\n");
}

void geriAlVeGoster(depo::Depo& market) {
    std::cout << (market.geriAl() ? "Geri alındı.\n" : "Geri alınamadı.\n");
    std::cout << "Kalan hareketler (en yeni üstte):\n";
    for (const auto& h : market.gecmis()) {
        std::cout << h.tarih << " " << h.barkod << " " << h.miktar << '\n';
    }
}
void siparisleriListele(const depo::Depo& market) {
    std::cout << "Bekleyen siparişler (ilk sıradaki önce):\n";
    for (const auto& s : market.bekleyenSiparisler()) {
        std::cout << s.barkod << " " << s.adet << " adet, " << s.tedarikci << '\n';
    }
}

void siparisAl(depo::Depo& market) {
    std::string barkod;
    std::string tedarikci;
    std::cout << "Barkod: ";
    std::getline(std::cin, barkod);
    std::cout << "Adet: ";
    int adet = menuSecimiOku();
    std::cout << "Tedarikçi: ";
    std::getline(std::cin, tedarikci);
    bool tamam = market.siparisVer(depo::Siparis{barkod, adet, tedarikci});
    std::cout << (tamam ? "Sipariş verildi.\n" : "Sipariş verilemedi.\n");
    siparisleriListele(market);
}

void teslimAl(depo::Depo& market) {
    bool tamam = market.siparisTeslimAl();
    std::cout << (tamam ? "Teslim alındı.\n" : "Teslim alınacak sipariş yok.\n");
    siparisleriListele(market);
}
void raporlariGoster(const depo::Depo& market) {
    std::cout << "Kritik stok (eşik altı):\n";
    for (const auto* u : market.kritikStoktakiler()) {
        std::cout << "  " << u->ad() << " " << u->stok() << " < " << u->kritikEsik() << '\n';
    }
    std::cout << "SKT'ye 7 gün kalanlar:\n";
    for (const auto* g : market.sktYaklasanlar(7)) {
        std::cout << "  " << g->ad() << " (SKT " << g->sonKullanma() << ")\n";
    }
    std::cout << "Toplam envanter değeri: " << market.toplamEnvanterDegeri() << '\n';
}
void secimiIsle(int secim, depo::Depo& market) {
    switch (secim) {
    case 0:
        break;
    case 2:
        urunleriListele(market);
        break;
    case 3:
        stokIslemi(market, true);
        break;
    case 4:
        stokIslemi(market, false);
        break;
    case 5:
        geriAlVeGoster(market);
        break;
    case 6:
        siparisAl(market);
        break;
    case 7:
        teslimAl(market);
        break;
    case 8:
        raporlariGoster(market);
        break;
    case 1:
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
    market.bugunuAyarla(depo::Tarih{2026, 11, 23});
    int secim = -1;
    while (secim != 0) {
        menuYazdir();
        secim = menuSecimiOku();
        secimiIsle(secim, market);
    }
    std::cout << "Programdan çıkılıyor.\n";
    return 0;
}
