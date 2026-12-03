#include "book.h"
#include <cstring>
#include <utility>

using namespace std;

Book::Book() {
    title = nullptr;
    year = 0;
}

Book::Book(const char* name, int bookYear) {
    title = new char[strlen(name) + 1];
    strcpy(title, name);
    year = bookYear;
}

Book::Book(const Book& other) {
    title = new char[strlen(other.getTitle()) + 1];
    strcpy(title, other.getTitle());
    year = other.year;
}

Book::Book(Book&& other) noexcept {
    title = other.title;
    year = other.year;
    other.title = nullptr;
    other.year = 0;
}

Book::~Book() {
    delete[] title;
}

Book& Book::operator=(const Book& other) {
    Book temp(other);
    swap(title, temp.title);
    swap(year, temp.year);
    return *this;
}

Book& Book::operator=(Book&& other) noexcept {
    if (this != &other) {
        delete[] title;
        title = other.title;
        year = other.year;
        other.title = nullptr;
        other.year = 0;
    }
    return *this;
}

const char* Book::getTitle() const {
    if (title == nullptr) return "";
    return title;
}

bool Book::operator==(const Book& other) const {
    return strcmp(getTitle(), other.getTitle()) == 0;
}

bool Book::operator<(const Book& other) const {
    return strcmp(getTitle(), other.getTitle()) < 0;
}

ostream& operator<<(ostream& out, const Book& book) {
    return out << book.getTitle() << " (" << book.year << ")";
}
