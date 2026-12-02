#include "electronics.h"
#include <cmath>
#include <numbers>

// Component

double Component::omega = 2 * std::numbers::pi * 1000;

bool Component::setFrequency(double f) {
    double w = 2 * std::numbers::pi * f;

    if (!std::isfinite(w) || w <= 0)
        return false;

    omega = w;
    return true;
}

Component::operator double() const {
    return metric();
}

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
    if (!std::isfinite(R) || R < 0)
        this->R = 0;

    if (!std::isfinite(tol) || tol < 0)
        this->tol = 0;
}

double Resistor::metric() const { return R; }

double Resistor::tolerance() const { return tol; }

Component* Resistor::clone() const {
    return new Resistor(*this);
}

void Resistor::print(std::ostream& out) const {
    out << R << ' ' << tol;
}

void Resistor::read(std::istream& in) {
    double r, t;

    if (in >> r >> t && r >= 0 && t >= 0
        && std::isfinite(r) && std::isfinite(t)) {
        R = r;
        tol = t;
    } else {
        in.setstate(std::ios::failbit);
    }
}

// Capacitor

Capacitor::Capacitor(double C, bool polar) : C(C), polar(polar) {
    if (!std::isfinite(C) || C <= 0)
        this->C = 1;
}

double Capacitor::metric() const {
    return 1 / (omega * C);
}

bool Capacitor::isElectrolytic() const { return polar; }

Component* Capacitor::clone() const {
    return new Capacitor(*this);
}

void Capacitor::print(std::ostream& out) const {
    out << C << ' ' << int(polar);
}

void Capacitor::read(std::istream& in) {
    double c;
    int p;

    if (in >> c >> p && c > 0 && std::isfinite(c)
        && (p == 0 || p == 1)) {
        C = c;
        polar = p;
    } else {
        in.setstate(std::ios::failbit);
    }
}

// Inductor

Inductor::Inductor(double L, bool air_core)
    : L(L), air_core(air_core) {
    if (!std::isfinite(L) || L < 0)
        this->L = 0;
}

double Inductor::metric() const {
    return omega * L;
}

bool Inductor::isAirCore() const { return air_core; }

Component* Inductor::clone() const {
    return new Inductor(*this);
}

void Inductor::print(std::ostream& out) const {
    out << L << ' ' << int(air_core);
}

void Inductor::read(std::istream& in) {
    double l;
    int a;

    if (in >> l >> a && l >= 0 && std::isfinite(l)
        && (a == 0 || a == 1)) {
        L = l;
        air_core = a;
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

ComponentCollection::ComponentCollection(const ComponentCollection& other)
    : ComponentCollection() {
    for (int i = 0; i < other.size; i++)
        add(*other.components[i]);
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
    ComponentCollection temp;
    temp.components = new Component*[size + 1];

    Component* copy = c.clone();

    for (int i = 0; i < size; i++)
        temp.components[i] = components[i];

    temp.components[size] = copy;

    delete[] components;
    components = temp.components;
    temp.components = nullptr;

    size++;
}

int ComponentCollection::getSize() const {
    return size;
}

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