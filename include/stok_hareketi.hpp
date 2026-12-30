#pragma once

#include <string>

#include "tarih.hpp"

namespace depo {

    struct StokHareketi {
        std::string barkod;  // ürüne işaretçi değil, barkod tutuyoruz
        int miktar;          // pozitif: giriş, negatif: çıkış
        Tarih tarih;
    };

}  // namespace depo