#include "depo.hpp"
#include <chrono>
#include <utility>
#include "elektronik.hpp"
#include "temizlik.hpp"

namespace depo {
    namespace {
        std::chrono::sys_days gunlereCevir(const Tarih& t) {
            return std::chrono::sys_days{
                std::chrono::year{t.yil} /
                std::chrono::month{static_cast<unsigned>(t.ay)} /
                std::chrono::day{static_cast<unsigned>(t.gun)}};
        }
    }

    bool Depo::ekle(std::unique_ptr<Urun> urun) {
        if (urun == nullptr || bul(urun->barkod()) != nullptr) {
            return false;
        }
        urunler_.push_back(std::move(urun));
        return true;
    }

    Urun* Depo::bul(const std::string& barkod) {
        for (const auto& u : urunler_) {
            if (u->barkod() == barkod) {
                return u.get();
            }
        }
        return nullptr;
    }

    const Urun* Depo::bul(const std::string& barkod) const {
        for (const auto& u : urunler_) {
            if (u->barkod() == barkod) {
                return u.get();
            }
        }
        return nullptr;
    }

    Para Depo::toplamEnvanterDegeri() const {
        Para toplam(0);
        for (const auto& u : urunler_) {
            toplam += u->toplamDeger();
        }
        return toplam;
    }

    std::vector<const Urun*> Depo::kritikStoktakiler() const {
        std::vector<const Urun*> sonuc;
        for (const auto& u : urunler_) {
            if (u->kritikMi()) {
                sonuc.push_back(u.get());
            }
        }
        return sonuc;
    }

    bool Depo::stokGiris(const std::string& barkod, int miktar) {
        Urun* urun = bul(barkod);
        if (urun == nullptr || miktar <= 0 || !urun->stokEkle(miktar)) {
            return false;
        }
        gecmis_.ekle(StokHareketi{barkod, miktar, bugun_});
        return true;
    }

    bool Depo::stokCikis(const std::string& barkod, int miktar) {
        Urun* urun = bul(barkod);
        if (urun == nullptr || miktar <= 0 || !urun->stokCikar(miktar)) {
            return false;
        }
        gecmis_.ekle(StokHareketi{barkod, -miktar, bugun_});
        return true;
    }
    bool Depo::geriAl() {
        if (gecmis_.bosMu()) {
            return false;
        }
        StokHareketi h = gecmis_.tepe();
        Urun* urun = bul(h.barkod);
        if (urun == nullptr) {
            return false;
        }
        bool basarili = h.miktar > 0 ? urun->stokCikar(h.miktar)
                                     : urun->stokEkle(-h.miktar);
        if (!basarili) {
            return false;
        }
        gecmis_.cikar();
        return true;
    }
    std::vector<const GidaUrunu*> Depo::sktYaklasanlar(int gunSayisi) const {
        std::vector<const GidaUrunu*> sonuc;
        for (const auto& u : urunler_) {
            const auto* gida = dynamic_cast<const GidaUrunu*>(u.get());
            if (gida == nullptr) {
                continue;
            }
            auto kalan = (gunlereCevir(gida->sonKullanma()) - gunlereCevir(bugun_)).count();
            if (kalan >= 0 && kalan <= gunSayisi) {
                sonuc.push_back(gida);
            }
        }
        return sonuc;
    }
    bool Depo::siparisVer(const Siparis& siparis) {
        if (bul(siparis.barkod) == nullptr || siparis.adet <= 0) {
            return false;
        }
        siparisler_.ekle(siparis);
        return true;
    }

    bool Depo::siparisTeslimAl() {
        if (siparisler_.bosMu()) {
            return false;
        }
        Siparis s = siparisler_.tepe();
        if (!stokGiris(s.barkod, s.adet)) {
            return false;
        }
        siparisler_.cikar();
        return true;
    }
    void Depo::ornekVeriEkle() {
        ekle(std::make_unique<GidaUrunu>("8690001", "Süt 1 L", Para(3250), 12, 5,
                                         Tarih{2026, 11, 26}));
        ekle(std::make_unique<ElektronikUrun>("8690042", "AA Pil (4'lü)", Para(8990),
                                              3, 5, 24));
        ekle(std::make_unique<TemizlikUrunu>("8690077", "Bulaşık Det.", Para(7400),
                                             20, 5));
    }
}  // namespace depo
