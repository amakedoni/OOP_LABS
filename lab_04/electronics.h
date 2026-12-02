#ifndef ELECTRONICS_H
#define ELECTRONICS_H

#include <iostream>

const double EPS = 1e-6;

class Component {
protected:
    static double omega;

public:
    static bool setFrequency(double frequency);

    virtual ~Component();
    virtual double metric() const = 0;
    virtual void print(std::ostream& out) const = 0;
    virtual void read(std::istream& in) = 0;
    virtual Component* clone() const = 0;

    operator double() const;
    bool operator==(const Component& other) const;
};

std::ostream& operator<<(std::ostream& out, const Component& component);
std::istream& operator>>(std::istream& in, Component& component);


class Resistor : public Component {
private:
    double R, tol;

public:
    Resistor();
    Resistor(double R, double tol);

    double metric() const override;
    void print(std::ostream& out) const override;
    void read(std::istream& in) override;
    Component* clone() const override;
    double tolerance() const;
};


class Capacitor : public Component {
private:
    double C;
    bool polar;

public:
    Capacitor();
    Capacitor(double C, bool polar);

    double metric() const override;
    void print(std::ostream& out) const override;
    void read(std::istream& in) override;
    Component* clone() const override;
    bool isElectrolytic() const;
};


class Inductor : public Component {
private:
    double L;
    bool air_core;

public:
    Inductor();
    Inductor(double L, bool air_core);

    double metric() const override;
    void print(std::ostream& out) const override;
    void read(std::istream& in) override;
    Component* clone() const override;
    bool isAirCore() const;
};


class ComponentCollection {
private:
    Component** components = nullptr;
    int size = 0;
    int capacity = 0;

    void swap(ComponentCollection& other) noexcept;

public:
    ComponentCollection();
    ~ComponentCollection();

    ComponentCollection(const ComponentCollection& other);
    ComponentCollection& operator=(const ComponentCollection& other);

    ComponentCollection(ComponentCollection&& other) noexcept;
    ComponentCollection& operator=(ComponentCollection&& other) noexcept;

    void add(const Component& component);
    void remove(int index);
    int getSize() const;
    const Component* operator[](int index) const;
    double totalMetric() const;
};

#endif