#include "GFp2.h"

#include <iostream>
#include <stdexcept>

int main() {
    using std::cerr;
    using std::cin;
    using std::cout;
    using std::endl;

    long long p;
    long long a, b, c, d;
    cout << "Введите нечетное простое число p: ";
    if (!(cin >> p)) {
        cerr << "Ошибка ввода." << endl;
        return 1;
    }

    cout << "Введите коэффициенты a, b, c, d для u=a*x+b и v=c*x+d: ";
    if (!(cin >> a >> b >> c >> d)) {
        cerr << "Ошибка ввода." << endl;
        return 1;
    }

    try {
        const GFp2 u(p, a, b);
        const GFp2 v(p, c, d);
        const GFp2 one(p, 0, 1);

        cout << "GF(" << p << "^2), x^2 = " << u.nonSquare() << endl;
        cout << "u = " << u << endl;
        cout << "v = " << v << endl;
        cout << "u + v = " << u + v << endl;
        cout << "u - v = " << u - v << endl;
        cout << "u * v = " << u * v << endl;

        if (!u.isZero()) {
            cout << "u^(-1) = " << u.inverse() << endl;
            cout << "Проверка u * u^(-1) = " << u * u.inverse()
                 << (u * u.inverse() == one ? " (OK)" : " (ERROR)") << endl;
        }
        if (!v.isZero()) {
            cout << "u / v = " << u / v << endl;
            cout << "Проверка (u / v) * v = " << (u / v) * v
                 << ((u / v) * v == u ? " (OK)" : " (ERROR)") << endl;
        }

        // Для любого элемента поля GF(p^2) выполнено z^(p^2) = z.
        if (p <= 3037000499LL) {
            const unsigned long long fieldSize =
                static_cast<unsigned long long>(p) * static_cast<unsigned long long>(p);
            cout << "Проверка u^(p^2) = u: "
                 << (u.power(fieldSize) == u ? "OK" : "ERROR") << endl;
        }
    } catch (const std::exception& error) {
        cerr << "Ошибка: " << error.what() << endl;
        return 1;
    }

    return 0;
}
