#pragma once
#include <iostream>

class Component {
protected:
    static double omega;

public:
    static void setFrequency(double f);
    virtual ~Component() = default;

    virtual double metric() const = 0;
    virtual void print(std::ostream& out) const = 0;
    virtual void read(std::istream& in) = 0;
    virtual Component* clone() const = 0;

    operator double() const;
    bool operator==(const Component& other) const;
};

std::ostream& operator<<(std::ostream& out, const Component& c);
std::istream& operator>>(std::istream& in, Component& c);

class Resistor : public Component {
    double R, tol;

public:
    Resistor(double R = 0, double tol = 0);
    double metric() const override;
    void print(std::ostream& out) const override;
    void read(std::istream& in) override;
    Component* clone() const override;
    double tolerance() const;
};

class Capacitor : public Component {
    double C;
    bool polar;

public:
    Capacitor(double C = 1, bool polar = false);
    double metric() const override;
    void print(std::ostream& out) const override;
    void read(std::istream& in) override;
    Component* clone() const override;
    bool isElectrolytic() const;
};

class Inductor : public Component {
    double L;
    bool air_core;

public:
    Inductor(double L = 0, bool air_core = false);
    double metric() const override;
    void print(std::ostream& out) const override;
    void read(std::istream& in) override;
    Component* clone() const override;
    bool isAirCore() const;
};

class ComponentCollection {
    Component** components = nullptr;
    int size = 0;

    void clear();

public:
    ComponentCollection() = default;
    ~ComponentCollection();

    ComponentCollection(const ComponentCollection& other);
    ComponentCollection& operator=(const ComponentCollection& other);
    ComponentCollection(ComponentCollection&& other) noexcept;
    ComponentCollection& operator=(ComponentCollection&& other) noexcept;

    void add(const Component& c);
    int getSize() const;
    const Component* operator[](int i) const;
    double totalMetric() const;
};