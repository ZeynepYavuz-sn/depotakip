#include "elektronik.hpp"

#include <utility>

namespace depo {

    ElektronikUrun::ElektronikUrun(std::string barkod, std::string ad, Para birimFiyat,
                                   int stok, int kritikEsik, int garantiAy)
        : Urun(std::move(barkod), std::move(ad), birimFiyat, stok, kritikEsik),
          garantiAy_(garantiAy) {}

}  // namespace depo