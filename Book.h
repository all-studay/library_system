#ifndef BOOK_H
#define BOOK_H

#include <string>

class Book {
    private:
        int id;
        std::string title;
        std::string author;
        std::string category;
        bool isBorrowed;
        int borrowerReaderId;

    public:
    Book();
    Book(int id, const std::string& title, const std::string& author, const std::string& category, bool isBorrowed = false, int borrowerReaderId = -1);

    int getId() const;
    const std::string& getTitle() const;
    const std::string& getAuthor() const;
    const std::string& getCategory() const;
    bool getIsBorrowed() const;
    int getBorrowerReaderId() const;

    void setTitle(const std::string& title);
    void setAuthor(const std::string& author);
    void setCategory(const std::string& category);
    void setIsBorrowed(bool isBorrowed);
    void setBorrowerReaderId(int borrowerReaderId);

    void display() const;
};

#endif