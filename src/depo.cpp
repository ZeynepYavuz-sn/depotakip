#include "depo.hpp"

#include <utility>

namespace depo {

    bool Depo::ekle(std::unique_ptr<Urun> urun) {
        if (urun == nullptr || bul(urun->barkod()) != nullptr) {
            return false;
        }
        urunler_.push_back(std::move(urun));
        return true;
    }

    Urun* Depo::bul(const std::string& barkod) {
        for (const auto& u : urunler_) {
            if (u->barkod() == barkod) {
                return u.get();
            }
        }
        return nullptr;
    }

    const Urun* Depo::bul(const std::string& barkod) const {
        for (const auto& u : urunler_) {
            if (u->barkod() == barkod) {
                return u.get();
            }
        }
        return nullptr;
    }

}  // namespace depo
