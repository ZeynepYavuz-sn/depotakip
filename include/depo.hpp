#pragma once
#include <memory>
#include <string>
#include <vector>

#include "urun.hpp"

namespace depo {

    class Depo {
    public:
        bool ekle(std::unique_ptr<Urun> urun);
        Urun* bul(const std::string& barkod);
        const Urun* bul(const std::string& barkod) const;

    private:
        std::vector<std::unique_ptr<Urun>> urunler_;
    };

}  // namespace depo
