#include <cmath>
#include <functional>
#include <iomanip>
#include <iostream>
#include <string>

// Численное интегрирование методом Рунге–Кутты 4-го порядка для y' = f(t, y)
static double rk4_step(const std::function<double(double, double)> &derivative,
                       double t,
                       double y,
                       double h) {
  const double k1 = derivative(t, y);
  const double k2 = derivative(t + h / 2.0, y + (h / 2.0) * k1);
  const double k3 = derivative(t + h / 2.0, y + (h / 2.0) * k2);
  const double k4 = derivative(t + h, y + h * k3);
  return y + (h / 6.0) * (k1 + 2.0 * k2 + 2.0 * k3 + k4);
}

static inline double round_to(double value, int digits) {
  const double p = std::pow(10.0, static_cast<double>(digits));
  return std::round(value * p) / p;
}

int main() {
  std::cout.setf(std::ios::fixed);

  double t0, t_end, y0, h;
  std::cout << "t0: ";
  std::cin >> t0;
  std::cout << "t_end: ";
  std::cin >> t_end;
  std::cout << "y0: ";
  std::cin >> y0;
  std::cout << "h: ";
  std::cin >> h;

  // Целевое уравнение: y' = t^3 (сигнатура f(t, y) как в задании)
  auto f = [](double t, double /*y*/) -> double { return t * t * t; };

  // Заголовок идентичен формату примера
  std::cout << "\n";
  std::cout << std::left << std::setw(2) << "i" << ' ' << std::left << std::setw(6)
            << "t" << ' ' << std::left << std::setw(10) << "y" << '\n';
  std::cout << std::string(20, '-') << '\n';

  double t = t0;
  double y = y0;
  int i = 0;

  // Небольшой допуск на сравнение из-за double
  const double eps = 1e-12;
  while (t <= t_end + eps) {
    std::cout << std::left << std::setw(2) << i << ' '
              << std::left << std::setw(6) << std::setprecision(2) << t << ' '
              << std::left << std::setw(10) << std::setprecision(6) << y << '\n';

    y = rk4_step(f, t, y, h);
    t = round_to(t + h, 10); // важно для идентичности шагов
    ++i;
  }

  return 0;
}
