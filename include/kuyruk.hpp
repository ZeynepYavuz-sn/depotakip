#ifndef DEPO_KUYRUK_HPP
#define DEPO_KUYRUK_HPP

#include <cstddef>
#include <memory>
#include <stdexcept>
#include <utility>

namespace depo {

template<typename T>
class Kuyruk {
    struct Dugum {
        T deger;
        std::unique_ptr<Dugum> sonraki;
    };

public:
    class const_iterator {
    public:
        explicit const_iterator(const Dugum* dugum) : dugum_(dugum) {}

        const T& operator*() const { return dugum_->deger; }

        const_iterator& operator++() {
            dugum_ = dugum_->sonraki.get();
            return *this;
        }

        bool operator!=(const const_iterator& diger) const {
            return dugum_ != diger.dugum_;
        }

    private:
        const Dugum* dugum_; // gözlemci: sahiplik almaz
    };

    Kuyruk() = default;
    Kuyruk(const Kuyruk&) = delete;
    Kuyruk& operator=(const Kuyruk&) = delete;

    Kuyruk(Kuyruk&& diger) noexcept
        : bas_(std::move(diger.bas_)), son_(diger.son_), boyut_(diger.boyut_) {
        diger.son_ = nullptr;
        diger.boyut_ = 0;
    }

    Kuyruk& operator=(Kuyruk&& diger) noexcept {
        if (this != &diger) {
            bas_ = std::move(diger.bas_);
            son_ = diger.son_;
            boyut_ = diger.boyut_;
            diger.son_ = nullptr;
            diger.boyut_ = 0;
        }
        return *this;
    }

    void ekle(const T& deger) {
        auto yeni = std::make_unique<Dugum>(Dugum{deger, nullptr});
        Dugum* ham = yeni.get(); // taşımadan ÖNCE ham adresi al
        if (bosMu()) {
            bas_ = std::move(yeni);
        } else {
            son_->sonraki = std::move(yeni);
        }
        son_ = ham;
        ++boyut_;
    }

    void cikar() {
        if (bosMu()) {
            throw std::out_of_range("Kuyruk bos");
        }
        auto eski = std::move(bas_);
        bas_ = std::move(eski->sonraki);
        if (bas_ == nullptr) {
            son_ = nullptr; // tek elemanlıydı, kuyruk boşaldı
        }
        --boyut_;
    }

    const T& tepe() const {
        if (bosMu()) {
            throw std::out_of_range("Kuyruk bos");
        }
        return bas_->deger;
    }

    bool bosMu() const { return bas_ == nullptr; }

    std::size_t boyut() const { return boyut_; }

    const_iterator begin() const { return const_iterator(bas_.get()); }
    const_iterator end() const { return const_iterator(nullptr); }

private:
    std::unique_ptr<Dugum> bas_;
    Dugum* son_ = nullptr; // gözlemci: sona bakar, sahiplik almaz
    std::size_t boyut_ = 0;
};

}  // namespace depo

#endif  // DEPO_KUYRUK_HPP