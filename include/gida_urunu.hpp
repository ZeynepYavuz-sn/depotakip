#pragma once
#include "urun.hpp"

namespace depo {

    class GidaUrunu : public Urun {
    public:
        GidaUrunu(std::string barkod, std::string ad, Para birimFiyat, int stok,
                  int kritikEsik, Tarih sonKullanma);

        std::string kategori() const override { return "Gıda"; }
        int kdvYuzde() const override { return 10; }
        bool satilabilirMi(const Tarih& bugun) const override;

        const Tarih& sonKullanma() const { return sonKullanma_; }

    private:
        Tarih sonKullanma_;
    };

}  // namespace depo