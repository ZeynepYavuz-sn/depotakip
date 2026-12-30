#ifndef DEPO_YIGIN_HPP
#define DEPO_YIGIN_HPP

#include <cstddef>
#include <memory>
#include <stdexcept>
#include <utility>

namespace depo {

template<typename T>
class Yigin {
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

    Yigin() = default;
    Yigin(const Yigin&) = delete;
    Yigin& operator=(const Yigin&) = delete;

    Yigin(Yigin&& diger) noexcept
        : tepe_(std::move(diger.tepe_)), boyut_(diger.boyut_) {
        diger.boyut_ = 0; // kaynak: boş ve tutarlı
    }

    Yigin& operator=(Yigin&& diger) noexcept {
        if (this != &diger) {
            tepe_ = std::move(diger.tepe_);
            boyut_ = diger.boyut_;
            diger.boyut_ = 0;
        }
        return *this;
    }

    void ekle(const T& deger) {
        auto yeni = std::make_unique<Dugum>(Dugum{deger, std::move(tepe_)});
        tepe_ = std::move(yeni);
        ++boyut_;
    }

    void cikar() {
        if (bosMu()) {
            throw std::out_of_range("Yigin bos");
        }
        auto eski = std::move(tepe_);
        tepe_ = std::move(eski->sonraki);
        --boyut_;
    }

    const T& tepe() const {
        if (bosMu()) {
            throw std::out_of_range("Yigin bos");
        }
        return tepe_->deger;
    }

    bool bosMu() const { return tepe_ == nullptr; }

    std::size_t boyut() const { return boyut_; }

    const_iterator begin() const { return const_iterator(tepe_.get()); }
    const_iterator end() const { return const_iterator(nullptr); }

private:
    std::unique_ptr<Dugum> tepe_;
    std::size_t boyut_ = 0;
};

}  // namespace depo

#endif  // DEPO_YIGIN_HPP

