#include "flight.h"
#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <utility>

// Flight
int Flight::count = 0;

Flight::Flight(int time, const std::string& number,
               const std::string& city, int price)
    : time(time), price(price), number(number), city(city) {
    if (time < 0 || time >= 1440 || price < 0)
        throw std::invalid_argument("Некорректные данные рейса");
    count++;
}

Flight::Flight(const Flight& other)
    : time(other.time), price(other.price), number(other.number), city(other.city) {
    count++;
}

Flight::~Flight() { count--; }
bool Flight::operator<(const Flight& other) const { return time < other.time; }
bool Flight::operator==(const Flight& other) const { return time == other.time; }
int Flight::getTime() const { return time; }
const std::string& Flight::getCity() const { return city; }
int Flight::getCount() { return count; }

void Flight::print() const {
    std::cout << number << ' ' << city << ' ' << time << ' ' << price << '\n';
}

// Критерии
Criterion::~Criterion() = default;
FlightCriterion::FlightCriterion(int lo, int hi, const std::string& city)
    : lo(lo), hi(hi), city(city) {}

bool FlightCriterion::check(const Flight& flight) const {
    return lo <= flight.getTime() && flight.getTime() < hi && flight.getCity() == city;
}

bool AllCriterion::check(const Flight&) const { return true; }

// Selection
Selection::Selection() = default;
Selection::~Selection() = default;

Selection::Selection(const Selection& other)
    : length(other.length), capacity(other.capacity) {
    if (capacity > 0) {
        data = std::make_unique<std::weak_ptr<Flight>[]>(capacity);
        std::copy_n(other.data.get(), length, data.get());
    }
}

Selection& Selection::operator=(const Selection& other) {
    if (this != &other) {
        Selection copy(other);
        *this = std::move(copy);
    }
    return *this;
}

Selection::Selection(Selection&& other) noexcept { *this = std::move(other); }

Selection& Selection::operator=(Selection&& other) noexcept {
    if (this != &other) {
        data = std::move(other.data);
        length = other.length;
        capacity = other.capacity;
        other.length = other.capacity = 0;
    }
    return *this;
}

void Selection::add(std::weak_ptr<Flight> flight) {
    if (length == capacity) {
        std::size_t next = capacity == 0 ? 1 : capacity * 2;
        auto buffer = std::make_unique<std::weak_ptr<Flight>[]>(next);
        if (length > 0) std::copy_n(data.get(), length, buffer.get());
        data = std::move(buffer);
        capacity = next;
    }
    data[length] = flight;
    length++;
}

std::size_t Selection::size() const { return length; }
std::size_t Selection::getCapacity() const { return capacity; }
bool Selection::empty() const { return length == 0; }

std::weak_ptr<Flight> Selection::operator[](std::size_t index) const {
    if (index >= length) throw std::out_of_range("Неверный индекс");
    return data[index];
}

void Selection::print() const {
    std::cout << length << '\n';
    for (std::size_t i = 0; i < length; i++) {
        auto flight = data[i].lock();
        if (flight) flight->print();
        else std::cout << "[Истекшая ссылка]\n";
    }
}

// Tree
struct Tree::Node {
    std::shared_ptr<Flight> flight;
    std::unique_ptr<Node> left, right;
    explicit Node(const Flight& value) : flight(std::make_shared<Flight>(value)) {}
};

Tree::Tree() = default;
Tree::~Tree() = default;
Tree::Tree(Tree&& other) noexcept { *this = std::move(other); }

Tree& Tree::operator=(Tree&& other) noexcept {
    if (this != &other) {
        root = std::move(other.root);
        length = other.length;
        other.length = 0;
    }
    return *this;
}

bool Tree::insertNode(std::unique_ptr<Node>& node, const Flight& flight) {
    if (!node) {
        node = std::make_unique<Node>(flight);
        length++;
        return true;
    }
    if (flight == *node->flight) return false;
    if (flight < *node->flight) return insertNode(node->left, flight);
    return insertNode(node->right, flight);
}

bool Tree::insert(const Flight& flight) { return insertNode(root, flight); }

std::weak_ptr<Flight> Tree::find(const Flight& flight) const {
    const Node* node = root.get();
    while (node) {
        if (flight == *node->flight) return node->flight;
        node = flight < *node->flight ? node->left.get() : node->right.get();
    }
    return {};
}

bool Tree::removeNode(std::unique_ptr<Node>& node, const Flight& flight) {
    if (!node) return false;
    if (flight < *node->flight) return removeNode(node->left, flight);
    if (*node->flight < flight) return removeNode(node->right, flight);

    if (!node->left || !node->right) {
        // Сначала забираем ребенка, затем уничтожаем старый узел.
        auto child = node->left ? std::move(node->left) : std::move(node->right);
        node = std::move(child);
        length--;
        return true;
    }

    Node* successor = node->right.get();
    while (successor->left) successor = successor->left.get();
    node->flight = successor->flight;
    return removeNode(node->right, *node->flight);
}

bool Tree::remove(const Flight& flight) { return removeNode(root, flight); }
std::size_t Tree::size() const { return length; }

int Tree::nodeHeight(const Node* node) const {
    if (!node) return 0;
    return 1 + std::max(nodeHeight(node->left.get()), nodeHeight(node->right.get()));
}

int Tree::height() const { return nodeHeight(root.get()); }

void Tree::walk(const Node* node, const Criterion& criterion,
                Selection& result, bool reverse) const {
    if (!node) return;
    const Node* first = reverse ? node->right.get() : node->left.get();
    const Node* second = reverse ? node->left.get() : node->right.get();
    walk(first, criterion, result, reverse);
    if (criterion.check(*node->flight)) result.add(node->flight);
    walk(second, criterion, result, reverse);
}

Selection Tree::select(const Criterion& criterion, bool reverse) const {
    Selection result;
    walk(root.get(), criterion, result, reverse);
    return result;
}
