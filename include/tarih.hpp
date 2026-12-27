//
// Created by lenovo o#pragma once

#include <compare>
#include <istream>
#include <ostream>

namespace depo {

    struct Tarih {
        int yil = 2026;  // SIRA ÖNEMLİ: <=> önce yılı,
        int ay = 1;      // sonra ayı,
        int gun = 1;     // en son günü karşılaştırır

        auto operator<=>(const Tarih&) const = default;
    };

    std::ostream& operator<<(std::ostream& cikis, const Tarih& t);
    std::istream& operator>>(std::istream& giris, Tarih& t);

}  // namespace depo