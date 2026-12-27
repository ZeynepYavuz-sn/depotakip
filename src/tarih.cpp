//
// Created by lenovo on 27.12.2026.
//
#include "tarih.hpp"

#include <iomanip>

namespace depo {

    std::ostream& operator<<(std::ostream& cikis, const Tarih& t) {
        const char eskiDolgu = cikis.fill('0');
        cikis << t.yil << '-' << std::setw(2) << t.ay << '-' << std::setw(2) << t.gun;
        cikis.fill(eskiDolgu);
        return cikis;
    }

    std::istream& operator>>(std::istream& giris, Tarih& t) {
        int okunanYil = 0;
        int okunanAy = 0;
        int okunanGun = 0;
        if (giris >> okunanYil >> okunanAy >> okunanGun) {
            t.yil = okunanYil;
            t.ay = okunanAy;
            t.gun = okunanGun;
        }
        return giris;
    }

}  // namespace depo