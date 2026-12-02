#include "electronics.h"
#include <gtest/gtest.h>
#include <sstream>
#include <utility>

TEST(ComponentTest, Metrics) {
    Component::setFrequency(1000);

    EXPECT_DOUBLE_EQ(Resistor(100, 5).metric(), 100);
    EXPECT_NEAR(Capacitor(1e-6, true).metric(), 159.154943, 1e-6);
    EXPECT_NEAR(Inductor(0.01, true).metric(), 62.831853, 1e-6);
}

TEST(ComponentTest, Frequency) {
    Inductor l(1);

    Component::setFrequency(1000);
    double m = l.metric();

    Component::setFrequency(2000);
    EXPECT_DOUBLE_EQ(l.metric(), m * 2);

    Component::setFrequency(1000);
}

TEST(ComponentTest, DynamicCast) {
    ComponentCollection a;

    a.add(Resistor(100, 5));
    a.add(Capacitor(1e-6, true));
    a.add(Inductor(0.01, true));

    const Resistor* r = dynamic_cast<const Resistor*>(a[0]);
    const Capacitor* c = dynamic_cast<const Capacitor*>(a[1]);
    const Inductor* l = dynamic_cast<const Inductor*>(a[2]);

    ASSERT_NE(r, nullptr);
    ASSERT_NE(c, nullptr);
    ASSERT_NE(l, nullptr);

    EXPECT_DOUBLE_EQ(r->tolerance(), 5);
    EXPECT_TRUE(c->isElectrolytic());
    EXPECT_TRUE(l->isAirCore());

    EXPECT_EQ(dynamic_cast<const Capacitor*>(a[0]), nullptr);
}

TEST(ComponentTest, Collection) {
    Component::setFrequency(1000);

    ComponentCollection a;
    a.add(Resistor(100, 5));
    a.add(Capacitor(1e-6, true));
    a.add(Inductor(0.01, true));

    EXPECT_EQ(a.getSize(), 3);
    EXPECT_NEAR(a.totalMetric(), 321.986796, 1e-6);
}

TEST(ComponentTest, Streams) {
    Component::setFrequency(1000);

    Resistor r(100, 5), r2;
    Capacitor c(1e-6, true), c2;
    Inductor l(0.01, true), l2;

    std::stringstream s;

    s << r << '\n' << c << '\n' << l;
    s >> r2 >> c2 >> l2;

    ASSERT_FALSE(s.fail());

    EXPECT_TRUE(r == r2);
    EXPECT_TRUE(c == c2);
    EXPECT_TRUE(l == l2);

    EXPECT_DOUBLE_EQ(r2.tolerance(), 5);
    EXPECT_TRUE(c2.isElectrolytic());
    EXPECT_TRUE(l2.isAirCore());
}

TEST(ComponentTest, Equality) {
    EXPECT_TRUE(Resistor(100, 5) == Resistor(100, 10));
    EXPECT_FALSE(Resistor(100, 5) == Resistor(200, 5));
}

TEST(ComponentTest, Conversion) {
    Resistor r(100, 5);
    EXPECT_DOUBLE_EQ(double(r), 100);
}

TEST(ComponentTest, Boundaries) {
    Component::setFrequency(1000);

    EXPECT_DOUBLE_EQ(Resistor(0, 0).metric(), 0);
    EXPECT_DOUBLE_EQ(Inductor(0).metric(), 0);

    EXPECT_DOUBLE_EQ(Resistor(-1, 5).metric(), 0);
    EXPECT_DOUBLE_EQ(Resistor(100, -5).tolerance(), 0);
    EXPECT_DOUBLE_EQ(Capacitor(0).metric(), Capacitor(1).metric());
    EXPECT_DOUBLE_EQ(Inductor(-1).metric(), 0);

    EXPECT_FALSE(Component::setFrequency(0));
    EXPECT_FALSE(Component::setFrequency(-100));

    ComponentCollection a;

    EXPECT_EQ(a.getSize(), 0);
    EXPECT_DOUBLE_EQ(a.totalMetric(), 0);
    EXPECT_EQ(a[0], nullptr);
}

TEST(ComponentTest, InvalidInput) {
    Resistor r(100, 5);
    Capacitor c;
    Inductor l;

    std::stringstream s1("-1 5");
    std::stringstream s2("0 1");
    std::stringstream s3("0.01 2");

    s1 >> r;
    s2 >> c;
    s3 >> l;

    EXPECT_TRUE(s1.fail());
    EXPECT_TRUE(s2.fail());
    EXPECT_TRUE(s3.fail());

    EXPECT_DOUBLE_EQ(r.metric(), 100);
}

TEST(ComponentTest, Copy) {
    ComponentCollection a;
    a.add(Resistor(100, 5));

    ComponentCollection b(a), c;
    c = a;

    EXPECT_NE(a[0], b[0]);
    EXPECT_NE(a[0], c[0]);

    EXPECT_DOUBLE_EQ(b.totalMetric(), 100);
    EXPECT_DOUBLE_EQ(c.totalMetric(), 100);
}

TEST(ComponentTest, Move) {
    ComponentCollection a;
    a.add(Resistor(100, 5));

    ComponentCollection b(std::move(a)), c;
    c.add(Resistor(200, 5));
    c = std::move(b);

    EXPECT_EQ(a.getSize(), 0);
    EXPECT_EQ(b.getSize(), 0);
    EXPECT_DOUBLE_EQ(c.totalMetric(), 100);
}

TEST(ComponentTest, VirtualDestructor) {
    Component* r = new Resistor(100, 5);
    Component* c = new Capacitor(1e-6, true);
    Component* l = new Inductor(0.01, true);

    delete r;
    delete c;
    delete l;
}