#!/usr/bin/env python3
"""
Численное интегрирование методом Рунге–Кутты 4-го порядка
с идентичным форматом вывода таблицы (i, t, y).
"""
from typing import Callable


def rk4_step(derivative: Callable[[float, float], float], t: float, y: float, h: float) -> float:
    """Выполняет один шаг RK4 для уравнения y' = f(t, y)."""
    k1 = derivative(t, y)
    k2 = derivative(t + h / 2.0, y + (h / 2.0) * k1)
    k3 = derivative(t + h / 2.0, y + (h / 2.0) * k2)
    k4 = derivative(t + h, y + h * k3)
    return y + (h / 6.0) * (k1 + 2.0 * k2 + 2.0 * k3 + k4)


def main() -> None:
    # Тот же интерфейс ввода, что и в примере
    t0 = float(input("t0: "))
    t_end = float(input("t_end: "))
    y0 = float(input("y0: "))
    h = float(input("h: "))

    # Целевая функция из постановки (пример): y' = t^3
    def f(t: float, y: float) -> float:  # noqa: ARG001 - аргумент y оставлен для совместимости сигнатуры
        return t * t * t

    print(f"\n{'i':<2} {'t':<6} {'y':<10}")
    print("-" * 20)

    t = t0
    y = y0
    i = 0
    while t <= t_end:
        print(f"{i:<2} {t:<6.2f} {y:<10.6f}")
        y = rk4_step(f, t, y, h)
        t = round(t + h, 10)  # важно для точного шага и идентичного вывода
        i += 1


if __name__ == "__main__":
    main()
