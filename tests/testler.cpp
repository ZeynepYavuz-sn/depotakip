#include <cassert>
#include <iostream>
#include <sstream>
#include <string>
#include "tarih.hpp"
#include "para.hpp"
#include <memory>
#include "gida_urunu.hpp"
#include <vector>

#include "elektronik.hpp"
#include "temizlik.hpp"

#include "kuyruk.hpp"
#include "siparis.hpp"
#include "stok_hareketi.hpp"
#include "yigin.hpp"

using depo::Para;
using depo::Tarih;
using depo::GidaUrunu;
using depo::Urun;
using depo::ElektronikUrun;
using depo::TemizlikUrunu;
using depo::Kuyruk;
using depo::Siparis;
using depo::StokHareketi;
using depo::Yigin;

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
    void testStokHareketleri() {
        GidaUrunu sut("8690001", "Süt 1 L", Para(3250), 12, 5, Tarih{2026, 11, 26});
        assert(sut.stok() == 12);

        assert(!sut.stokCikar(15));   // yetersiz stok reddedilir
        assert(sut.stok() == 12);     // ve stok değişmez
        assert(!sut.stokCikar(0));
        assert(!sut.stokCikar(-2));

        assert(sut.stokCikar(12));
        assert(sut.stok() == 0);
        assert(!sut.stokCikar(1));    // boş stoktan çıkış

        assert(!sut.stokEkle(0));
        assert(!sut.stokEkle(-3));
        assert(sut.stokEkle(4));
        assert(sut.stok() == 4);
    }

    void testKritikStokVeDeger() {
        GidaUrunu kritik("1", "A", Para(1000), 3, 5, Tarih{2026, 12, 1});
        GidaUrunu sinirda("2", "B", Para(1000), 5, 5, Tarih{2026, 12, 1});
        assert(kritik.kritikMi());
        assert(!sinirda.kritikMi());
        assert(kritik.toplamDeger() == Para(3000));
        assert(sinirda.toplamDeger() == Para(5000));
    }

    void testGidaSatilabilirMi() {
        GidaUrunu sut("8690001", "Süt 1 L", Para(3250), 12, 5, Tarih{2026, 11, 26});
        const Urun& taban = sut;      // taban referansı üzerinden çağrı

        assert(taban.satilabilirMi(Tarih{2026, 11, 23}));
        assert(taban.satilabilirMi(Tarih{2026, 11, 26}));   // SKT günü hâlâ satılır
        assert(!taban.satilabilirMi(Tarih{2026, 11, 27}));  // ertesi gün satılamaz

        GidaUrunu tukenmis("3", "C", Para(500), 0, 2, Tarih{2026, 12, 31});
        assert(!tukenmis.satilabilirMi(Tarih{2026, 11, 23}));
    }

    void testSanalYikici() {
        std::unique_ptr<Urun> urun =
            std::make_unique<GidaUrunu>("4", "D", Para(100), 1, 1, Tarih{2026, 12, 1});
        assert(urun->kategori() == "Gıda");
        assert(urun->kdvYuzde() == 10);
    }
    void testUrunTurleriBirlikte() {
        std::vector<std::unique_ptr<Urun>> urunler;
        urunler.push_back(std::make_unique<GidaUrunu>(
            "8690001", "Süt 1 L", Para(3250), 12, 5, Tarih{2026, 11, 26}));
        urunler.push_back(std::make_unique<ElektronikUrun>(
            "8690042", "AA Pil (4'lü)", Para(8990), 3, 5, 24));
        urunler.push_back(std::make_unique<TemizlikUrunu>(
            "8690077", "Bulaşık Det.", Para(7400), 20, 5));

        assert(urunler[0]->kategori() == "Gıda");
        assert(urunler[1]->kategori() == "Elektronik");
        assert(urunler[2]->kategori() == "Temizlik");

        assert(!urunler[0]->kritikMi());
        assert(urunler[1]->kritikMi());
        assert(!urunler[2]->kritikMi());

        const Tarih bugun{2026, 11, 23};
        for (const auto& u : urunler) {
            assert(u->satilabilirMi(bugun));
        }

        Para toplam;
        for (const auto& u : urunler) {
            toplam += u->toplamDeger();
        }
        assert(toplam == Para(213970));  // 2139,70 TL
    }
    void testHareketGecmisiYigini() {
        Yigin<StokHareketi> gecmis;
        gecmis.ekle(StokHareketi{"8690001", 5, Tarih{2026, 11, 23}});
        gecmis.ekle(StokHareketi{"8690001", -2, Tarih{2026, 11, 24}});
        assert(gecmis.boyut() == 2);
        assert(gecmis.tepe().miktar == -2);

        // gezinme en yeniden en eskiye
        std::vector<int> sira;
        for (const auto& h : gecmis) {
            sira.push_back(h.miktar);
        }
        assert((sira == std::vector<int>{-2, 5}));

        // doğru kullanım: önce kopyala, sonra çıkar
        StokHareketi son = gecmis.tepe();
        gecmis.cikar();
        assert(son.miktar == -2);
        assert(gecmis.boyut() == 1);
        assert(gecmis.tepe().miktar == 5);
    }

    void testSiparisKuyrugu() {
        Kuyruk<Siparis> kuyruk;
        kuyruk.ekle(Siparis{"1", 10, "A Ltd"});
        kuyruk.ekle(Siparis{"2", 20, "B Ltd"});
        kuyruk.ekle(Siparis{"3", 30, "C Ltd"});

        assert(kuyruk.tepe().adet == 10);  // ilk verilen önce
        kuyruk.cikar();

        std::vector<std::string> kalan;
        for (const auto& s : kuyruk) {
            kalan.push_back(s.barkod);
        }
        assert((kalan == std::vector<std::string>{"2", "3"}));
    }
}  // namespace

int main() {
    testYazdirma();
    testAritmetik();
    testKarsilastirma();
    testTarihKarsilastirma();
    testTarihYazdirma();
    testTarihOkuma();
    testStokHareketleri();
    testKritikStokVeDeger();
    testGidaSatilabilirMi();
    testSanalYikici();
    testUrunTurleriBirlikte();
    testHareketGecmisiYigini();
    testSiparisKuyrugu();
    std::cout << "Tum testler gecti\n";
    return 0;
}
