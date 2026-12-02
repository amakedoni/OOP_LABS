#include "electronics.h"

int main() {
    double f;
    Resistor r;
    Capacitor c;
    Inductor l;

    std::cout << "Введите частоту (Гц): ";

    if (!(std::cin >> f) || !Component::setFrequency(f)) {
        std::cout << "Некорректная частота\n";
        return 1;
    }

    std::cout << "Введите сопротивление (Ом) и допуск (%): ";
    if (!(std::cin >> r)) {
        std::cout << "Ошибка ввода резистора\n";
        return 1;
    }

    std::cout << "Введите ёмкость (Ф) и полярность (0/1): ";
    if (!(std::cin >> c)) {
        std::cout << "Ошибка ввода конденсатора\n";
        return 1;
    }

    std::cout << "Введите индуктивность (Гн) и воздушный сердечник (0/1): ";
    if (!(std::cin >> l)) {
        std::cout << "Ошибка ввода катушки\n";
        return 1;
    }

    ComponentCollection collection;

    collection.add(r);
    collection.add(c);
    collection.add(l);

    std::cout << "\nРезультаты:\n";

    for (int i = 0; i < collection.getSize(); i++) {
        const Component* p = collection[i];

        if (const Resistor* r = dynamic_cast<const Resistor*>(p)) {
            std::cout << "Резистор: " << *r << '\n';
            std::cout << "Допуск: " << r->tolerance() << "%\n";
        }

        if (const Capacitor* c = dynamic_cast<const Capacitor*>(p)) {
            std::cout << "Конденсатор: " << *c << '\n';
            std::cout << "Электролитический: " << c->isElectrolytic() << '\n';
        }

        if (const Inductor* l = dynamic_cast<const Inductor*>(p)) {
            std::cout << "Катушка: " << *l << '\n';
            std::cout << "Воздушный сердечник: " << l->isAirCore() << '\n';
        }

        std::cout << "Метрика: " << p->metric() << " Ом\n\n";
    }

    std::cout << "Сумма метрик: " << collection.totalMetric() << '\n';
    std::cout << "Приведение к double: " << double(r) << '\n';
    std::cout << "Равенство метрик: " << (r == c) << '\n';
}