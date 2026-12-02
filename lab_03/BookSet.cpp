#include "BookSet.h"
#include <utility>
#include <cassert>

using namespace std;

BookSet::BookSet() {}

BookSet::~BookSet() {
    delete[] data;
}

BookSet::BookSet(const BookSet& other) {
    BookSet temp;
    for (size_t i = 0; i < other.count; i++)
        temp.append(other.data[i]);

    swap(data, temp.data);
    swap(count, temp.count);
    swap(capacity, temp.capacity);
}

BookSet::BookSet(BookSet&& other) noexcept {
    swap(data, other.data);
    swap(count, other.count);
    swap(capacity, other.capacity);
}

BookSet& BookSet::operator=(const BookSet& other) {
    BookSet temp(other);
    swap(data, temp.data);
    swap(count, temp.count);
    swap(capacity, temp.capacity);
    return *this;
}

BookSet& BookSet::operator=(BookSet&& other) noexcept {
    if (this != &other) {
        delete[] data;
        data = other.data;
        count = other.count;
        capacity = other.capacity;
        other.data = nullptr;
        other.count = 0;
        other.capacity = 0;
    }
    return *this;
}

void BookSet::append(const Book& book) {
    Book temp(book);

    if (count == capacity) {
        size_t newCapacity = capacity * 2;
        if (newCapacity == 0) newCapacity = 1;

        Book* newData = new Book[newCapacity];

        for (size_t i = 0; i < count; i++)
            swap(newData[i], data[i]);

        delete[] data;
        data = newData;
        capacity = newCapacity;
    }

    swap(data[count], temp);
    count++;
}

size_t BookSet::find(const Book& book) const {
    size_t left = 0, right = count;

    while (left < right) {
        size_t middle = left + (right - left) / 2;

        if (data[middle] < book)
            left = middle + 1;
        else
            right = middle;
    }
    return left;
}

bool BookSet::contains(const Book& book) const {
    size_t pos = find(book);
    return pos < count && data[pos] == book;
}

bool BookSet::add(const Book& book) {
    size_t pos = find(book);
    if (pos < count && data[pos] == book) return false;

    append(book);

    for (size_t i = count - 1; i > pos; i--)
        swap(data[i], data[i - 1]);

    return true;
}

bool BookSet::remove(const Book& book) {
    size_t pos = find(book);
    if (pos == count || !(data[pos] == book)) return false;

    for (size_t i = pos; i + 1 < count; i++)
        swap(data[i], data[i + 1]);

    count--;
    Book temp;
    swap(data[count], temp);
    return true;
}

size_t BookSet::size() const { return count; }

bool BookSet::empty() const { return count == 0; }

bool BookSet::operator()(const Book& book) const {
    return contains(book);
}

BookSet& BookSet::operator+=(const Book& book) {
    add(book);
    return *this;
}

BookSet& BookSet::operator-=(const Book& book) {
    remove(book);
    return *this;
}

BookSet BookSet::operator|(const BookSet& other) const {
    BookSet result;
    size_t i = 0, j = 0;

    while (i < count && j < other.count) {
        if (data[i] == other.data[j]) {
            result.append(data[i]);
            i++;
            j++;
        } else if (data[i] < other.data[j]) {
            result.append(data[i]);
            i++;
        } else {
            result.append(other.data[j]);
            j++;
        }
    }

    while (i < count) {
        result.append(data[i]);
        i++;
    }

    while (j < other.count) {
        result.append(other.data[j]);
        j++;
    }
    return result;
}

BookSet BookSet::operator&(const BookSet& other) const {
    BookSet result;
    size_t i = 0, j = 0;

    while (i < count && j < other.count) {
        if (data[i] == other.data[j]) {
            result.append(data[i]);
            i++;
            j++;
        } else if (data[i] < other.data[j])
            i++;
        else
            j++;
    }
    return result;
}

BookSet BookSet::operator-(const BookSet& other) const {
    BookSet result;
    size_t i = 0, j = 0;

    while (i < count && j < other.count) {
        if (data[i] == other.data[j]) {
            i++;
            j++;
        } else if (data[i] < other.data[j]) {
            result.append(data[i]);
            i++;
        } else
            j++;
    }

    while (i < count) {
        result.append(data[i]);
        i++;
    }
    return result;
}

bool BookSet::operator==(const BookSet& other) const {
    if (count != other.count) return false;

    for (size_t i = 0; i < count; i++)
        if (!(data[i] == other.data[i])) return false;

    return true;
}

bool BookSet::operator!=(const BookSet& other) const {
    return !(*this == other);
}

const Book& BookSet::operator[](size_t index) const {
    assert(index < count);
    return data[index];
}

ostream& operator<<(ostream& out, const BookSet& set) {
    out << "{ ";
    for (size_t i = 0; i < set.count; i++) {
        if (i != 0) out << ", ";
        out << set.data[i];
    }
    return out << " }";
}