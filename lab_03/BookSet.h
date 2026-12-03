#pragma once
#include "book.h"
#include <cstddef>

class BookSet {
private:
    Book* data = nullptr;
    std::size_t count = 0;
    std::size_t capacity = 0;

    std::size_t find(const Book& book) const;
    void append(const Book& book);

public:
    BookSet();
    BookSet(const BookSet& other);
    BookSet(BookSet&& other) noexcept;
    ~BookSet();

    BookSet& operator=(const BookSet& other);
    BookSet& operator=(BookSet&& other) noexcept;

    bool add(const Book& book);
    bool remove(const Book& book);
    bool contains(const Book& book) const;

    std::size_t size() const;
    bool empty() const;
    bool operator()(const Book& book) const;

    BookSet& operator+=(const Book& book);
    BookSet& operator-=(const Book& book);

    BookSet operator|(const BookSet& other) const;
    BookSet operator&(const BookSet& other) const;
    BookSet operator-(const BookSet& other) const;

    bool operator==(const BookSet& other) const;
    bool operator!=(const BookSet& other) const;

    const Book& operator[](std::size_t index) const;

    friend std::ostream& operator<<(std::ostream& out, const BookSet& set);
};
