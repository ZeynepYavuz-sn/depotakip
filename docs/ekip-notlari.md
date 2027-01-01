# Ekip notları (DepoTakip)

Proje: BILB2001 Proje 2, DepoTakip. C++20, CMake, CLion (Windows, MinGW).

## Kararlar
- Ad uzayı: `depo`. Başlıkta `using namespace std;` yok.
- Düzen: `include/` (.hpp, şablonlar dahil), `src/` (.cpp, main.cpp), `tests/testler.cpp`.
- Her sınıf kendi .hpp/.cpp çiftinde. Yeni .cpp, CMakeLists.txt'e eklenir.
- Ham new/delete yok; unique_ptr, gözlemci için ham işaretçi.
- Para kuruş cinsinden `long long`, `double` yok.
- Derleme sıfır uyarı: -Wall -Wextra.
- Sınıf ve fonksiyon adları ödev belgesindeki gibi kalır; yerel değişkenleri kendimiz adlandırırız.
- KDV oranları: gıda %10, elektronik %20, temizlik %20.
- Dosya adları: elektronik.hpp/.cpp ve temizlik.hpp/.cpp (sınıf adları ElektronikUrun, TemizlikUrunu).
- StokHareketi ürüne işaretçi değil barkod tutar; miktar işaretlidir (+giriş, -çıkış).
- Kural: Yigin::tepe() sonucunu değişkene KOPYALA, sonra cikar() çağır.

## İş bölümü
- Zeynep: Para, Tarih, Urun hiyerarşisi
- Medine: Yigin<T>, Kuyruk<T>
- Meryem: Depo, menü

## Durum
- [x] İskelet, CMake, .gitignore
- [x] Para, Tarih (Zeynep)
- [x] Urun, GidaUrunu, ElektronikUrun, TemizlikUrunu (Zeynep)
- [x] StokHareketi, Siparis kayıt sınıfları (Zeynep)
- [x] Yigin<T>, Kuyruk<T> (Medine)
- [ ] Depo: stok giriş/çıkış, geri al, raporlar, sipariş (Meryem)
- [ ] Menü ve örnek veri (Medine)
- [ ] README, rapor, UML, demo videosu

## YZ kullanımı (rapor için, herkes kendi satırını ekler)
| Kim | Araç | Ne için | Nasıl doğrulandı |
|---|---|---|---|
| Zeynep | Claude | Git/CMake kurulumu, iskelet | Derleyip çalıştırdık |
| Meryem | Claude | main.cpp menü iskeleti, güvenli sayı okuma, yer tutucular | 1, 9, 15, abc, 0 ile denendi |
| Meryem | Claude | Depo sınıfı ve menü | Menüden örnek senaryolarla denendi |