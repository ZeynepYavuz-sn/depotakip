#include <cassert>
#include <iostream>
#include <sstream>
#include <string>

#include "para.hpp"

using depo::Para;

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

}  // namespace

int main() {
    testYazdirma();
    testAritmetik();
    testKarsilastirma();
    std::cout << "Tum testler gecti\n";
    return 0;
}
