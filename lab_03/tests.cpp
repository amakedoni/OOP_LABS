#include <gtest/gtest.h>
#include "BookSet.h"
#include <initializer_list>
#include <sstream>
#include <string>
#include <utility>

using namespace std;

namespace {

BookSet makeSet(initializer_list<Book> books) {
    BookSet result;
    for (const Book& book : books) {
        result.add(book);
    }
    return result;
}

}

TEST(BookTest, DefaultBook) {
    const Book book;
    const Book copy(book);

    EXPECT_STREQ(book.getTitle(), "");
    EXPECT_STREQ(copy.getTitle(), "");

    ostringstream out;
    out << copy;
    EXPECT_EQ(out.str(), " (0)");
}

TEST(BookTest, ConstructorCopiesInputBuffer) {
    char title[] = "Atlas";
    const Book book(title, 2000);

    title[0] = 'a';

    EXPECT_STREQ(book.getTitle(), "Atlas");
}

TEST(BookTest, ComparisonUsesTitle) {
    const Book atlas("Atlas", 2024);
    const Book olderAtlas("Atlas", 2000);
    const Book atlasOfEurope("Atlas of Europe", 1990);

    EXPECT_EQ(atlas, olderAtlas);
    EXPECT_FALSE(atlas == Book("atlas", 2024));
    EXPECT_LT(atlas, atlasOfEurope);
    EXPECT_FALSE(atlasOfEurope < atlas);
    EXPECT_FALSE(atlas < olderAtlas);
    EXPECT_FALSE(olderAtlas < atlas);
}

TEST(BookTest, CopiesKeepTitleAndYear) {
    Book source("Atlas", 2000);
    const Book copy(source);
    Book assigned("Guide", 2024);

    assigned = source;
    EXPECT_NE(copy.getTitle(), source.getTitle());
    EXPECT_NE(assigned.getTitle(), source.getTitle());
    source = Book("Dictionary", 2001);

    ostringstream out;
    out << copy << '\n' << assigned;
    EXPECT_EQ(out.str(), "Atlas (2000)\nAtlas (2000)");
}

TEST(BookTest, MoveLeavesSourceReusable) {
    Book source("Atlas", 2000);
    Book moved(std::move(source));
    Book destination("Guide", 2024);
    destination = std::move(moved);

    EXPECT_STREQ(source.getTitle(), "");
    EXPECT_STREQ(moved.getTitle(), "");
    moved = Book("Dictionary", 2001);
    EXPECT_STREQ(moved.getTitle(), "Dictionary");

    ostringstream out;
    out << destination;
    EXPECT_EQ(out.str(), "Atlas (2000)");
}

TEST(BookTest, SelfAssignmentPreservesBook) {
    Book book("Atlas", 2000);
    Book& sameBook = book;
    ostringstream out;

    book = sameBook;
    out << book << '\n';
    book = std::move(sameBook);
    out << book;

    EXPECT_EQ(out.str(), "Atlas (2000)\nAtlas (2000)");
}

TEST(BookSetTest, Empty) {
    BookSet books;
    const Book atlas("Atlas", 2000);

    EXPECT_EQ(books.size(), 0u);
    EXPECT_TRUE(books.empty());
    EXPECT_FALSE(books.contains(atlas));
    EXPECT_FALSE(books.remove(atlas));

    ostringstream out;
    out << books;
    EXPECT_EQ(out.str(), "{  }");
}

TEST(BookSetTest, DuplicateTitlePreservesOriginalYear) {
    BookSet books;
    const Book original("Atlas", 2000);
    const Book reissue("Atlas", 2024);

    ASSERT_TRUE(books.add(original));
    EXPECT_FALSE(books.add(reissue));
    EXPECT_TRUE(books.contains(reissue));
    ASSERT_EQ(books.size(), 1u);

    ostringstream out;
    out << books[0];
    EXPECT_EQ(out.str(), "Atlas (2000)");

    EXPECT_TRUE(books.remove(reissue));
    EXPECT_TRUE(books.empty());
}

TEST(BookSetTest, SupportsEmptyTitle) {
    const Book atlas("Atlas", 2000);
    BookSet books = makeSet({atlas, Book()});

    ASSERT_EQ(books.size(), 2u);
    EXPECT_STREQ(books[0].getTitle(), "");
    EXPECT_TRUE(books.contains(Book("", 2024)));
    EXPECT_TRUE(books.remove(Book("", 2024)));
    EXPECT_EQ(books, makeSet({atlas}));
}

TEST(BookSetTest, RemovesFirstMiddleAndLast) {
    const Book a("A", 2000), b("B", 2001), c("C", 2002), d("D", 2003), e("E", 2004);
    BookSet books = makeSet({d, b, e, c, a});

    EXPECT_TRUE(books.remove(a));
    EXPECT_TRUE(books.remove(c));
    EXPECT_TRUE(books.remove(e));
    ASSERT_EQ(books.size(), 2u);
    EXPECT_EQ(books[0], b);
    EXPECT_EQ(books[1], d);

    ostringstream out;
    out << books;
    EXPECT_EQ(out.str(), "{ B (2001), D (2003) }");
}

TEST(BookSetTest, MissingBookLeavesSetUnchanged) {
    const BookSet original = makeSet({Book("B", 2000), Book("D", 2001)});
    BookSet books = original;

    for (const char* title : {"A", "C", "E"}) {
        const Book missing(title, 2000);
        EXPECT_FALSE(books.contains(missing)) << title;
        EXPECT_FALSE(books.remove(missing)) << title;
    }

    EXPECT_EQ(books, original);
}

TEST(BookSetTest, CanReuseSetAfterChainedAddAndRemove) {
    const Book atlas("Atlas", 2000), guide("Guide", 2024);
    BookSet books;

    BookSet& result = ((books += atlas) += guide) -= atlas;

    EXPECT_EQ(&result, &books);
    EXPECT_FALSE(books(atlas));
    EXPECT_TRUE(books(guide));

    (result -= guide) -= atlas;
    ASSERT_TRUE(books.empty());
    EXPECT_TRUE(books.add(atlas));
    EXPECT_EQ(books, makeSet({atlas}));
}

TEST(BookSetTest, CopiesCanBeModifiedIndependently) {
    const Book atlas("Atlas", 2000), guide("Guide", 2024);
    BookSet source = makeSet({atlas, guide});
    BookSet copy(source);
    BookSet assigned = makeSet({Book("Dictionary", 2001)});
    assigned = source;

    ASSERT_EQ(copy, source);
    ASSERT_EQ(assigned, source);

    EXPECT_TRUE(copy.remove(atlas));
    EXPECT_TRUE(source.remove(guide));
    EXPECT_EQ(copy, makeSet({guide}));
    EXPECT_EQ(source, makeSet({atlas}));
    EXPECT_EQ(assigned, makeSet({atlas, guide}));

    const BookSet empty;
    assigned = empty;
    EXPECT_TRUE(assigned.empty());
}

TEST(BookSetTest, MoveReplacesDestinationAndLeavesSourceReusable) {
    const Book atlas("Atlas", 2000), guide("Guide", 2024), dictionary("Dictionary", 2001);
    BookSet source = makeSet({atlas, guide});
    BookSet moved(std::move(source));
    BookSet destination = makeSet({dictionary});
    destination = std::move(moved);

    EXPECT_TRUE(source.empty());
    EXPECT_TRUE(moved.empty());
    EXPECT_TRUE(moved.add(dictionary));
    EXPECT_EQ(moved, makeSet({dictionary}));
    EXPECT_EQ(destination, makeSet({atlas, guide}));
}

TEST(BookSetTest, SelfAssignmentPreservesContents) {
    const BookSet expected = makeSet({Book("Atlas", 2000), Book("Guide", 2024)});
    BookSet books = expected;
    BookSet& sameSet = books;

    books = sameSet;
    EXPECT_EQ(books, expected);

    books = std::move(sameSet);
    EXPECT_EQ(books, expected);
}

TEST(BookSetTest, EqualityUsesTitlesRegardlessOfInsertionOrder) {
    const BookSet left = makeSet({Book("Atlas", 2000), Book("Guide", 2001)});
    const BookSet sameTitles = makeSet({Book("Guide", 2024), Book("Atlas", 2023)});
    const BookSet differentTitles = makeSet({Book("Atlas", 2000), Book("Dictionary", 2001)});

    EXPECT_EQ(left, sameTitles);
    EXPECT_FALSE(left != sameTitles);
    EXPECT_NE(left, differentTitles);
    EXPECT_NE(left, makeSet({Book("Atlas", 2000)}));
}

TEST(BookSetTest, OperationsWithEmptySetAndSelf) {
    const BookSet empty;
    const BookSet books = makeSet({Book("Atlas", 2000), Book("Guide", 2024)});

    EXPECT_EQ(books | empty, books);
    EXPECT_EQ(empty | books, books);
    EXPECT_TRUE((books & empty).empty());
    EXPECT_TRUE((empty & books).empty());
    EXPECT_EQ(books - empty, books);
    EXPECT_TRUE((empty - books).empty());

    EXPECT_EQ(books | books, books);
    EXPECT_EQ(books & books, books);
    EXPECT_TRUE((books - books).empty());
}

TEST(BookSetTest, OperationsWithInterleavedTitles) {
    const Book a("A", 2000), b("B", 2001), c("C", 2002), d("D", 2003), e("E", 2004);
    const BookSet left = makeSet({a, c, e});
    const BookSet right = makeSet({b, Book("C", 2024), d, Book("E", 2024)});

    BookSet merged = left | right;
    EXPECT_EQ(merged, makeSet({a, b, c, d, e}));
    EXPECT_EQ(right | left, merged);
    EXPECT_EQ(left & right, makeSet({c, e}));
    EXPECT_EQ(left - right, makeSet({a}));
    EXPECT_EQ(right - left, makeSet({b, d}));

    EXPECT_TRUE(merged.remove(c));
    EXPECT_TRUE(left.contains(c));
    EXPECT_TRUE(right.contains(c));
}

TEST(BookSetTest, KeepsAllBooksSortedAfterGrowth) {
    constexpr size_t bookCount = 1000;
    constexpr size_t firstBookNumber = 1000;
    BookSet books;

    for (size_t i = bookCount; i > 0; --i) {
        const string title = "Book " + to_string(firstBookNumber + i - 1);
        ASSERT_TRUE(books.add(Book(title.c_str(), 2000))) << title;
    }

    ASSERT_EQ(books.size(), bookCount);
    for (size_t i = 0; i < bookCount; ++i) {
        const string title = "Book " + to_string(firstBookNumber + i);
        EXPECT_STREQ(books[i].getTitle(), title.c_str());
        EXPECT_TRUE(books.contains(Book(title.c_str(), 2000))) << title;
    }
}

#if defined(GTEST_HAS_DEATH_TEST) && !defined(NDEBUG)
TEST(BookSetDeathTest, IndexOutsideBounds) {
    const BookSet empty;
    const BookSet books = makeSet({Book("Atlas", 2000)});

    EXPECT_DEATH(static_cast<void>(empty[0]), "index");
    EXPECT_DEATH(static_cast<void>(books[books.size()]), "index");
}
#endif
