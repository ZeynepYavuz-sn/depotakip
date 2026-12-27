
#include "gida_urunu.hpp"

#include <utility>

namespace depo {

    GidaUrunu::GidaUrunu(std::string barkod, std::string ad, Para birimFiyat, int stok,
                         int kritikEsik, Tarih sonKullanma)
        : Urun(std::move(barkod), std::move(ad), birimFiyat, stok, kritikEsik),
          sonKullanma_(sonKullanma) {}

    bool GidaUrunu::satilabilirMi(const Tarih& bugun) const {
        return Urun::satilabilirMi(bugun) && bugun <= sonKullanma_;
    }

}  // namespace depo