#pragma once
#include <memory>
#include <string>
#include <vector>

#include "stok_hareketi.hpp"
#include "tarih.hpp"
#include "urun.hpp"
#include "gida_urunu.hpp"
#include "yigin.hpp"
#include "kuyruk.hpp"
#include "siparis.hpp"

namespace depo {

    class Depo {
    public:
        const std::vector<std::unique_ptr<Urun>>& urunler() const { return urunler_; }
        void ornekVeriEkle();
        bool ekle(std::unique_ptr<Urun> urun);
        Urun* bul(const std::string& barkod);
        const Urun* bul(const std::string& barkod) const;
        Para toplamEnvanterDegeri() const;
        std::vector<const Urun*> kritikStoktakiler() const;
        std::vector<const GidaUrunu*> sktYaklasanlar(int gunSayisi) const;
        void bugunuAyarla(const Tarih& bugun) { bugun_ = bugun; }
        bool stokGiris(const std::string& barkod, int miktar);
        bool stokCikis(const std::string& barkod, int miktar);
        bool geriAl();
        const Yigin<StokHareketi>& gecmis() const { return gecmis_; }
        bool siparisVer(const Siparis& siparis);
        bool siparisTeslimAl();
        const Kuyruk<Siparis>& bekleyenSiparisler() const { return siparisler_; }

    private:
        std::vector<std::unique_ptr<Urun>> urunler_;
        Yigin<StokHareketi> gecmis_;
        Kuyruk<Siparis> siparisler_;
        Tarih bugun_{};
    };

}  // namespace depo