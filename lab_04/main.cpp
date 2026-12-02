#include "electronics.h"
#include <stdexcept>

int main() {
    double f;
    Resistor r;
    Capacitor c;
    Inductor l;

    std::cout << "Введите частоту:\n";
    if (!(std::cin >> f))
        return 1;

    try {
        Component::setFrequency(f);
    } catch (const std::invalid_argument& e) {
        std::cout << e.what() << '\n';
        return 1;
    }

    std::cout << "Введите компоненты:\n"
              << "Resistor: R tol metric\n"
              << "Capacitor: C polar metric\n"
              << "Inductor: L air_core metric\n";

    if (!(std::cin >> r >> c >> l)) {
        std::cout << "Ошибка ввода\n";
        return 1;
    }

    ComponentCollection collection;

    collection.add(r);
    collection.add(c);
    collection.add(l);

    for (int i = 0; i < collection.getSize(); i++) {
        const Component* p = collection[i];

        std::cout << *p << '\n';

        if (const Resistor* r = dynamic_cast<const Resistor*>(p))
            std::cout << "Допуск: " << r->tolerance() << '\n';

        if (const Capacitor* c = dynamic_cast<const Capacitor*>(p))
            std::cout << "Электролитический: " << c->isElectrolytic() << '\n';

        if (const Inductor* l = dynamic_cast<const Inductor*>(p))
            std::cout << "Воздушный сердечник: " << l->isAirCore() << '\n';
    }

    std::cout << "Сумма метрик: " << collection.totalMetric() << '\n';
    std::cout << "Приведение к double: " << double(r) << '\n';
    std::cout << "Равенство метрик: " << (r == c) << '\n';
}