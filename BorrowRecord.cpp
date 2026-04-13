#include "BorrowRecord.h"

BorrowRecord::BorrowRecord()
    : bookId(0), readerId(0), borrowDate(""), returnDate(""), isReturned(false){

}

BorrowRecord::BorrowRecord(int bookId, int readerId, const std::string& borrowDate)
    :bookId(bookId), readerId(readerId), borrowDate(borrowDate), returnDate(""), isReturned(false) {

}

int BorrowRecord::getBookId() const {
    return bookId;
}


int BorrowRecord::getReaderId() const {
    return readerId;
}

const std::string& BorrowRecord::getBorrowDate() const {
    return borrowDate;
}

const std::string& BorrowRecord::getReturnDate() const {
    return returnDate;
}

bool BorrowRecord::getIsReturned() const {
    return isReturned;
}

void BorrowRecord::setReturnDate(const std::string& returnDate) {
    this->returnDate = returnDate;
}

void BorrowRecord::setIsReturned(bool isReturned) {
    this->isReturned = isReturned;
}


