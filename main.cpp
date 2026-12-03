#include <iostream>
#include <cmath>
using namespace std;

static double f(const double x) {
    return x * x * exp(-x);
}

static double simpsonIntegral(double a, double b, double eps, double (*func)(double)) {
    int n = 4;

    double h = (b - a) / n;
    double sum_1 = 0.0;
    double sum_2 = 0.0; //сума парних і

    for (int i = 1; i < n; i++) { //обчислює суму значень функції у внутрішніх точках розбиття
        const double xi = a + i * h;
        if (i % 2 != 0) {
            sum_1 += func(xi);
        } else {
            sum_2 += func(xi);
        }
    }

    double S_n = (h / 3.0) * (func(a) + func(b) + 4.0 * sum_1 + 2.0 * sum_2);
    double S_2n = 0.0;
    double error = eps + 1.0;

    while (error > eps) {
        n *= 2; // подвоєння кількісті розбиттів

        double h_2n = (b - a) / n;
        double sum_1_2n = 0.0;
        double sum_2_2n = 0.0;

        for (int i = 1; i < n; i++) {
            const double xi = a + i * h_2n;
            if (i % 2 != 0) {
                sum_1_2n += func(xi);
            } else {
                sum_2_2n += func(xi);
            }
        }

        S_2n = (h_2n / 3.0) * (func(a) + func(b) + 4.0 * sum_1_2n + 2.0 * sum_2_2n);

        error = abs(S_2n - S_n) / 15.0; // оцінка похибки за правилом Рунге

        S_n = S_2n;
    }

    cout << "Final n (subdivisions): " << n << endl;
    cout << "Estimated error: " << error << endl;

    return S_2n;
}

int main() {
    double a, b; // Межі інтегрування
    cout << "Enter lower limit of integration:" << endl;
    cin >> a;
    cout << "Enter upper limit of integration:" << endl;
    cin >> b;

    double eps; // Бажана допустима похибка
    cout << "Enter desired permissible error (from 0.001 to 0.00001 are recommended):" << endl;
    cin >> eps;

    if (eps <= 0) {
        cout << "Desired error must be greater than 0" << endl;
        return 1;
    }

    if (a > b) {
        const double c = a + b;
        a = b;
        b = c - a;
    } else if (a == b) {
        cout << "The value of the integral is 0" << endl;
        return 0;
    }

    double result = simpsonIntegral(a, b, eps, f); // Передаємо функцію f як аргумент

    cout << "\nResult: " << result << endl;

    return 0;
}