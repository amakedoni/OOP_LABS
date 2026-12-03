#include "flight.h"
#include <gtest/gtest.h>
#include <initializer_list>
#include <stdexcept>
#include <utility>

// Проверяем размер, существование записей и порядок ключей.
void checkTimes(const Selection& result, std::initializer_list<int> times) {
    ASSERT_EQ(result.size(), times.size());
    std::size_t i = 0;
    for (int time : times) {
        auto flight = result[i].lock();
        ASSERT_TRUE(flight);
        EXPECT_EQ(flight->time, time);
        i++;
    }
}

TEST(TreeTest, Insert) {
    Tree tree;
    EXPECT_TRUE(tree.insert(Flight(600, "SU1", "Москва", 5000)));
    EXPECT_EQ(tree.size(), 1u);
    EXPECT_FALSE(tree.insert(Flight(600, "SU2", "Казань", 3000)));
    EXPECT_EQ(tree.size(), 1u);
}

TEST(TreeTest, Find) {
    Tree tree;
    tree.insert(Flight(600, "SU1", "Москва", 5000));
    auto flight = tree.find(Flight(600)).lock();
    ASSERT_TRUE(flight);
    EXPECT_EQ(flight->city, "Москва");
    EXPECT_EQ(flight->number, "SU1");
    EXPECT_EQ(flight->price, 5000);
    EXPECT_TRUE(tree.find(Flight(700)).expired());
}

TEST(TreeTest, Height) {
    Tree tree;
    EXPECT_EQ(tree.height(), 0);
    EXPECT_TRUE(tree.select(AllCriterion()).empty());
    tree.insert(Flight(600));
    EXPECT_EQ(tree.height(), 1);
    for (int time : {400, 300}) tree.insert(Flight(time));
    EXPECT_EQ(tree.height(), 3);
}

TEST(TreeTest, Traversal) {
    Tree tree;
    for (int time : {600, 400, 800}) tree.insert(Flight(time));
    Selection result = tree.select(AllCriterion());
    checkTimes(result, {400, 600, 800});
    EXPECT_EQ(result.getCapacity(), 4u);
    checkTimes(tree.select(AllCriterion(), true), {800, 600, 400});
}

TEST(TreeTest, RemoveLeaf) {
    Tree tree;
    for (int time : {600, 400}) tree.insert(Flight(time));
    EXPECT_TRUE(tree.remove(Flight(400)));
    EXPECT_EQ(tree.size(), 1u);
    checkTimes(tree.select(AllCriterion()), {600});
}

TEST(TreeTest, RemoveOneChild) {
    Tree tree;
    for (int time : {600, 400, 300}) tree.insert(Flight(time));
    EXPECT_TRUE(tree.remove(Flight(400)));
    EXPECT_EQ(tree.size(), 2u);
    checkTimes(tree.select(AllCriterion()), {300, 600});
}

TEST(TreeTest, RemoveTwoChildren) {
    Tree tree;
    for (int time : {600, 400, 800, 700, 750}) tree.insert(Flight(time));
    auto old = tree.find(Flight(600));
    auto successor = tree.find(Flight(700));
    EXPECT_TRUE(tree.remove(Flight(600)));
    EXPECT_EQ(tree.size(), 4u);
    EXPECT_TRUE(old.expired());
    EXPECT_FALSE(successor.expired());
    checkTimes(tree.select(AllCriterion()), {400, 700, 750, 800});
}

TEST(TreeTest, RemoveMissing) {
    Tree tree;
    tree.insert(Flight(600));
    EXPECT_FALSE(tree.remove(Flight(400)));
    EXPECT_EQ(tree.size(), 1u);
    EXPECT_TRUE(tree.remove(Flight(600)));
    EXPECT_TRUE(tree.find(Flight(600)).expired());
    EXPECT_EQ(tree.size(), 0u);
}

TEST(TreeTest, Move) {
    Tree tree;
    tree.insert(Flight(600));
    Tree other(std::move(tree));
    EXPECT_EQ(tree.size(), 0u);
    EXPECT_EQ(tree.height(), 0);
    checkTimes(other.select(AllCriterion()), {600});
    tree = std::move(other);
    EXPECT_EQ(other.size(), 0u);
    EXPECT_EQ(tree.size(), 1u);
    checkTimes(tree.select(AllCriterion()), {600});
}

TEST(CriterionTest, Select) {
    Tree tree;
    tree.insert(Flight(600, "SU1", "Москва", 5000));
    tree.insert(Flight(480, "SU2", "Москва", 4000));
    tree.insert(Flight(540, "SU3", "Казань", 3000));
    tree.insert(Flight(780, "SU4", "Москва", 6000));
    tree.insert(Flight(420, "SU5", "Москва", 3000));
    Selection before = tree.select(AllCriterion());
    int height = tree.height();
    checkTimes(before, {420, 480, 540, 600, 780});
    checkTimes(tree.select(FlightCriterion(480, 780, "Москва")), {480, 600});
    EXPECT_TRUE(tree.select(FlightCriterion(480, 780, "Сочи")).empty());
    EXPECT_EQ(tree.size(), 5u);
    EXPECT_EQ(tree.height(), height);
    checkTimes(tree.select(AllCriterion()), {420, 480, 540, 600, 780});
}

TEST(SelectionTest, Copy) {
    Tree tree;
    tree.insert(Flight(600));
    Selection first = tree.select(AllCriterion());
    Selection second(first);
    second.add(tree.find(Flight(600)));
    checkTimes(first, {600});
    checkTimes(second, {600, 600});
    Selection third;
    third = first;
    checkTimes(third, {600});
    tree.remove(Flight(600));
    EXPECT_TRUE(first[0].expired());
    EXPECT_TRUE(second[0].expired());
    EXPECT_TRUE(third[0].expired());
}

TEST(SelectionTest, Move) {
    Tree tree;
    tree.insert(Flight(600));
    Selection first = tree.select(AllCriterion());
    Selection second(std::move(first));
    EXPECT_TRUE(first.empty());
    EXPECT_EQ(first.getCapacity(), 0u);
    checkTimes(second, {600});
    first = std::move(second);
    EXPECT_TRUE(second.empty());
    EXPECT_EQ(second.getCapacity(), 0u);
    checkTimes(first, {600});
}

TEST(SelectionTest, Expired) {
    Tree tree;
    for (int time : {600, 800}) tree.insert(Flight(time));
    Selection result = tree.select(AllCriterion());
    tree.remove(Flight(600));
    ASSERT_EQ(result.size(), 2u);
    EXPECT_TRUE(result[0].expired());
    EXPECT_FALSE(result[1].expired());
}

TEST(FlightTest, Count) {
    EXPECT_EQ(Flight::getCount(), 0);
    {
        Tree tree;
        tree.insert(Flight(600));
        tree.insert(Flight(400));
        tree.insert(Flight(800));
        EXPECT_EQ(Flight::getCount(), 3);
        tree.remove(Flight(600));
        EXPECT_EQ(Flight::getCount(), 2);
    }
    EXPECT_EQ(Flight::getCount(), 0);
}

TEST(FlightTest, AcceptsBoundaryTimesAndComparesOnlyTime) {
    const Flight first(0);
    const Flight last(1439, "SU1", "Москва", 0);

    EXPECT_EQ(first.time, 0);
    EXPECT_EQ(last.time, 1439);
    EXPECT_EQ(last.price, 0);
    EXPECT_LT(first, last);
    EXPECT_FALSE(last < first);
    EXPECT_EQ(last, Flight(1439, "SU2", "Казань", 5000));
}

TEST(FlightTest, RejectsInvalidTimeOrPrice) {
    const int initialCount = Flight::getCount();

    EXPECT_THROW(Flight(-1), std::invalid_argument);
    EXPECT_THROW(Flight(1440), std::invalid_argument);
    EXPECT_THROW(Flight(600, "SU1", "Москва", -1), std::invalid_argument);
    EXPECT_EQ(Flight::getCount(), initialCount);
}

TEST(TreeTest, RemoveRootWithRightChild) {
    Tree tree;
    for (int time : {600, 800, 700, 900}) tree.insert(Flight(time));
    const auto oldRoot = tree.find(Flight(600));

    ASSERT_TRUE(tree.remove(Flight(600)));

    EXPECT_TRUE(oldRoot.expired());
    EXPECT_EQ(tree.size(), 3u);
    EXPECT_EQ(tree.height(), 2);
    checkTimes(tree.select(AllCriterion()), {700, 800, 900});
}

TEST(TreeTest, MoveAssignmentReplacesExistingTree) {
    Tree source, destination;
    ASSERT_TRUE(source.insert(Flight(600)));
    ASSERT_TRUE(destination.insert(Flight(400)));
    const auto transferred = source.find(Flight(600));
    const auto replaced = destination.find(Flight(400));

    destination = std::move(source);

    EXPECT_TRUE(replaced.expired());
    ASSERT_FALSE(transferred.expired());
    EXPECT_EQ(destination.find(Flight(600)).lock(), transferred.lock());
    EXPECT_EQ(source.size(), 0u);
    EXPECT_TRUE(source.insert(Flight(800)));
    checkTimes(source.select(AllCriterion()), {800});
    checkTimes(destination.select(AllCriterion()), {600});
}

TEST(SelectionTest, ThrowsOnOutOfRangeIndex) {
    Tree tree;
    const Selection empty = tree.select(AllCriterion());
    EXPECT_THROW(empty[0], std::out_of_range);

    ASSERT_TRUE(tree.insert(Flight(600)));
    const Selection result = tree.select(AllCriterion());
    ASSERT_EQ(result.size(), 1u);
    EXPECT_THROW(result[1], std::out_of_range);
}

TEST(SelectionTest, LinksExpireWhenTreeIsDestroyed) {
    Selection result;
    {
        Tree tree;
        ASSERT_TRUE(tree.insert(Flight(600)));
        ASSERT_TRUE(tree.insert(Flight(800)));
        result = tree.select(AllCriterion());
        checkTimes(result, {600, 800});
    }

    ASSERT_EQ(result.size(), 2u);
    EXPECT_TRUE(result[0].expired());
    EXPECT_TRUE(result[1].expired());
}
