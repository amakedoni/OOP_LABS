#include "electronics.h"
#include <cmath>
#include <numbers>
#include <stdexcept>
#include <string>
#include <utility>

// Общие функции чтения и проверки

static bool validValue(double value) {
    return std::isfinite(value) && value >= 0;
}

static bool readName(std::istream& in, const std::string& expected) {
    in >> std::ws;
    if (in.peek() != expected[0]) return false;

    std::string name;
    in >> name;
    if (name != expected) in.setstate(std::ios::failbit);
    return true;
}

static bool readMetric(std::istream& in, bool full) {
    if (full) {
        std::string label;
        double value;
        std::getline(in >> std::ws, label, '=');
        if (label != "metric") in.setstate(std::ios::failbit);
        in >> value;
    }
    return !in.fail();
}


// Component

double Component::omega = 2 * std::numbers::pi * 1000;

bool Component::setFrequency(double frequency) {
    double value = 2 * std::numbers::pi * frequency;
    if (!std::isfinite(value) || value <= 0) return false;
    omega = value;
    return true;
}

Component::~Component() = default;

Component::operator double() const { return metric(); }

bool Component::operator==(const Component& other) const {
    return std::abs(metric() - other.metric()) < EPS;
}

std::ostream& operator<<(std::ostream& out, const Component& component) {
    component.print(out);
    return out;
}

std::istream& operator>>(std::istream& in, Component& component) {
    component.read(in);
    return in;
}


// Resistor

Resistor::Resistor() : R(0), tol(0) {}

Resistor::Resistor(double R, double tol) : R(R), tol(tol) {
    if (!validValue(R) || !validValue(tol))
        throw std::invalid_argument("Некорректные данные резистора");
}

double Resistor::metric() const { return R; }
double Resistor::tolerance() const { return tol; }
Component* Resistor::clone() const { return new Resistor(*this); }

void Resistor::print(std::ostream& out) const {
    out << "Resistor: " << R << ' ' << tol << " metric=" << metric();
}

void Resistor::read(std::istream& in) {
    Resistor temp;
    bool full = readName(in, "Resistor:");

    if (in >> temp.R >> temp.tol && readMetric(in, full)
        && validValue(temp.R) && validValue(temp.tol)) {
        *this = temp;
    } else {
        in.setstate(std::ios::failbit);
    }
}


// Capacitor

Capacitor::Capacitor() : C(1), polar(false) {}

Capacitor::Capacitor(double C, bool polar) : C(C), polar(polar) {
    if (!validValue(C) || C == 0)
        throw std::invalid_argument("Ёмкость должна быть положительной");
}

double Capacitor::metric() const { return 1 / (omega * C); }
bool Capacitor::isElectrolytic() const { return polar; }
Component* Capacitor::clone() const { return new Capacitor(*this); }

void Capacitor::print(std::ostream& out) const {
    out << "Capacitor: " << C << ' ' << int(polar)
        << " metric=" << metric();
}

void Capacitor::read(std::istream& in) {
    Capacitor temp;
    int flag;
    bool full = readName(in, "Capacitor:");

    if (in >> temp.C >> flag && readMetric(in, full)
        && validValue(temp.C) && temp.C > 0) {
        temp.polar = (flag != 0);
        *this = temp;
    } else {
        in.setstate(std::ios::failbit);
    }
}


// Inductor

Inductor::Inductor() : L(0), air_core(false) {}

Inductor::Inductor(double L, bool air_core) : L(L), air_core(air_core) {
    if (!validValue(L))
        throw std::invalid_argument("Некорректная индуктивность");
}

double Inductor::metric() const { return omega * L; }
bool Inductor::isAirCore() const { return air_core; }
Component* Inductor::clone() const { return new Inductor(*this); }

void Inductor::print(std::ostream& out) const {
    out << "Inductor: " << L << ' ' << int(air_core)
        << " metric=" << metric();
}

void Inductor::read(std::istream& in) {
    Inductor temp;
    int flag;
    bool full = readName(in, "Inductor:");

    if (in >> temp.L >> flag && readMetric(in, full)
        && validValue(temp.L)) {
        temp.air_core = (flag != 0);
        *this = temp;
    } else {
        in.setstate(std::ios::failbit);
    }
}


// ComponentCollection

ComponentCollection::ComponentCollection() = default;

ComponentCollection::~ComponentCollection() {
    for (int i = 0; i < size; i++) delete components[i];
    delete[] components;
}

void ComponentCollection::swap(ComponentCollection& other) noexcept {
    std::swap(components, other.components);
    std::swap(size, other.size);
    std::swap(capacity, other.capacity);
}

ComponentCollection::ComponentCollection(const ComponentCollection& other)
    : ComponentCollection() {
    for (int i = 0; i < other.size; i++) add(*other.components[i]);
}

ComponentCollection& ComponentCollection::operator=(const ComponentCollection& other) {
    if (this != &other) {
        ComponentCollection copy(other);
        swap(copy);
    }
    return *this;
}

ComponentCollection::ComponentCollection(ComponentCollection&& other) noexcept
    : ComponentCollection() {
    swap(other);
}

ComponentCollection& ComponentCollection::operator=(ComponentCollection&& other) noexcept {
    ComponentCollection moved(std::move(other));
    swap(moved);
    return *this;
}

void ComponentCollection::add(const Component& component) {
    if (size == capacity) {
        int newCapacity = capacity * 2 + 1;
        Component** newComponents = new Component*[newCapacity];

        for (int i = 0; i < size; i++) newComponents[i] = components[i];

        delete[] components;
        components = newComponents;
        capacity = newCapacity;
    }

    components[size] = component.clone();
    size++;
}

void ComponentCollection::remove(int index) {
    if (index < 0 || index >= size) return;

    delete components[index];

    for (int i = index; i < size - 1; i++)
        components[i] = components[i + 1];

    size--;
    components[size] = nullptr;
}

int ComponentCollection::getSize() const { return size; }

const Component* ComponentCollection::operator[](int index) const {
    if (index < 0 || index >= size) return nullptr;
    return components[index];
}

double ComponentCollection::totalMetric() const {
    double total = 0;
    for (int i = 0; i < size; i++) total += components[i]->metric();
    return total;
}