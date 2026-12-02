#include "flight.h"
#include <iostream>

int main() {
    Tree tree;
    tree.insert(Flight(600, "SU103", "Москва", 7000));
    tree.insert(Flight(480, "SU101", "Москва", 5000));
    tree.insert(Flight(780, "SU105", "Сочи", 9000));
    tree.insert(Flight(540, "SU102", "Казань", 6500));
    tree.insert(Flight(720, "SU104", "Москва", 8000));
    tree.insert(Flight(840, "SU106", "Москва", 6000));

    AllCriterion all;
    std::cout << "Обход:\n";
    tree.select(all).print();

    FlightCriterion criterion(480, 780, "Москва");
    Selection result = tree.select(criterion);
    std::cout << "Выборка:\n";
    result.print();

    tree.remove(Flight(600));
    std::cout << "После удаления:\n";
    result.print();
}
