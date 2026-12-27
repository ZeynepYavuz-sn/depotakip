#include <cassert>
#include <iostream>
#include <stdexcept>
#include <utility>
#include <vector>

#include "../include/yigin.hpp"
#include "../include/kuyruk.hpp"

using depo::Yigin;
using depo::Kuyruk;

template<typename Kap>
std::vector<int> topla(const Kap& kap) {
    std::vector<int> sonuc;
    for (const auto& eleman : kap) {
        sonuc.push_back(eleman);
    }
    return sonuc;
}

void testYigin() {
    Yigin<int> y;
    assert(y.bosMu());
    assert(y.boyut() == 0);

    bool istisna = false;
    try { y.tepe(); } catch (const std::out_of_range&) { istisna = true; }
    assert(istisna);

    istisna = false;
    try { y.cikar(); } catch (const std::out_of_range&) { istisna = true; }
    assert(istisna);

    y.ekle(1);
    y.ekle(2);
    y.ekle(3);
    assert(!y.bosMu());
    assert(y.boyut() == 3);
    assert(y.tepe() == 3);
    assert((topla(y) == std::vector<int>{3, 2, 1})); // en yeni en üstte

    y.cikar();
    assert(y.tepe() == 2);
    assert(y.boyut() == 2);

    y.cikar();
    y.cikar();
    assert(y.bosMu());
    assert(y.boyut() == 0);
}

void testYiginTasima() {
    Yigin<int> a;
    a.ekle(10);
    a.ekle(20);

    Yigin<int> b = std::move(a);
    assert(b.boyut() == 2);
    assert(b.tepe() == 20);
    assert(a.bosMu());
    assert(a.boyut() == 0);

    a.ekle(5); // taşınmış nesne tutarlı ve kullanılabilir
    assert(a.tepe() == 5);
    assert(a.boyut() == 1);
}

void testKuyruk() {
    Kuyruk<int> k;
    assert(k.bosMu());
    assert(k.boyut() == 0);

    bool istisna = false;
    try { k.tepe(); } catch (const std::out_of_range&) { istisna = true; }
    assert(istisna);

    istisna = false;
    try { k.cikar(); } catch (const std::out_of_range&) { istisna = true; }
    assert(istisna);

    k.ekle(1);
    k.ekle(2);
    k.ekle(3);
    assert(k.boyut() == 3);
    assert(k.tepe() == 1); // en eski en önde
    assert((topla(k) == std::vector<int>{1, 2, 3}));

    k.cikar();
    assert(k.tepe() == 2);
    assert(k.boyut() == 2);

    k.cikar();
    k.cikar();
    assert(k.bosMu());

    // Kuyruk boşaldıktan sonra son_ sıfırlanmalı; yoksa bu satır çöker
    k.ekle(7);
    assert(k.tepe() == 7);
    assert(k.boyut() == 1);
    assert((topla(k) == std::vector<int>{7}));
}

void testKuyrukTasima() {
    Kuyruk<int> a;
    a.ekle(10);
    a.ekle(20);

    Kuyruk<int> b = std::move(a);
    assert(b.boyut() == 2);
    assert(b.tepe() == 10);
    assert((topla(b) == std::vector<int>{10, 20}));
    assert(a.bosMu());
    assert(a.boyut() == 0);

    a.ekle(5); // son_ doğru yeni düğümü göstermeli
    assert(a.tepe() == 5);
    assert(a.boyut() == 1);
}

int main() {
    testYigin();
    testYiginTasima();
    testKuyruk();
    testKuyrukTasima();
    std::cout << "Tum testler gecti\n";
    return 0;
}

//
// Created by Medine on 27.12.2026.
//