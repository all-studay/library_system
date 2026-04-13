
#ifndef READER_H
# define READER_H
#include <string>
#include <vector>


class Reader {
    private:
        int id;
        std::string name;
        std::vector<int> borrowedBookIds;

    public:
        Reader();
        Reader(int id, const std::string& name);

        int getId() const;
        const std::string& getName() const;
        const std::vector<int>& getBorrowedBookIds() const;

        void setName(const std::string& name);
        void setBorrowedBookIds(const std::vector<int>& borrowedBookIds);

        bool hasBorrowedBook(int bookId) const;
        void borrowBook(int bookId);
        bool returnBook(int bookId);

};

#endif