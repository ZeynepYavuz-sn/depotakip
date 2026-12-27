//
// Created by le#pragma once
#include <compare>
#include <ostream>

namespace depo {

    class Para {
    public:
        explicit Para(long long kurus = 0) : kurus_(kurus) {}

        long long kurus() const { return kurus_; }

        Para operator+(const Para& sag) const { return Para(kurus_ + sag.kurus_); }
        Para operator-(const Para& sag) const { return Para(kurus_ - sag.kurus_); }
        Para operator*(int adet) const { return Para(kurus_ * adet); }
        Para& operator+=(const Para& sag) { kurus_ += sag.kurus_; return *this; }

        bool operator==(const Para&) const = default;
        auto operator<=>(const Para&) const = default;

        friend std::ostream& operator<<(std::ostream& cikis, const Para& p);

    private:
        long long kurus_;
    };

    Para operator*(int adet, const Para& p);

}  // namespace depo
