#ifndef LIBRARYMANAGER_H
#define LIBRARYMANAGER_H

#include <optional>
#include <string>
#include <vector>
#include "Book.h"
#include "Reader.h"
#include "BorrowRecord.h"





class LibraryManager {
    private:
        std::vector<Book> books;
        std::vector<Reader> readers;
        std::vector<BorrowRecord> records;


        enum class ValidationResult {
            Success,
            BorrowedBookReaderMissing,
            BorrowedBokkNotInReaderList,
            UnborrowedBookHasReader,
            ReaderBorrowedBookMissing,
            ReaderBorrowedBookStatusMismatch,
            ReaderBorrowedBookOwnerMismatch
        };



        int inputInt(const std::string& prompt, int min, int max);
        std::string inputString(const std::string& prompt);
        std::string inputDate(const std::string& prompt);

        Book inputBook();
        Book inputBookDataWithoutId();
        Reader inputReader();
        Reader inputReaderWithoutId();

        std::optional<std::size_t> findBookIndexById(int id) const;
        std::optional<std::size_t> findReaderIndexById(int id) const;
        std::optional<std::size_t> findActiveRecordIndex(int bookId, int readerId) const;

        bool addBookInternal(const Book& book);
        bool addReaderInternal(const Reader& reader);

        ValidationResult validateBorrowRelations() const;
        
    public:
        enum class SaveResult {
            Success,
            OpenFailed
        };

        enum class LoadResult {
            Success,
            FileNotFound,
            ParseError,
            DuplicateId
        };

        enum class BorrowResult {
            Success,
            BookNotFound,
            ReaderNotFound,
            AlreadyBorrowed
        };

        enum class ReturnResult {
            Success,
            BookNotFound,
            ReaderNotFound,
            NotBorrowed,
            BorrowedByOtherReader
        };

        enum class DeleteResult {
            Success,
            NotFound
        };

        enum class DeleteReaderResult {
            Success,
            NotFound,
            HasBorrowedBooks
        };

        
        enum class ModifyResult {
            Success,
            NotFound
        };

        void initialize(const std::string& booksFile,
                        const std::string& readersFile,
                        const std::string& recordsFile
        );
        void showMenu() const;
        void showBooks() const;
        void showReaders() const;
        void showAllRecords() const;
        void showUnreturnedRecords() const;
        void showReaderBorrowHistory(int readerId) const;
        void showBookBorrowHistory(int bookId) const;
        

        const std::vector<Book>& getBooks() const;
        const std::vector<Reader>& getReaders() const;
        const std::vector<BorrowRecord>& getRecords() const;

        bool addBook(const Book& book);
        bool addReader(const Reader& reader);


        BorrowResult borrowBook(int bookId, int readerId, const std::string& borrowDate);
        BorrowResult borrowBookInternal(int bookId, int readerId);
        ReturnResult returnBook(int bookId, int readerId, const std::string& renturnDate);
        ReturnResult returnBookInternal(int bookId, int readerId);

        DeleteResult deleteBookInternal(int id);
        DeleteResult deleteBook(int id);
        DeleteReaderResult deleteReaderInternal(int id);
        DeleteReaderResult deleteReader(int id);
        
        ModifyResult modifyBookInternal(int id, const Book& newData);
        ModifyResult modifyReaderInternal(int id, const Reader& newData);
        ModifyResult modifyBook(int id, const Book& newData);
        ModifyResult modifyReader(int id, const Reader& newData);
        std::optional<Book> getBookById(int id) const;
        std::optional<Reader> getReaderById(int id) const;


        SaveResult saveToFile(const std::string& filename) const;
        LoadResult loadFromFile(const std::string& filename);

        SaveResult saveReadersToFile(const std::string& filename) const;
        LoadResult loadReadersFromFile(const std::string& filename);

        SaveResult saveRecordsToFile(const std::string& filename) const;
        LoadResult loadRecordsFromFile(const std::string& filename);
        void run();

        void handleAddBook();
        void handleFindBook();
        void handleDeleteBook();
        void handleModifyBook();
        void handleBorrowBook();
        void handleReturnBook();

        void handleAddReader();
        void handleFindReader();
        void handleDeleteReader();
        void handleModifyReader();
        void handleShowReaderBorrowHistory();
        void handleShowBookBorrowHistory();
};

#endif