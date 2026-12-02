#include "electronics.h"

int main() {
    double frequency;
    Resistor resistor;
    Capacitor capacitor;
    Inductor inductor;

    std::cout << "Введите частоту (Гц):\n";

    if (!(std::cin >> frequency) || !Component::setFrequency(frequency)) {
        std::cout << "Некорректная частота\n";
        return 1;
    }

    std::cout << "Введите по порядку:\n"
              << "Сопротивление (Ом) и допуск (%):\n"
              << "Ёмкость (Ф) и полярность (0/1):\n"
              << "Индуктивность (Гн) и воздушный сердечник (0/1):\n";

    if (!(std::cin >> resistor >> capacitor >> inductor)) {
        std::cout << "Ошибка ввода\n";
        return 1;
    }

    ComponentCollection collection;
    collection.add(resistor);
    collection.add(capacitor);
    collection.add(inductor);

    std::cout << "\nКомпоненты:\n";

    for (int i = 0; i < collection.getSize(); i++) {
        const Component* component = collection[i];
        std::cout << *component << '\n';

        const Resistor* r = dynamic_cast<const Resistor*>(component);
        const Capacitor* c = dynamic_cast<const Capacitor*>(component);
        const Inductor* l = dynamic_cast<const Inductor*>(component);

        if (r) std::cout << "Допуск (%): " << r->tolerance() << '\n';
        if (c) std::cout << "Электролитический (0/1): " << c->isElectrolytic() << '\n';
        if (l) std::cout << "Воздушный сердечник (0/1): " << l->isAirCore() << '\n';
    }

    std::cout << "Суммарная метрика: " << collection.totalMetric() << '\n';
    std::cout << "Метрика резистора через double: " << double(resistor) << '\n';
    std::cout << "Равенство метрик (0/1): " << (resistor == capacitor) << '\n';

    collection.remove(0);
    std::cout << "Количество после удаления: " << collection.getSize() << '\n';
}