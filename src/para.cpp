//
// Created by lenovo on 20.12.2026.
//
#include "para.hpp"

#include <ostream>

namespace depo {

    Para operator*(int adet, const Para& p) {
        return p * adet;
    }

    std::ostream& operator<<(std::ostream& cikis, const Para& p) {
        long long mutlak = p.kurus_ < 0 ? -p.kurus_ : p.kurus_;
        if (p.kurus_ < 0) {
            cikis << '-';
        }
        long long lira = mutlak / 100;
        long long kalanKurus = mutlak % 100;
        cikis << lira << ',' << (kalanKurus < 10 ? "0" : "") << kalanKurus << " TL";
        return cikis;
    }

}  // namespace depo