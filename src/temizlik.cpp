#include "temizlik.hpp"

#include <utility>

namespace depo {

    TemizlikUrunu::TemizlikUrunu(std::string barkod, std::string ad, Para birimFiyat,
                                 int stok, int kritikEsik)
        : Urun(std::move(barkod), std::move(ad), birimFiyat, stok, kritikEsik) {}

}  // namespace depo