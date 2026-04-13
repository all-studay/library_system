#include "Reader.h"

Reader::Reader() : id(0), name("") {

}

Reader::Reader(int id, const std::string& name) : id(id), name(name) {

}

int Reader::getId() const {
    return id;
}

const std::string& Reader::getName() const {
    return name;
}

const std::vector<int>& Reader::getBorrowedBookIds() const {
    return borrowedBookIds;
}

void Reader::setName(const std::string& name) {
    this->name = name;
}

void Reader::setBorrowedBookIds(const std::vector<int>& borrowedBookIds) {
    this->borrowedBookIds = borrowedBookIds;
}

bool Reader::hasBorrowedBook(int bookId) const {
    for (int borrowedBookId : borrowedBookIds) {
        if (borrowedBookId == bookId) {
            return true;
        }
    }

    return false;
}

void Reader::borrowBook(int bookId) {
    if (!hasBorrowedBook(bookId)) {
        borrowedBookIds.push_back(bookId);
    }
}

bool Reader::returnBook(int bookId) {
    for (std::size_t i = 0; i < borrowedBookIds.size(); ++i) {
        if (borrowedBookIds[i] == bookId) {
            borrowedBookIds.erase(borrowedBookIds.begin() + static_cast<std::ptrdiff_t>(i));
            return true;
        }
    }
    return false;
}