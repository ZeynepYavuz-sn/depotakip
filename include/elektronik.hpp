
#pragma once
#include "urun.hpp"

namespace depo {

    class ElektronikUrun : public Urun {
    public:
        ElektronikUrun(std::string barkod, std::string ad, Para birimFiyat, int stok,
                       int kritikEsik, int garantiAy);

        std::string kategori() const override { return "Elektronik"; }
        int kdvYuzde() const override { return 20; }

        int garantiAy() const { return garantiAy_; }

    private:
        int garantiAy_;
    };

}  // namespace depo