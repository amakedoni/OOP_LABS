#ifndef FLIGHT_H
#define FLIGHT_H

#include <cstddef>
#include <memory>
#include <string>

class Flight {
    int time, price;
    std::string number, city;
    static int count;
public:
    explicit Flight(int time, const std::string& number = "",
                    const std::string& city = "", int price = 0);
    Flight(const Flight& other);
    Flight& operator=(const Flight&) = delete;
    ~Flight();
    bool operator<(const Flight& other) const;
    bool operator==(const Flight& other) const;
    int getTime() const;
    const std::string& getCity() const;
    static int getCount();
    void print() const;
};

class Criterion {
public:
    virtual ~Criterion();
    virtual bool check(const Flight& flight) const = 0;
};

class FlightCriterion : public Criterion {
    int lo, hi;
    std::string city;
public:
    FlightCriterion(int lo, int hi, const std::string& city);
    bool check(const Flight& flight) const override;
};

class AllCriterion : public Criterion {
public:
    bool check(const Flight&) const override;
};

class Selection {
    std::unique_ptr<std::weak_ptr<Flight>[]> data;
    std::size_t length = 0, capacity = 0;
public:
    Selection();
    ~Selection();
    Selection(const Selection& other);
    Selection& operator=(const Selection& other);
    Selection(Selection&& other) noexcept;
    Selection& operator=(Selection&& other) noexcept;
    void add(std::weak_ptr<Flight> flight);
    std::size_t size() const;
    std::size_t getCapacity() const;
    bool empty() const;
    std::weak_ptr<Flight> operator[](std::size_t index) const;
    void print() const;
};

class Tree {
    struct Node;
    std::unique_ptr<Node> root;
    std::size_t length = 0;
    bool insertNode(std::unique_ptr<Node>& node, const Flight& flight);
    bool removeNode(std::unique_ptr<Node>& node, const Flight& flight);
    int nodeHeight(const Node* node) const;
    void walk(const Node* node, const Criterion& criterion,
              Selection& result, bool reverse) const;
public:
    Tree();
    ~Tree();
    Tree(const Tree&) = delete;
    Tree& operator=(const Tree&) = delete;
    Tree(Tree&& other) noexcept;
    Tree& operator=(Tree&& other) noexcept;
    bool insert(const Flight& flight);
    bool remove(const Flight& flight);
    std::weak_ptr<Flight> find(const Flight& flight) const;
    std::size_t size() const;
    int height() const;
    Selection select(const Criterion& criterion, bool reverse = false) const;
};
#endif
