#include <gtest/gtest.h>
#include "BookSet.h"
#include <sstream>
#include <cstdio>
#include <utility>

using namespace std;

TEST(BookSetTest, Empty) {
    BookSet a;
    EXPECT_EQ(a.size(), 0);
    EXPECT_TRUE(a.empty());
    EXPECT_FALSE(a.contains(Book("A", 2000)));
}

TEST(BookSetTest, Add) {
    BookSet a;
    Book book("A", 2000);
    EXPECT_TRUE(a.add(book));
    EXPECT_FALSE(a.add(book));
    EXPECT_EQ(a.size(), 1);
}

TEST(BookSetTest, Remove) {
    BookSet a;
    Book book("A", 2000);
    a += book;
    EXPECT_TRUE(a.remove(book));
    EXPECT_FALSE(a.remove(book));
    EXPECT_TRUE(a.empty());
}

TEST(BookSetTest, Contains) {
    BookSet a;
    Book book("A", 2000);
    a += book;
    EXPECT_TRUE(a.contains(book));
    EXPECT_TRUE(a(book));
    a -= book;
    EXPECT_FALSE(a(book));
}

TEST(BookSetTest, Copy) {
    BookSet a, c;
    a.add(Book("A", 2000));
    BookSet b = a;
    b.add(Book("B", 2001));
    EXPECT_EQ(a.size(), 1);
    EXPECT_EQ(b.size(), 2);

    c = a;
    c.remove(Book("A", 2000));
    EXPECT_EQ(a.size(), 1);
    EXPECT_TRUE(c.empty());
}

TEST(BookSetTest, Move) {
    BookSet a, c;
    a.add(Book("A", 2000));
    BookSet b = std::move(a);
    EXPECT_TRUE(a.empty());
    EXPECT_EQ(b.size(), 1);

    c = std::move(b);
    EXPECT_TRUE(b.empty());
    EXPECT_EQ(c.size(), 1);
}

TEST(BookSetTest, Operations) {
    BookSet a, b;
    Book x("A", 2000), y("B", 2000), z("C", 2000);

    a += x;
    a += y;
    b += y;
    b += z;

    BookSet result = a | b;
    EXPECT_EQ(result.size(), 3);
    EXPECT_TRUE(result(x));
    EXPECT_TRUE(result(y));
    EXPECT_TRUE(result(z));

    result = a & b;
    EXPECT_EQ(result.size(), 1);
    EXPECT_TRUE(result(y));

    result = a - b;
    EXPECT_EQ(result.size(), 1);
    EXPECT_TRUE(result(x));
}

TEST(BookSetTest, Equality) {
    BookSet a, b;
    a.add(Book("A", 2000));
    b.add(Book("A", 2000));
    EXPECT_TRUE(a == b);
    EXPECT_FALSE(a != b);

    b.add(Book("B", 2000));
    EXPECT_TRUE(a != b);
}

TEST(BookSetTest, Output) {
    BookSet a;
    a.add(Book("B", 2001));
    a.add(Book("A", 2000));

    ostringstream out;
    out << a;
    EXPECT_EQ(out.str(), "{ A (2000), B (2001) }");
}

TEST(BookSetTest, Index) {
    BookSet a;
    a.add(Book("B", 2001));
    a.add(Book("A", 2000));
    EXPECT_TRUE(a[0] == Book("A", 2000));
    EXPECT_TRUE(a[1] == Book("B", 2001));
}

TEST(BookSetTest, Stress) {
    BookSet a;
    char title[32];

    for (int i = 0; i < 1000; i++) {
        snprintf(title, 32, "Book%d", i);
        Book book(title, 2000);
        EXPECT_TRUE(a.add(book));
        EXPECT_FALSE(a.add(book));
    }
    EXPECT_EQ(a.size(), 1000);
}