#include "depo.hpp"

#include <utility>

namespace depo {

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

}  // namespace depo
