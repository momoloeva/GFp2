#ifndef GFP2_H
#define GFP2_H

#include <iosfwd>

// Элемент поля GF(p^2) представляется классом ax + b
// в фактор-кольце Z_p[x]/(x^2-r), где r — квадратичный невычет.
class GFp2 {
private:
    long long p_;
    long long r_;
    long long a_;
    long long b_;

    struct UncheckedTag {};
    GFp2(long long p, long long r, long long a, long long b, UncheckedTag);

    static long long normalize(long long value, long long p);
    static long long addMod(long long x, long long y, long long p);
    static long long subMod(long long x, long long y, long long p);
    static long long multiplyMod(long long x, long long y, long long p);
    static long long powerMod(long long base, unsigned long long degree, long long p);
    static bool isPrime(long long value);
    static long long findNonSquare(long long p);
    void requireSameField(const GFp2& value) const;

public:
    // Если r == 0, класс сам выбирает наименьший квадратичный невычет.
    GFp2(long long p = 3, long long a = 0, long long b = 0, long long r = 0);

    long long characteristic() const { return p_; }
    long long nonSquare() const { return r_; }
    long long xCoefficient() const { return a_; }
    long long constantCoefficient() const { return b_; }
    bool isZero() const { return a_ == 0 && b_ == 0; }

    GFp2 operator-() const;
    GFp2 inverse() const;
    GFp2 power(unsigned long long degree) const;

    GFp2& operator+=(const GFp2& value);
    GFp2& operator-=(const GFp2& value);
    GFp2& operator*=(const GFp2& value);
    GFp2& operator/=(const GFp2& value);

    friend bool operator==(const GFp2& left, const GFp2& right);
    friend bool operator!=(const GFp2& left, const GFp2& right);
    friend std::ostream& operator<<(std::ostream& stream, const GFp2& value);
};

GFp2 operator+(GFp2 left, const GFp2& right);
GFp2 operator-(GFp2 left, const GFp2& right);
GFp2 operator*(GFp2 left, const GFp2& right);
GFp2 operator/(GFp2 left, const GFp2& right);

#endif
