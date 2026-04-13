#include "Book.h"
#include <iostream>
#include <iomanip>

Book::Book() : id(0), title(""), category(""), isBorrowed(false), borrowerReaderId(-1) {

}

Book::Book(int id, const std::string& title, const std::string& author, const std::string& category, bool isBorrowed, int borrowerReaderId) : id(id), title(title), author(author), category(category), isBorrowed(isBorrowed), borrowerReaderId(borrowerReaderId) {

}

int Book::getId() const {
    return id;
}

const std::string& Book::getTitle() const {
    return title;
}

const std::string& Book::getAuthor() const {
    return author;
}

const std::string& Book::getCategory() const {
    return category;
}

bool Book::getIsBorrowed() const {
    return isBorrowed;
}

int Book::getBorrowerReaderId() const {
    return borrowerReaderId;
}

void Book::setBorrowerReaderId(int borrowerReaderId) {
    this->borrowerReaderId = borrowerReaderId;
}

void Book::setTitle(const std::string& title) {
    this->title = title;
}

void Book::setAuthor(const std::string& author) {
    this->author = author;
}

void Book::setCategory(const std::string& category) {
    this->category = category;
}

void Book::setIsBorrowed(bool isBorrowed) {
    this->isBorrowed = isBorrowed;
}

void Book::display() const {
    std::cout << std::left
              << std::setw(10) << id
              << std::setw(25) << title
              << std::setw(20) << author
              << std::setw(15) << category  
              << std::setw(10) << (isBorrowed ? "已借出" : "可借阅")
              << std::endl;
}
