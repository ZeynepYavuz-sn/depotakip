# DepoTakip

Bir marketin ürünlerini, fiyatlarını ve stoklarını tutan; son kullanma tarihini ve kritik stoğu izleyen, her stok hareketini kaydedip son hareketi geri alabilen ve tedarikçi siparişlerini geliş sırasıyla işleyen bir konsol uygulaması.

KTÜ Bilgisayar Bilimleri, Yazılım Geliştirme I (BILB2001), 2026-2027 Güz dönem projesi (Proje 2). Dil: C++20.

## Ekip

- Zeynep Yavuz
- Medine Nur Altunay
- Meryem Sarı

## Gereksinimler

- C++20 derleyici (g++ 11+, clang++ 14+ ya da Visual Studio 2022)
- CMake 3.20+
- Git

## Derleme ve çalıştırma

Depo kökünde:

```
cmake -S . -B build
cmake --build build
```

Çalıştırma:

- macOS / Linux: `./build/uygulama`
- Windows: `build\uygulama.exe` (Visual Studio ile derlediyseniz `build\Debug\uygulama.exe`)

Windows konsolunda Türkçe harfler bozuk çıkarsa önce `chcp 65001` yazın.

## Testler

```
ctest --test-dir build --output-on-failure
```

Visual Studio ile derlediyseniz `ctest --test-dir build -C Debug --output-on-failure`.

Testler `assert` kullanır, bu yüzden Release kipinde derlemeyin (`NDEBUG` tanımlıyken `assert` çalışmaz).

İki test programı var: `testler` (Para, Tarih, ürünler, kayıt sınıfları) ve `yigin_kuyruk_testleri` (Yigin ve Kuyruk).

## Sınıflar

| Sınıf | Görev |
|---|---|
| `Para` | Tutarı kuruş cinsinden tamsayı olarak tutan değer tipi |
| `Tarih` | Yıl, ay, gün; tarihleri karşılaştırır |
| `Urun` | Soyut ürün tabanı: barkod, ad, fiyat, stok, kritik stok eşiği |
| `GidaUrunu`, `ElektronikUrun`, `TemizlikUrunu` | Ürün türleri; her biri kendi KDV oranını ve satılabilirlik kuralını uygular |
| `StokHareketi`, `Siparis` | Küçük kayıt sınıfları |
| `Yigin<T>` | Kendi yazdığımız yığın şablonu (stok hareket geçmişi, geri alma) |
| `Kuyruk<T>` | Kendi yazdığımız kuyruk şablonu (tedarikçi siparişleri) |
| `Depo` | Ürünlere sahip olur; stok, geçmiş, sipariş ve raporlar |

## Örnek veri

Menüdeki "Örnek veri yükle" seçeneği (MENÜ NUMARASI) kodda tanımlı ürünleri ekler: (ÜRÜNLERİ BURAYA YAZIN, Medine menüyü bitirince doldurulacak).

## Tamamlanan ek puan maddeleri

Şu an yok. (Eklenirse buraya yazılacak.)

## Yapay zekâ kullanımı

Hangi aracın nerede kullanıldığı `docs/ekip-notlari.md` içindeki tabloda ve raporun "Kaynaklar ve YZ kullanımı" bölümünde belirtilmiştir.