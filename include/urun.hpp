#pragma once
#include <string>

#include "para.hpp"
#include "tarih.hpp"

namespace depo {

    class Urun {
    public:
        Urun(std::string barkod, std::string ad, Para birimFiyat, int stok, int kritikEsik);
        virtual ~Urun() = default;

        Urun(const Urun&) = delete;
        Urun& operator=(const Urun&) = delete;

        virtual std::string kategori() const = 0;
        virtual int kdvYuzde() const = 0;
        virtual bool satilabilirMi(const Tarih& bugun) const;

        const std::string& barkod() const { return barkod_; }
        const std::string& ad() const { return ad_; }
        Para birimFiyat() const { return birimFiyat_; }
        int stok() const { return stok_; }
        int kritikEsik() const { return kritikEsik_; }

        bool kritikMi() const { return stok_ < kritikEsik_; }
        Para toplamDeger() const { return birimFiyat_ * stok_; }

        bool stokEkle(int miktar);
        bool stokCikar(int miktar);

    private:
        std::string barkod_;
        std::string ad_;
        Para birimFiyat_;
        int stok_;
        int kritikEsik_;
    };

}  // namespace depo