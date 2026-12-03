#include "GFp2.h"

#include <ostream>
#include <stdexcept>

GFp2::GFp2(long long p, long long a, long long b, long long r):
    p_(p), r_(r), a_(0), b_(0)
{
    if (p_ <= 2 || !isPrime(p_)) {
        throw std::invalid_argument("p must be an odd prime number");
    }

    if (r_ == 0) {
        r_ = findNonSquare(p_);
    } else {
        r_ = normalize(r_, p_);
        if (r_ == 0 || powerMod(r_, (p_ - 1) / 2, p_) != p_ - 1) {
            throw std::invalid_argument("r must be a quadratic non-residue modulo p");
        }
    }

    a_ = normalize(a, p_);
    b_ = normalize(b, p_);
}

GFp2::GFp2(
    long long p, long long r, long long a, long long b, UncheckedTag
): p_(p), r_(r), a_(a), b_(b)
{}

long long GFp2::normalize(long long value, long long p) {
    value %= p;
    if (value < 0) value += p;
    return value;
}

long long GFp2::addMod(long long x, long long y, long long p) {
    return static_cast<long long>(
        (static_cast<__int128>(x) + static_cast<__int128>(y)) % p
    );
}

long long GFp2::subMod(long long x, long long y, long long p) {
    __int128 result = (static_cast<__int128>(x) - static_cast<__int128>(y)) % p;
    if (result < 0) result += p;
    return static_cast<long long>(result);
}

long long GFp2::multiplyMod(long long x, long long y, long long p) {
    return static_cast<long long>(
        (static_cast<__int128>(x) * static_cast<__int128>(y)) % p
    );
}

long long GFp2::powerMod(
    long long base, unsigned long long degree, long long p
) {
    long long result = 1;
    base = normalize(base, p);
    while (degree > 0) {
        if (degree & 1ULL) result = multiplyMod(result, base, p);
        base = multiplyMod(base, base, p);
        degree >>= 1ULL;
    }
    return result;
}

bool GFp2::isPrime(long long value) {
    if (value < 2) return false;
    if (value % 2 == 0) return value == 2;
    for (long long divisor = 3; divisor <= value / divisor; divisor += 2) {
        if (value % divisor == 0) return false;
    }
    return true;
}

long long GFp2::findNonSquare(long long p) {
    for (long long candidate = 2; candidate < p; ++candidate) {
        // Критерий Эйлера: r^((p-1)/2) == -1 (mod p).
        if (powerMod(candidate, (p - 1) / 2, p) == p - 1) {
            return candidate;
        }
    }
    throw std::logic_error("quadratic non-residue was not found");
}

void GFp2::requireSameField(const GFp2& value) const {
    if (p_ != value.p_ || r_ != value.r_) {
        throw std::invalid_argument("operands belong to different fields");
    }
}

GFp2 GFp2::operator-() const {
    return GFp2(
        p_, r_, subMod(0, a_, p_), subMod(0, b_, p_), UncheckedTag()
    );
}

GFp2 GFp2::inverse() const {
    if (isZero()) {
        throw std::domain_error("zero has no multiplicative inverse");
    }

    // (ax+b)(ax-b) = a^2*r-b^2 = h. Поэтому
    // (ax+b)^(-1) = h^(-1)(ax-b).
    const long long a2r = multiplyMod(multiplyMod(a_, a_, p_), r_, p_);
    const long long b2 = multiplyMod(b_, b_, p_);
    const long long h = subMod(a2r, b2, p_);
    const long long hInverse = powerMod(h, p_ - 2, p_);

    return GFp2(
        p_, r_,
        multiplyMod(a_, hInverse, p_),
        subMod(0, multiplyMod(b_, hInverse, p_), p_),
        UncheckedTag()
    );
}

GFp2 GFp2::power(unsigned long long degree) const {
    GFp2 result(p_, r_, 0, 1, UncheckedTag());
    GFp2 base = *this;
    while (degree > 0) {
        if (degree & 1ULL) result *= base;
        base *= base;
        degree >>= 1ULL;
    }
    return result;
}

GFp2& GFp2::operator+=(const GFp2& value) {
    requireSameField(value);
    a_ = addMod(a_, value.a_, p_);
    b_ = addMod(b_, value.b_, p_);
    return *this;
}

GFp2& GFp2::operator-=(const GFp2& value) {
    requireSameField(value);
    a_ = subMod(a_, value.a_, p_);
    b_ = subMod(b_, value.b_, p_);
    return *this;
}

GFp2& GFp2::operator*=(const GFp2& value) {
    requireSameField(value);

    // (ax+b)(cx+d) = (ad+bc)x + (ac*r+bd), так как x^2 = r.
    const long long newA = addMod(
        multiplyMod(a_, value.b_, p_),
        multiplyMod(b_, value.a_, p_), p_
    );
    const long long newB = addMod(
        multiplyMod(multiplyMod(a_, value.a_, p_), r_, p_),
        multiplyMod(b_, value.b_, p_), p_
    );
    a_ = newA;
    b_ = newB;
    return *this;
}

GFp2& GFp2::operator/=(const GFp2& value) {
    requireSameField(value);
    return (*this *= value.inverse());
}

bool operator==(const GFp2& left, const GFp2& right) {
    return left.p_ == right.p_ && left.r_ == right.r_ &&
           left.a_ == right.a_ && left.b_ == right.b_;
}

bool operator!=(const GFp2& left, const GFp2& right) {
    return !(left == right);
}

std::ostream& operator<<(std::ostream& stream, const GFp2& value) {
    stream << value.a_ << "*x + " << value.b_;
    return stream;
}

GFp2 operator+(GFp2 left, const GFp2& right) {
    return left += right;
}

GFp2 operator-(GFp2 left, const GFp2& right) {
    return left -= right;
}

GFp2 operator*(GFp2 left, const GFp2& right) {
    return left *= right;
}

GFp2 operator/(GFp2 left, const GFp2& right) {
    return left /= right;
}
