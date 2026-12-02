#include "electronics.h"
#include <cmath>
#include <numbers>
#include <stdexcept>
#include <string>

// Component

double Component::omega = 2 * std::numbers::pi * 1000;

void Component::setFrequency(double f) {
    double w = 2 * std::numbers::pi * f;
    if (!std::isfinite(w) || w <= 0)
        throw std::invalid_argument("Некорректная частота");
    omega = w;
}

Component::operator double() const { return metric(); }

bool Component::operator==(const Component& other) const {
    return std::abs(metric() - other.metric()) < 1e-6;
}

std::ostream& operator<<(std::ostream& out, const Component& c) {
    c.print(out);
    return out;
}

std::istream& operator>>(std::istream& in, Component& c) {
    c.read(in);
    return in;
}

// Resistor

Resistor::Resistor(double R, double tol) : R(R), tol(tol) {
    if (!std::isfinite(R) || !std::isfinite(tol) || R < 0 || tol < 0)
        throw std::invalid_argument("Некорректный резистор");
}

double Resistor::metric() const { return R; }

double Resistor::tolerance() const { return tol; }

Component* Resistor::clone() const { return new Resistor(*this); }

void Resistor::print(std::ostream& out) const {
    out << "Resistor: " << R << ' ' << tol << ' ' << metric();
}

void Resistor::read(std::istream& in) {
    std::string name;
    double r, t, m;

    if (in >> name >> r >> t >> m && name == "Resistor:"
        && std::isfinite(r) && std::isfinite(t) && r >= 0 && t >= 0) {
        R = r;
        tol = t;
    } else {
        in.setstate(std::ios::failbit);
    }
}

// Capacitor

Capacitor::Capacitor(double C, bool polar) : C(C), polar(polar) {
    if (!std::isfinite(C) || C <= 0)
        throw std::invalid_argument("Некорректная ёмкость");
}

double Capacitor::metric() const { return 1 / (omega * C); }

bool Capacitor::isElectrolytic() const { return polar; }

Component* Capacitor::clone() const { return new Capacitor(*this); }

void Capacitor::print(std::ostream& out) const {
    out << "Capacitor: " << C << ' ' << int(polar) << ' ' << metric();
}

void Capacitor::read(std::istream& in) {
    std::string name;
    double c, m;
    int p;

    if (in >> name >> c >> p >> m && name == "Capacitor:"
        && std::isfinite(c) && c > 0) {
        C = c;
        polar = (p != 0);
    } else {
        in.setstate(std::ios::failbit);
    }
}

// Inductor

Inductor::Inductor(double L, bool air_core) : L(L), air_core(air_core) {
    if (!std::isfinite(L) || L < 0)
        throw std::invalid_argument("Некорректная индуктивность");
}

double Inductor::metric() const { return omega * L; }

bool Inductor::isAirCore() const { return air_core; }

Component* Inductor::clone() const { return new Inductor(*this); }

void Inductor::print(std::ostream& out) const {
    out << "Inductor: " << L << ' ' << int(air_core) << ' ' << metric();
}

void Inductor::read(std::istream& in) {
    std::string name;
    double l, m;
    int a;

    if (in >> name >> l >> a >> m && name == "Inductor:"
        && std::isfinite(l) && l >= 0) {
        L = l;
        air_core = (a != 0);
    } else {
        in.setstate(std::ios::failbit);
    }
}

// ComponentCollection

void ComponentCollection::clear() {
    for (int i = 0; i < size; i++)
        delete components[i];

    delete[] components;
    components = nullptr;
    size = 0;
}

ComponentCollection::~ComponentCollection() {
    clear();
}

ComponentCollection::ComponentCollection(const ComponentCollection& other) {
    try {
        for (int i = 0; i < other.size; i++)
            add(*other.components[i]);
    } catch (...) {
        clear();
        throw;
    }
}

ComponentCollection& ComponentCollection::operator=(const ComponentCollection& other) {
    if (this != &other) {
        clear();

        for (int i = 0; i < other.size; i++)
            add(*other.components[i]);
    }
    return *this;
}

ComponentCollection::ComponentCollection(ComponentCollection&& other) noexcept {
    components = other.components;
    size = other.size;

    other.components = nullptr;
    other.size = 0;
}

ComponentCollection& ComponentCollection::operator=(ComponentCollection&& other) noexcept {
    if (this != &other) {
        clear();

        components = other.components;
        size = other.size;

        other.components = nullptr;
        other.size = 0;
    }
    return *this;
}

void ComponentCollection::add(const Component& c) {
    Component** arr = new Component*[size + 1];

    for (int i = 0; i < size; i++)
        arr[i] = components[i];

    try {
        arr[size] = c.clone();
    } catch (...) {
        delete[] arr;
        throw;
    }

    delete[] components;
    components = arr;
    size++;
}

int ComponentCollection::getSize() const { return size; }

const Component* ComponentCollection::operator[](int i) const {
    if (i < 0 || i >= size)
        return nullptr;
    return components[i];
}

double ComponentCollection::totalMetric() const {
    double sum = 0;

    for (int i = 0; i < size; i++)
        sum += components[i]->metric();

    return sum;
}