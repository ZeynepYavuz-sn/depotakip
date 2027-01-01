#ifdef _WIN32
#include <windows.h>
#endif

#include <iostream>
#include <string>

#include "depo.hpp"
#include <memory>
#include <utility>
#include "elektronik.hpp"
#include "temizlik.hpp"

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
                  << " " << u->birimFiyat() << " stok " << u->stok();
        if (const auto* gida = dynamic_cast<const depo::GidaUrunu*>(u.get())) {
            std::cout << " (SKT " << gida->sonKullanma() << ")";
        } else if (const auto* cihaz = dynamic_cast<const depo::ElektronikUrun*>(u.get())) {
            std::cout << " (garanti " << cihaz->garantiAy() << " ay)";
        }
        std::cout << '\n';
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
    std::cout << "Stok hareketleri (en yeni üstte):\n";
    for (const auto& h : market.gecmis()) {
        std::cout << "  " << h.tarih << " " << h.barkod << " " << h.miktar << '\n';
    }
}
void urunEkle(depo::Depo& market) {
    std::cout << "Tür (1 Gıda, 2 Elektronik, 3 Temizlik): ";
    int tur = menuSecimiOku();
    std::string barkod;
    std::string ad;
    std::cout << "Barkod: ";
    std::getline(std::cin, barkod);
    std::cout << "Ad: ";
    std::getline(std::cin, ad);
    std::cout << "Fiyat (kuruş): ";
    int fiyat = menuSecimiOku();
    std::cout << "Stok: ";
    int stok = menuSecimiOku();
    std::cout << "Kritik eşik: ";
    int esik = menuSecimiOku();
    if (barkod.empty() || ad.empty() || fiyat <= 0 || stok < 0 || esik < 0) {
        std::cout << "Hatalı bilgi, ürün eklenmedi.\n";
        return;
    }

    std::unique_ptr<depo::Urun> urun;
    if (tur == 1) {
        depo::Tarih skt;
        std::cout << "SKT (yıl ay gün, ör. 2026 11 26): ";
        bool okundu = static_cast<bool>(std::cin >> skt);
        if (!okundu) {
            std::cin.clear();
        }
        std::cin.ignore(10000, '\n');
        if (okundu && skt.ay >= 1 && skt.ay <= 12 && skt.gun >= 1 && skt.gun <= 31) {
            urun = std::make_unique<depo::GidaUrunu>(barkod, ad, depo::Para(fiyat),
                                                     stok, esik, skt);
        }
    } else if (tur == 2) {
        std::cout << "Garanti (ay): ";
        int garanti = menuSecimiOku();
        if (garanti >= 0) {
            urun = std::make_unique<depo::ElektronikUrun>(barkod, ad, depo::Para(fiyat),
                                                          stok, esik, garanti);
        }
    } else if (tur == 3) {
        urun = std::make_unique<depo::TemizlikUrunu>(barkod, ad, depo::Para(fiyat),
                                                     stok, esik);
    }

    bool tamam = market.ekle(std::move(urun));
    std::cout << (tamam ? "Ürün eklendi.\n" : "Ürün eklenemedi.\n");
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
        urunEkle(market);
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
