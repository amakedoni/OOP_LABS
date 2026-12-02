#pragma once
#include <iostream>

class Book {
private:
    char* title;
    int year;

public:
    Book();
    Book(const char* name, int bookYear);
    Book(const Book& other);
    Book(Book&& other) noexcept;
    ~Book();

    Book& operator=(const Book& other);
    Book& operator=(Book&& other) noexcept;

    const char* getTitle() const;
    bool operator==(const Book& other) const;
    bool operator<(const Book& other) const;

    friend std::ostream& operator<<(std::ostream& out, const Book& book);
};