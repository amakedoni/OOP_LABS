#include <gtest/gtest.h>
#include <sstream>
#include <stdexcept>
#include <utility>
#include "electronics.h"

TEST(MetricTest, Resistor) {
    Resistor r(100, 5);
    EXPECT_NEAR(r.metric(), 100, EPS);
}

TEST(MetricTest, Capacitor) {
    Component::setFrequency(1000);
    Capacitor c(0.000001, true);
    EXPECT_NEAR(c.metric(), 159.1549430919, EPS);
}

TEST(MetricTest, Inductor) {
    Component::setFrequency(1000);
    Inductor l(0.01, true);
    EXPECT_NEAR(l.metric(), 62.8318530718, EPS);
}

TEST(TypeTest, Resistor) {
    Resistor r(100, 5);
    Component* component = &r;
    Resistor* ptr = dynamic_cast<Resistor*>(component);

    ASSERT_NE(ptr, nullptr);
    EXPECT_NEAR(ptr->tolerance(), 5, EPS);
}

TEST(TypeTest, Capacitor) {
    Capacitor c(0.000001, true);
    Component* component = &c;
    Capacitor* ptr = dynamic_cast<Capacitor*>(component);

    ASSERT_NE(ptr, nullptr);
    EXPECT_TRUE(ptr->isElectrolytic());
}

TEST(TypeTest, Inductor) {
    Inductor l(0.01, false);
    Component* component = &l;
    Inductor* ptr = dynamic_cast<Inductor*>(component);

    ASSERT_NE(ptr, nullptr);
    EXPECT_FALSE(ptr->isAirCore());
}

TEST(TypeTest, IncorrectCast) {
    Resistor r;
    Component* component = &r;

    EXPECT_EQ(dynamic_cast<Capacitor*>(component), nullptr);
}

TEST(CollectionTest, TotalMetric) {
    Component::setFrequency(1000);

    ComponentCollection collection;
    collection.add(Resistor(100, 5));
    collection.add(Capacitor(0.000001, true));
    collection.add(Inductor(0.01, true));

    EXPECT_EQ(collection.getSize(), 3);
    EXPECT_NEAR(collection.totalMetric(), 321.9867961637, EPS);
}

TEST(CollectionTest, Empty) {
    ComponentCollection collection;

    EXPECT_EQ(collection.getSize(), 0);
    EXPECT_NEAR(collection.totalMetric(), 0, EPS);
    EXPECT_EQ(collection[0], nullptr);
}

TEST(StreamTest, Output) {
    Resistor r(100, 5);

    std::ostringstream out;
    out << r;

    EXPECT_EQ(out.str(), "Resistor: 100 5 metric=100");
}

TEST(StreamTest, Input) {
    Component::setFrequency(1000);
    Capacitor c;

    std::istringstream in("0.000001 1");
    in >> c;

    EXPECT_FALSE(in.fail());
    EXPECT_NEAR(c.metric(), 159.1549430919, EPS);
}

TEST(StreamTest, SymmetricInputOutput) {
    Component::setFrequency(1000);
    Inductor l(0.01, true);

    std::stringstream stream;
    stream << l;

    Inductor copy;
    stream >> copy;

    EXPECT_FALSE(stream.fail());
    EXPECT_TRUE(l == copy);
}

TEST(OperatorTest, Equality) {
    Resistor first(100, 5);
    Resistor second(100, 10);
    Resistor third(200, 5);

    EXPECT_TRUE(first == second);
    EXPECT_FALSE(first == third);
}

TEST(OperatorTest, DoubleConversion) {
    Resistor r(100, 5);
    double value = r;

    EXPECT_NEAR(value, 100, EPS);
}

TEST(BoundaryTest, InvalidValues) {
    EXPECT_THROW(Resistor(-1, 5), std::invalid_argument);
    EXPECT_THROW(Resistor(100, -1), std::invalid_argument);
    EXPECT_THROW(Capacitor(0, true), std::invalid_argument);
    EXPECT_THROW(Capacitor(-1, false), std::invalid_argument);
    EXPECT_THROW(Inductor(-1, false), std::invalid_argument);
    EXPECT_FALSE(Component::setFrequency(0));
}

TEST(BoundaryTest, ZeroValues) {
    Resistor r(0, 0);
    Inductor l(0, false);

    EXPECT_NEAR(r.metric(), 0, EPS);
    EXPECT_NEAR(l.metric(), 0, EPS);
}

TEST(BoundaryTest, InvalidInput) {
    Resistor r(100, 5);

    std::istringstream in("-10 5");
    in >> r;

    EXPECT_TRUE(in.fail());
    EXPECT_NEAR(r.metric(), 100, EPS);
}

TEST(CollectionTest, Remove) {
    ComponentCollection collection;
    collection.add(Resistor(100, 5));
    collection.add(Resistor(200, 5));

    collection.remove(0);

    EXPECT_EQ(collection.getSize(), 1);
    EXPECT_NEAR(collection.totalMetric(), 200, EPS);
}

TEST(CollectionTest, CopyConstructor) {
    ComponentCollection first;
    first.add(Resistor(100, 5));

    ComponentCollection second(first);

    EXPECT_NE(first[0], second[0]);

    first.remove(0);

    EXPECT_NEAR(second.totalMetric(), 100, EPS);
}

TEST(CollectionTest, CopyAssignment) {
    ComponentCollection first;
    ComponentCollection second;

    first.add(Resistor(100, 5));
    second.add(Resistor(200, 5));

    second = first;

    EXPECT_NE(first[0], second[0]);

    first.remove(0);

    EXPECT_NEAR(second.totalMetric(), 100, EPS);
}

TEST(CollectionTest, MoveConstructor) {
    ComponentCollection first;
    first.add(Resistor(100, 5));

    ComponentCollection second(std::move(first));

    EXPECT_EQ(first.getSize(), 0);
    EXPECT_NEAR(second.totalMetric(), 100, EPS);
}

TEST(CollectionTest, MoveAssignment) {
    ComponentCollection first;
    ComponentCollection second;

    first.add(Resistor(100, 5));
    second.add(Resistor(200, 5));

    second = std::move(first);

    EXPECT_EQ(first.getSize(), 0);
    EXPECT_NEAR(second.totalMetric(), 100, EPS);
}

TEST(MemoryTest, DeleteThroughBasePointer) {
    Component* r = new Resistor();
    Component* c = new Capacitor();
    Component* l = new Inductor();

    delete r;
    delete c;
    delete l;

    SUCCEED();
}

TEST(MetricTest, FrequencyChange) {
    Component::setFrequency(1000);

    Inductor l(0.01, true);
    Capacitor c(0.000001, true);

    double oldL = l.metric();
    double oldC = c.metric();

    Component::setFrequency(2000);

    EXPECT_NEAR(l.metric(), 2 * oldL, EPS);
    EXPECT_NEAR(c.metric(), oldC / 2, EPS);

    Component::setFrequency(1000);
}