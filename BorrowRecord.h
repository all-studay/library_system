#ifndef BORROWRECORD_H
#define BORROWRECORD_H

# include <string>

class BorrowRecord {
    private:
        int bookId;
        int readerId;
        std::string borrowDate;
        std::string returnDate;
        bool isReturned;
    
    public:
        BorrowRecord();
        BorrowRecord(int bookId, int readerId, const std::string& borrowDate);

        int getBookId() const;
        int getReaderId() const;
        const std::string& getBorrowDate() const;
        const std::string& getReturnDate() const;
        bool getIsReturned() const;

        void setReturnDate(const std::string& returnDate);
        void setIsReturned(bool isReturned);
};

#endif