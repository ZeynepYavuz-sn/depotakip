#include <cassert>
#include <iostream>
#include <sstream>
#include <string>
#include "tarih.hpp"

#include "para.hpp"

using depo::Para;
using depo::Tarih;

namespace {

    std::string metneCevir(const Para& p) {
        std::ostringstream akis;
        akis << p;
        return akis.str();
    }

    void testYazdirma() {
        assert(metneCevir(Para(3250)) == "32,50 TL");
        assert(metneCevir(Para(5)) == "0,05 TL");
        assert(metneCevir(Para(0)) == "0,00 TL");
        assert(metneCevir(Para(-5)) == "-0,05 TL");
        assert(metneCevir(Para(-150)) == "-1,50 TL");
    }

    void testAritmetik() {
        assert(Para(1250) + Para(250) == Para(1500));
        assert(Para(1250) - Para(250) == Para(1000));
        assert(Para(100) - Para(250) == Para(-150));
        assert(Para(1250) * 3 == Para(3750));
        assert(3 * Para(5) == Para(15));
        assert(Para(0) * 7 == Para(0));

        Para toplam;
        toplam += Para(100);
        toplam += Para(250);
        assert(toplam == Para(350));
    }

    void testKarsilastirma() {
        assert(Para(100) < Para(250));
        assert(Para(250) > Para(100));
        assert(Para(100) <= Para(100));
        assert(Para(100) != Para(101));
    }

    void testTarihKarsilastirma() {
    assert((Tarih{2026, 11, 26} > Tarih{2026, 11, 23}));
    assert((Tarih{2025, 12, 1} < Tarih{2026, 1, 2}));
    assert((Tarih{2026, 5, 10} == Tarih{2026, 5, 10}));
    assert((Tarih{2026, 5, 10} != Tarih{2026, 5, 11}));
    assert((Tarih{2026, 3, 1} < Tarih{2026, 12, 1}));
}

void testTarihYazdirma() {
    std::ostringstream akis;
    akis << Tarih{2026, 11, 5};
    assert(akis.str() == "2026-11-05");
}

void testTarihOkuma() {
    std::istringstream girdi("2026 11 23");
    Tarih t;
    assert(static_cast<bool>(girdi >> t));
    assert((t == Tarih{2026, 11, 23}));

    std::istringstream hatali("2026 abc 23");
    Tarih eski{2000, 1, 1};
    assert(!(hatali >> eski));
    assert((eski == Tarih{2000, 1, 1}));  // başarısız okuma değeri bozmaz
}
}  // namespace

int main() {
    testYazdirma();
    testAritmetik();
    testKarsilastirma();
    testTarihKarsilastirma();
    testTarihYazdirma();
    testTarihOkuma();
    std::cout << "Tum testler gecti\n";
    return 0;
}
