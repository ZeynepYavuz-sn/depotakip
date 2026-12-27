
#include "urun.hpp"

#include <utility>

namespace depo {

    Urun::Urun(std::string barkod, std::string ad, Para birimFiyat, int stok, int kritikEsik)
        : barkod_(std::move(barkod)),
          ad_(std::move(ad)),
          birimFiyat_(birimFiyat),
          stok_(stok),
          kritikEsik_(kritikEsik) {}

    bool Urun::satilabilirMi(const Tarih&) const {
        return stok_ > 0;
    }

    bool Urun::stokEkle(int miktar) {
        if (miktar <= 0) {
            return false;
        }
        stok_ += miktar;
        return true;
    }

    bool Urun::stokCikar(int miktar) {
        if (miktar <= 0 || miktar > stok_) {
            return false;
        }
        stok_ -= miktar;
        return true;
    }

}  // namespace depo