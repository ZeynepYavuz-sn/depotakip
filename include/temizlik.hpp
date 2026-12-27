#pragma once
#include "urun.hpp"

namespace depo {

    class TemizlikUrunu : public Urun {
    public:
        TemizlikUrunu(std::string barkod, std::string ad, Para birimFiyat, int stok,
                      int kritikEsik);

        std::string kategori() const override { return "Temizlik"; }
        int kdvYuzde() const override { return 20; }
    };

}  // namespace depo