#include "LibraryManager.h"
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>


void LibraryManager::initialize(const std::string& booksFile,
                                const std::string& readersFile,
                                const std::string& recordsFile
) {
    loadFromFile(booksFile);
    loadReadersFromFile(readersFile);
    loadRecordsFromFile(recordsFile);
}

int LibraryManager::inputInt(const std::string& prompt, int min, int max) {
    int value;

    while (true) {
        std::cout << prompt;
        std::cin >> value;

        if (std::cin.fail()) {
            std::cout << "输入无效，请输入整数。" << std::endl;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (value < min || value > max) {
            std::cout << "输入超出范围，请重新输入。 " << min << "到" << max << " 之间的整数。" << std::endl;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return value;
    }
    
}

std::string LibraryManager::inputString(const std::string& prompt) {
    std::string value;
    std::cout << prompt;
    std::getline(std::cin, value);
    return value;
}

std::string LibraryManager::inputDate(const std::string& prompt) {
    return inputString(prompt);
}

Book LibraryManager::inputBook() {
    int id = inputInt("请输入图书编号：", 1, 999999999);
    std::string title = inputString("请输入书名：");
    std::string author = inputString("请输入作者：");
    std::string category = inputString("请输入分类：");

    return Book(id, title, author, category, false);

}


Book LibraryManager::inputBookDataWithoutId() {
    std::string title = inputString("请输入新的书名：");
    std::string author = inputString("请输入新的作者：");
    std::string category = inputString("请输入新的分类：");

    return Book(0, title, author, category, false);
}

Reader LibraryManager::inputReader() {
    int id = inputInt("请输入读者编号：", 1, 999999999);
    std::string name = inputString("请输入读者姓名：");

    return Reader(id, name);
}

Reader LibraryManager::inputReaderWithoutId() {
    std::string name = inputString("请输入读者姓名：");

    return Reader(0, name);
}

const std::vector<Book>& LibraryManager::getBooks() const {
    return books;
}

const std::vector<Reader>& LibraryManager::getReaders() const {
    return readers;
}

const std::vector<BorrowRecord>& LibraryManager::getRecords() const {
    return records;
}


std::optional<std::size_t> LibraryManager::findBookIndexById(int id) const {
    for (std::size_t i=0; i < books.size(); ++i) {
        if(books[i].getId() == id) {
            return i;
        }
    }

    return std::nullopt;
}

std::optional<std::size_t> LibraryManager::findReaderIndexById(int id) const {
    for (std::size_t i = 0; i< readers.size(); ++i) {
        if (readers[i].getId() == id) {
            return i;
        }
    }

    return std::nullopt;
}

std::optional<std::size_t> LibraryManager::findActiveRecordIndex(int bookId, int readerId) const {
    for (std::size_t i = 0; i < records.size(); ++i) {
        if(records[i].getBookId() == bookId &&
           records[i].getReaderId() == readerId &&
           !records[i].getIsReturned()) {
            return i;
        }
    }

    return std::nullopt;
}


bool LibraryManager::addBookInternal(const Book& book) {
    if (findBookIndexById(book.getId()).has_value()) {
        return false;
    }

    books.push_back(book);
    return true;
}

bool LibraryManager::addReaderInternal(const Reader& reader) {
    if (findReaderIndexById(reader.getId()).has_value()) {
        return false;
    }

    readers.push_back(reader);
    return true;
}

LibraryManager::ModifyResult LibraryManager::modifyReaderInternal(int id, const Reader& newData) {
    auto index = findReaderIndexById(id);
    if (!index.has_value()) {
        return ModifyResult::NotFound;
    }

    Reader& reader = readers[*index];
    reader.setName(newData.getName());

    return ModifyResult::Success;
}


LibraryManager::DeleteResult LibraryManager::deleteBookInternal(int id) {
    auto index = findBookIndexById(id);
    if (!index.has_value()) {
        return DeleteResult::NotFound;
    }

    books.erase(books.begin() + static_cast<std::ptrdiff_t>(*index));
    return DeleteResult::Success;
}

LibraryManager::DeleteReaderResult LibraryManager::deleteReaderInternal(int id) {
    auto index = findReaderIndexById(id);
    if (!index.has_value()) {
        return DeleteReaderResult::NotFound;
    }
    Reader& reader = readers[*index];
    if (!reader.getBorrowedBookIds().empty()) {
        return DeleteReaderResult::HasBorrowedBooks;
    }

    readers.erase(readers.begin() + static_cast<std::ptrdiff_t>(*index));
    return DeleteReaderResult::Success;
}


LibraryManager::ModifyResult LibraryManager::modifyBookInternal(int id, const Book& newData) {
    auto index = findBookIndexById(id);
    if (!index.has_value()) {
        return ModifyResult::NotFound;
    }

    Book& book = books[*index];
    book.setTitle(newData.getTitle());
    book.setAuthor(newData.getAuthor());
    book.setCategory(newData.getCategory());

    return ModifyResult::Success;
}

LibraryManager::BorrowResult LibraryManager::borrowBookInternal(int bookId, int readerId) {
    auto bookIndex = findBookIndexById(bookId);
    if (!bookIndex.has_value()) {
        return BorrowResult::BookNotFound;
    }

    auto readerIndex = findReaderIndexById(readerId);
    if (!readerIndex.has_value()) {
        return BorrowResult::ReaderNotFound;
    }

    Book& book = books[*bookIndex];
    if (book.getIsBorrowed()) {
        return BorrowResult::AlreadyBorrowed;
    }

    Reader& reader = readers[*readerIndex];

    book.setIsBorrowed(true);
    book.setBorrowerReaderId(readerId);
    reader.borrowBook(bookId);
    return BorrowResult::Success;

}

LibraryManager::ReturnResult LibraryManager::returnBookInternal(int bookId, int readerId) {
    auto bookIndex = findBookIndexById(bookId);
    if (!bookIndex.has_value()) {
        return ReturnResult::BookNotFound;
    }

    auto readerIndex = findReaderIndexById(readerId);
    if (!readerIndex.has_value()) {
        return ReturnResult::ReaderNotFound;
    }

    Book& book = books[*bookIndex];
    if (!book.getIsBorrowed()) {
        return ReturnResult::NotBorrowed;
    }

    if (book.getBorrowerReaderId() != readerId) {
        return ReturnResult::BorrowedByOtherReader;
    }

    Reader& reader = readers[*readerIndex];
    book.setIsBorrowed(false);
    book.setBorrowerReaderId(-1);
    reader.returnBook(bookId);
    return ReturnResult::Success;

}

LibraryManager::ValidationResult LibraryManager::validateBorrowRelations() const{
    for (const auto& book : books) {
        if (book.getIsBorrowed()) {
            int readerId = book.getBorrowerReaderId();

            if (readerId == -1) {
                return ValidationResult::BorrowedBookReaderMissing;
            }

            auto readerIndex = findReaderIndexById(readerId);
            if (!readerIndex.has_value()) {
                return ValidationResult::BorrowedBookReaderMissing;
            }

            const Reader& reader = readers[*readerIndex];
            if (!reader.hasBorrowedBook(book.getId())) {
                return ValidationResult::BorrowedBokkNotInReaderList;
            }
        } else {
            if (book.getBorrowerReaderId() != -1) {
                return ValidationResult::UnborrowedBookHasReader;
            }
        }
    }

    for (const auto& reader : readers) {
        const std::vector<int>& borrowedBookIds = reader.getBorrowedBookIds();

        for(int bookId : borrowedBookIds) {
            auto bookIndex = findBookIndexById(bookId);
            if (!bookIndex.has_value()) {
                return ValidationResult::ReaderBorrowedBookMissing;
            }

            const Book& book = books[*bookIndex];
            
            if(!book.getIsBorrowed()) {
                return ValidationResult::ReaderBorrowedBookStatusMismatch;

            }

            if(book.getBorrowerReaderId() != reader.getId()) {
                return ValidationResult::ReaderBorrowedBookOwnerMismatch;
            }
        }

    }

    return ValidationResult::Success;
}


bool LibraryManager::addBook(const Book& book) {
    return addBookInternal(book);
}

bool LibraryManager::addReader(const Reader& reader) {
    return addReaderInternal(reader);
}

LibraryManager::DeleteResult LibraryManager::deleteBook(int id) {
    return deleteBookInternal(id);
}

LibraryManager::DeleteReaderResult LibraryManager::deleteReader(int id) {
    return deleteReaderInternal(id);
}

LibraryManager::ModifyResult LibraryManager::modifyBook(int id, const Book& newData) {
    return modifyBookInternal(id, newData);
}

LibraryManager::ModifyResult LibraryManager::modifyReader(int id, const Reader& newData) {
    return modifyReaderInternal(id, newData);
}

std::optional<Book> LibraryManager::getBookById(int id) const {
    auto index = findBookIndexById(id);
    if (!index.has_value()) {
        return std::nullopt;
    }

    return books[*index];
}

std::optional<Reader> LibraryManager::getReaderById(int id) const {
    auto index = findReaderIndexById(id);
    if (!index.has_value()) {
        return std::nullopt;
    }

    return readers[*index];
}


LibraryManager::BorrowResult LibraryManager::borrowBook(int bookId, int readerId, const std::string& borrowDate) {
    BorrowResult result = borrowBookInternal(bookId, readerId);

    if (result == BorrowResult::Success) {
        records.emplace_back(bookId, readerId, borrowDate);
    }

    return result;
}

LibraryManager::ReturnResult LibraryManager::returnBook(int bookId, int readerId, const std::string& returnDate) {
    ReturnResult result = returnBookInternal(bookId, readerId);

    if (result == ReturnResult::Success) {
        auto recordIndex = findActiveRecordIndex(bookId, readerId);
        if (recordIndex.has_value()) {
            records[*recordIndex].setReturnDate(returnDate);
            records[*recordIndex].setIsReturned(true);
        }
    }

    return result;
}


void LibraryManager::showMenu() const{
    std::cout << "\n=============== 图书管理系统 ==================" << std::endl;
    std::cout << "1. 添加图书" << std::endl;
    std::cout << "2. 显示所有图书" << std::endl;
    std::cout << "3. 按编号查询图书" << std::endl;
    std::cout << "4. 删除图书" << std::endl;
    std::cout << "5. 修改图书信息" << std::endl;
    std::cout << "6. 添加读者" << std::endl;
    std::cout << "7. 显示所有读者" << std::endl;
    std::cout << "8. 查询读者" << std::endl;
    std::cout << "9. 删除读者" << std::endl;
    std::cout << "10. 修改读者" << std::endl;
    std::cout << "11. 借书" << std::endl;
    std::cout << "12. 还书" << std::endl;
    std::cout << "13. 保存到文件" << std::endl;
    std::cout << "14. 从文件读取" << std::endl;
    std::cout << "15. 保存读者到文件" << std::endl;
    std::cout << "16. 从读者文件读取" << std::endl;
    std::cout << "17. 显示所有借阅记录" << std::endl;
    std::cout << "18. 显示未归还借阅记录" << std::endl;
    std::cout << "19. 保存借阅记录到文件" << std::endl;
    std::cout << "20. 从借阅记录文件读取" << std::endl;
    std::cout << "21. 查询读者借阅历史" << std::endl;
    std::cout << "22. 查询图书借阅历史" << std::endl;
    std::cout << "0. 退出系统" << std::endl;

}


void LibraryManager::showBooks() const {
    if (books.empty()) {
        std::cout << "当前没有图书信息。" << std::endl;
        return;
    }

    std::cout << std::left
              << std::setw(10) << "编号"
              << std::setw(25) << "书名"
              << std::setw(20) << "作者"
              << std::setw(15) << "分类"
              << std::setw(10) << "状态"
              << std::endl;

    for (const auto& book : books) {
        book.display();
    }
}

void LibraryManager::showReaders() const {
    if (readers.empty()) {
        std::cout << "当前没有读者信息。" << std::endl;
        return;
    }
    std::cout << std::left
              << std::setw(10) << "读者编号"
              << std::setw(25) << "姓名"
              << std::setw(10) << "当前借阅数量"
              << std::endl;

    for (const auto& reader : readers) {
        std::cout << std::left
                  << std::setw(10) << reader.getId()
                  << std::setw(25) << reader .getName()
                  << std::setw(10) << reader.getBorrowedBookIds().size()
                  << std::endl;
    }

}

void LibraryManager::showAllRecords() const {
    if (records.empty()) {
        std::cout << "当前没有借阅记录。" << std::endl;
        return;
    }

    std::cout << std::left
              << std::setw(12) << "图书编号"
              << std::setw(12) << "读者编号"
              << std::setw(15) << "借阅日期"
              << std::setw(15) << "归还日期"
              << std::setw(10) << "状态"
              << std::endl;

    for (const auto& record : records) {
        std::cout << std::left
                  << std::setw(12) << record.getBookId()
                  << std::setw(12) << record.getReaderId()
                  << std::setw(15) << record.getBorrowDate()
                  << std::setw(15) << (record.getReturnDate().empty() ? "-" : record.getReturnDate())
                  << std::setw(10) << (record.getIsReturned() ? "已归还" : "未归还")
                  << std::endl;
    }
}

void LibraryManager::showUnreturnedRecords() const {
    bool hasUnreturned = false;

    for (const auto& record : records) {
        if (!record.getIsReturned()) {
            hasUnreturned = true;
            break;
        }
    }

    if (!hasUnreturned) {
        std::cout << "当前没有未归还的借阅记录。" << std::endl;
        return;
    }

    std::cout << std::left
              << std::setw(12) << "图书编号"
              << std::setw(12) << "读者编号"
              << std::setw(15) << "借阅日期"
              << std::setw(10) << "状态"
              << std::endl;

    for (const auto& record : records) {
        if (!record.getIsReturned()) {
            std::cout << std::left
                      << std::setw(12) << record.getBookId()
                      << std::setw(12) << record.getReaderId()
                      << std::setw(15) << record.getBorrowDate()
                      << std::setw(10) << "未归还"
                      << std::endl;
        }
    }
}

void LibraryManager::showReaderBorrowHistory(int readerId) const {
    bool found = false;

    for (const auto& record : records) {
        if (record.getReaderId() == readerId) {
            found = true;
            break;
        }
    }

    if (!found) {
        std::cout << "该读者暂无借阅历史。" << std::endl;
        return;
    }

    std::cout << std::left
              << std::setw(12) << "图书编号"
              << std::setw(15) << "借阅日期"
              << std::setw(15) << "归还日期"
              << std::setw(10) << "状态"
              << std::endl;

    for (const auto& record : records) {
        if (record.getReaderId() == readerId) {
            std::cout << std::left
                      << std::setw(12) << record.getBookId()
                      << std::setw(15) << record.getBorrowDate()
                      << std::setw(15) << (record.getReturnDate().empty() ? "-" : record.getReturnDate())
                      << std::setw(10) << (record.getIsReturned() ? "已归还" : "未归还")
                      << std::endl;
        }
    }
}


void LibraryManager::showBookBorrowHistory(int bookId) const {
    bool found = false;

    for (const auto& record : records) {
        if (record.getBookId() == bookId) {
            found = true;
            break;
        }
    }

    if (!found) {
        std::cout << "该图书暂无借阅历史。" << std::endl;
        return;
    }

    std::cout << std::left
              << std::setw(12) << "读者编号"
              << std::setw(15) << "借阅日期"
              << std::setw(15) << "归还日期"
              << std::setw(10) << "状态"
              << std::endl;

    for (const auto& record : records) {
        if (record.getBookId() == bookId) {
            std::cout << std::left
                      << std::setw(12) << record.getReaderId()
                      << std::setw(15) << record.getBorrowDate()
                      << std::setw(15) << (record.getReturnDate().empty() ? "-" : record.getReturnDate())
                      << std::setw(10) << (record.getIsReturned() ? "已归还" : "未归还")
                      << std::endl;
        }
    }
}

void LibraryManager::handleAddBook() {
    Book book = inputBook();

    if (addBookInternal(book)) {
        std::cout << "图书添加成功！"  << std::endl;
    } else {
        std::cout << "图书编号已存在，添加失败。" << std::endl;
    }
}

void LibraryManager::handleAddReader() {
    Reader reader = inputReader();

    if (addReaderInternal(reader)) {
        std::cout << "读者添加成功！" << std::endl;
    } else {
        std::cout << "读者编号已存在，添加失败。" << std::endl;
    }
}


void LibraryManager::handleFindBook() {
    if (books.empty()) {
        std::cout << "当前没有图书信息。" << std::endl;
        return;
    }

    int id = inputInt("请输入要查询的图书编号：", 1, 999999999);
    auto index = findBookIndexById(id);

    if(!index.has_value()) {
        std::cout << "未找到该编号对应的图书。" << std::endl;
        return;
    }

    const Book& book = books[*index];
    std::cout << "找到图书信息：" << std::endl;
    std::cout << "编号：" << book.getId() << std::endl;
    std::cout << "书名：" << book.getTitle() << std::endl;
    std::cout << "作者：" << book.getAuthor() << std::endl;
    std::cout << "分类：" << book.getCategory() << std::endl;
    std::cout << "状态：" << (book.getIsBorrowed() ? "已借出" : "可借阅") << std::endl;
}

void LibraryManager::handleFindReader() {
    if (readers.empty()) {
        std::cout << "当前没有读者信息 。" << std::endl;
        return;
    }

    int id = inputInt("请输入要查询的读者编号：", 1, 999999999);
    auto index = findReaderIndexById(id);

    if (!index.has_value()) {
        std::cout << "未找到该编号对应的读者。" << std::endl;
        return;
    }

    const Reader& reader = readers[*index];
    std::cout << "找到读者信息：" << std::endl;
    std::cout << "编号：" << reader.getId() << std::endl;
    std::cout << "姓名：" << reader.getName() << std::endl;
    std::cout << "当前借阅数量：" << reader.getBorrowedBookIds().size() << std::endl;

    if (!reader.getBorrowedBookIds().empty()) {
        std::cout << "当前借阅的图书编号：";
        for (int bookId: reader.getBorrowedBookIds()) {
            std::cout << bookId << ' ';
        }

        std::cout << std::endl;
    }
}


void LibraryManager::handleDeleteReader() {
    if (readers.empty()) {
        std::cout << "当前没有读者信息，无法删除。"  << std::endl;
        return;
    }

    int id = inputInt("请输入要删除的读者编号：", 1, 999999999);
    DeleteReaderResult result = deleteReaderInternal(id);

    switch (result) {
        case DeleteReaderResult::Success:
            std::cout << "读者删除成功！" << std::endl;
            break;
        case DeleteReaderResult::NotFound:
            std::cout << "未找到该编号对应的读者，删除失败。" << std::endl;
            break;;
        case DeleteReaderResult::HasBorrowedBooks:
            std::cout << "该读者当前仍有未归还图书，无法删除。" << std::endl;
            break;   
    }

}

void LibraryManager::handleModifyReader() {
    if (readers.empty()) {
        std::cout << "当前没有读者信息，无法修改。" << std::endl;
        return;
    }

    int id = inputInt("请输入要修改的读者编号：", 1, 999999999);
    Reader newData = inputReaderWithoutId();
    ModifyResult result = modifyReaderInternal(id, newData);

    switch (result) {
        case ModifyResult::Success:
            std::cout << "读者信息修改成功！" << std::endl;
            break;
        case ModifyResult::NotFound:
            std::cout << "未找到该编号对应的读者，修改失败！" << std::endl;
            break;
    }
}

void LibraryManager::handleShowReaderBorrowHistory() {
    if (readers.empty()) {
        std::cout << "当前没有读者信息，无法查询借阅历史。" << std::endl;
        return;
    }

    int readerId = inputInt("请输入要查询借阅历史的读者编号：", 1, 999999999);
    auto readerIndex = findReaderIndexById(readerId);

    if (!readerIndex.has_value()) {
        std::cout << "未找到该编号对应的读者。" << std::endl;
        return;
    }

    std::cout << "读者 " << readers[*readerIndex].getName() << " 的借阅历史如下：" << std::endl;
    showReaderBorrowHistory(readerId);
}

void LibraryManager::handleShowBookBorrowHistory() {
    if (books.empty()) {
        std::cout << "当前没有图书信息，无法查询借阅历史。" << std::endl;
        return;
    }

    int bookId = inputInt("请输入要查询借阅历史的图书编号：", 1, 999999999);
    auto bookIndex = findBookIndexById(bookId);

    if (!bookIndex.has_value()) {
        std::cout << "未找到该编号对应的图书。" << std::endl;
        return;
    }

    std::cout << "图书 " << books[*bookIndex].getTitle() << " 的借阅历史如下：" << std::endl;
    showBookBorrowHistory(bookId);
}


void LibraryManager::handleDeleteBook() {
    if (books.empty()) {
        std::cout << "当前没有图书信息，无法删除。" << std::endl;
        return;
    }

    int id = inputInt("请输入要删除的图书编号：", 1, 999999999);
    DeleteResult result = deleteBookInternal(id);

    switch (result) {
        case DeleteResult::NotFound:
            std::cout << "未找到该编号对应的图书，删除失败。" << std::endl;   
            break;
        case DeleteResult::Success:
            std::cout << "删除成功！" << std::endl;
            break;

    }
}

void LibraryManager::handleModifyBook() {
    if (books.empty()) {
        std::cout << "当前没有图书信息，无法修改。" << std::endl;
        return;
    }

    int id = inputInt("请输入要修改的图书编号：", 1, 999999999);
    Book newData = inputBookDataWithoutId();
    ModifyResult result = modifyBookInternal(id, newData);

    switch (result) {
        case ModifyResult::NotFound:
            std::cout << "未找到该编号对应的图书，修改失败。" << std::endl;
            break;
        case ModifyResult::Success:
            std::cout << "修改成功！" << std::endl;
            break;
    }
}

void LibraryManager::handleBorrowBook() {
    if (books.empty()) {
        std::cout << "当前没有图书信息，无法借书。" << std::endl;
        return;
    }

    if (readers.empty()) {
        std::cout << "当前没有读者信息，无法借书。" << std::endl;
        return;
    }

    int bookId = inputInt("请输入要借阅的图书编号：", 1, 999999999);
    int readerId = inputInt("请输入借阅者编号：", 1, 999999999);
    std::string borrowDate = inputDate("请输入借阅日期(如 2026-04-08)：");
    BorrowResult result = borrowBookInternal(bookId, readerId);

    switch (result){
        case BorrowResult::Success:
            records.emplace_back(bookId, readerId, borrowDate);
            std::cout << "借书成功！" << std::endl;
            break;
        case BorrowResult::BookNotFound:
            std::cout << "未找到该编号对应的图书, 借书失败。" << std::endl;
            break;
        case BorrowResult::ReaderNotFound:
            std::cout << "未找到该编号对应的读者, 借书失败。" << std::endl;
            break;
        case BorrowResult::AlreadyBorrowed:
            std::cout << "图书已借出，无法重复借阅。" << std::endl;
            break;
    }
}


void LibraryManager::handleReturnBook() {
    if (books.empty()) {
        std::cout << "当前没有图书信息，无法还书。" << std::endl;
        return;
    }

    if (readers.empty()) {
        std::cout << "当前没有读者信息，无法还书。" << std::endl;
        return;
    }

    int bookId = inputInt("请输入要归还的图书编号：", 1, 999999999);
    int readerId = inputInt("请输入归还者编号：", 1, 999999999);
    std::string returnDate = inputDate("请输入归还日期(如 2026-04-08)：");


    ReturnResult result = returnBookInternal(bookId, readerId);

    switch (result){
        case ReturnResult::Success: {
            auto recordIndex = findActiveRecordIndex(bookId, readerId);
            if (recordIndex.has_value()) {
                records[*recordIndex].setReturnDate(returnDate);
                records[*recordIndex].setIsReturned(true);
            }
            std::cout << "还书成功！" << std::endl;
            break;
        }
        case ReturnResult::BookNotFound:
            std::cout << "未找到该编号对应的图书, 还书失败。" << std::endl;
            break;
        case ReturnResult::ReaderNotFound:
            std::cout << "未找到该编号对应的读者, 还书失败。" << std::endl;
            break;
        case ReturnResult::NotBorrowed:
            std::cout << "该图书当前未借出，无需归还。" << std::endl;
            break;
        case ReturnResult::BorrowedByOtherReader:
            std::cout << "该图书并非由该读者借阅，无法归还。" << std::endl;
            break;
    }
}

LibraryManager::SaveResult LibraryManager::saveToFile(const std::string& filename) const {
    std::ofstream fout(filename);

    if (!fout.is_open()) {
        return SaveResult::OpenFailed;
    }

    for (const auto& book : books) {
        fout << book.getId() << ','
             << book.getTitle() << ','
             << book.getAuthor() << ','
             << book.getCategory() << ','
             << (book.getIsBorrowed() ? 1 : 0) << ','
             << book.getBorrowerReaderId() << '\n';
    }
    return SaveResult::Success;
}

LibraryManager::LoadResult LibraryManager::loadFromFile(const std::string& filename) {
    std::ifstream fin(filename);

    if(!fin.is_open()) {
        return LoadResult::FileNotFound;
    }

    std::vector<Book> tempBooks;
    std::string line;

    while (std::getline(fin, line)) {
        if (line.empty()) {
            continue;
        }

        std::stringstream ss(line);
        std::string idStr;
        std::string title;
        std::string author;
        std::string category;
        std::string borrowedStr;
        std::string borrowerReaderIdStr;

        if (!std::getline(ss, idStr, ',') ||
            !std::getline(ss, title, ',') ||
            !std::getline(ss, author, ',') ||
            !std::getline(ss, category, ',') ||
            !std::getline(ss, borrowedStr, ',') ||
            !std::getline(ss, borrowerReaderIdStr)) {
                return LoadResult::ParseError;
        }
        try {
                int id = std::stoi(idStr);
                int borrowedValue = std::stoi(borrowedStr);
                int borrowerReaderId = std::stoi(borrowerReaderIdStr);

                if (borrowedValue != 0 && borrowedValue != 1) {
                    return LoadResult::ParseError;
                }

                bool isBorrowed = (borrowedValue == 1);
                if (!isBorrowed && borrowerReaderId != -1) {
                    return LoadResult::ParseError;
                }

                if (isBorrowed && borrowerReaderId == -1) {
                    return LoadResult::ParseError;
                }

                bool duplicate = false;
                for (const auto& book : tempBooks) {
                    if (book.getId() == id) {
                        duplicate = true;
                        break;
                    }
                }

                if (duplicate) {
                    return LoadResult::DuplicateId;
                }

                tempBooks.emplace_back(id, title, author, category, isBorrowed, borrowerReaderId);
            } catch (...) {
                return LoadResult::ParseError;
            }         
    }
    books = std::move(tempBooks);
    return LoadResult::Success;

}


LibraryManager::SaveResult LibraryManager::saveReadersToFile(const std::string& filename) const{
    std::ofstream fout(filename);

    if (!fout.is_open()) {
        return SaveResult::OpenFailed;
    }

    for (const auto& reader : readers) {
        fout << reader.getId() << ","
             << reader.getName() << ",";
        
        const std::vector<int>& borrowedBookIds = reader.getBorrowedBookIds();
        for (std::size_t i = 0; i < borrowedBookIds.size(); ++i) {
            fout << borrowedBookIds[i];
            if (i + 1 < borrowedBookIds.size()) {
                fout << '|';

            }
        }

        fout << '\n';
    }

    return SaveResult::Success;

}


LibraryManager::LoadResult LibraryManager::loadReadersFromFile(const std::string& filename) {
    std::ifstream fin(filename);

    if(!fin.is_open()) {
        return LoadResult::FileNotFound;
    }

    std::vector<Reader> tempReaders;
    std::string line;

    while (std::getline(fin, line)) {
        if (line.empty()) {
            continue;
        }

        std::stringstream ss(line);
        std::string idStr;
        std::string name;
        std::string borrowedBooksStr;

        if (!std::getline(ss, idStr, ',') ||
            !std::getline(ss, name, ',')
        ) {
            return LoadResult::ParseError;
        }

        if (name.empty()) {
            return LoadResult::ParseError;
        }

        if(!std::getline(ss, borrowedBooksStr)) {
            borrowedBooksStr = "";
        } 

        try {
            int id = std::stoi(idStr);

            bool duplicate = false;
            for (const auto& reader : tempReaders) {
                if (reader.getId() == id) {
                    duplicate = true;
                    break;
                }
            }

            if (duplicate) {
                return LoadResult::DuplicateId;
            }

            Reader reader(id, name);
            std::vector<int> borrowedBookIds;

            if (!borrowedBooksStr.empty() && borrowedBooksStr.back() == '|') {
                return LoadResult::ParseError;
            }
            std::stringstream borrowedSs(borrowedBooksStr);
            std::string bookIdStr;

            while (std::getline(borrowedSs, bookIdStr, '|')) {
                if (bookIdStr.empty()) {
                    return LoadResult::ParseError;
                }

                int bookId = std::stoi(bookIdStr);
                borrowedBookIds.push_back(bookId);

            }

            reader.setBorrowedBookIds(borrowedBookIds);
            tempReaders.push_back(reader);
        } catch(...) {
            return LoadResult::ParseError;
        }
    }
    readers = std::move(tempReaders);
    return LoadResult::Success;
}

LibraryManager::SaveResult LibraryManager::saveRecordsToFile(const std::string& filename) const {
    std::ofstream fout(filename);

    if (!fout.is_open()) {
        return SaveResult::OpenFailed;
    }

    for (const auto& record : records) {
        fout << record.getBookId() << ','
             << record.getReaderId() << ','
             << record.getBorrowDate() << ','
             << record.getReturnDate() << ','
             << (record.getIsReturned() ? 1 : 0) << '\n';
    }

    return SaveResult::Success;
}


LibraryManager::LoadResult LibraryManager::loadRecordsFromFile(const std::string& filename) {
    std::ifstream fin(filename);

    if (!fin.is_open()) {
        return LoadResult::FileNotFound;
    }

    std::vector<BorrowRecord> tempRecords;
    std::string line;

    while (std::getline(fin, line)) {
        if (line.empty()) {
            continue;
        }

        std::stringstream ss(line);
        std::string bookIdStr;
        std::string readerIdStr;
        std::string borrowDate;
        std::string returnDate;
        std::string isReturnedStr;

        if (!std::getline(ss, bookIdStr, ',') ||
            !std::getline(ss, readerIdStr, ',') ||
            !std::getline(ss, borrowDate, ',') ||
            !std::getline(ss, returnDate, ',') ||
            !std::getline(ss, isReturnedStr)) {
            return LoadResult::ParseError;
        }

        try {
            int bookId = std::stoi(bookIdStr);
            int readerId = std::stoi(readerIdStr);
            int isReturnedValue = std::stoi(isReturnedStr);

            if (isReturnedValue != 0 && isReturnedValue != 1) {
                return LoadResult::ParseError;
            }

            bool isReturned = (isReturnedValue == 1);

            if (borrowDate.empty()) {
                return LoadResult::ParseError;
            }

            if (!isReturned && !returnDate.empty()) {
                return LoadResult::ParseError;
            }

            if(isReturned && returnDate.empty()) {
                return LoadResult::ParseError;
            }

            BorrowRecord record(bookId, readerId, borrowDate);
            record.setReturnDate(returnDate);
            record.setIsReturned(isReturned);

            tempRecords.push_back(record);
        } catch (...) {
            return LoadResult::ParseError;
        }
    }

    records = std::move(tempRecords);
    return LoadResult::Success;
}


void LibraryManager::run() {
    LoadResult loadResult =  loadFromFile("books.csv");
    switch (loadResult) {
        case LoadResult::Success:
            std::cout << "图书数据加载成功。" << std::endl;
            break;
        case LoadResult::FileNotFound:
            std::cout << "未找到图书数据文件，程序将以空数据启动。" << std::endl;
            break;
        case LoadResult::ParseError:
            std::cout << "图书数据文件格式错误，加载失败。" << std::endl;
            break;
        case LoadResult::DuplicateId:
            std::cout << "图书数据文件中存在重复编号，加载失败。" << std::endl;
            break;
    }

    LoadResult readerLoadResult = loadReadersFromFile("readers.csv");
    switch (readerLoadResult) {
        case LoadResult::Success:
            std::cout << "读者数据加载成功。" << std::endl;
            break;
        case LoadResult::FileNotFound:
            std::cout << "未找到读者数据文件，程序将以空数据启动。" << std::endl;
            break;
        case LoadResult::ParseError:
            std::cout << "读者数据文件格式错误，加载失败。" << std::endl;
            break;
        case LoadResult::DuplicateId:
            std::cout << "读者数据文件中存在重复编号，加载失败。" << std::endl;
            break;

    }

    ValidationResult validationResult = validateBorrowRelations();

    switch (validationResult) {
        case ValidationResult::Success:
            std::cout << "借阅关系校验通过。" << std::endl;
            break;
        case ValidationResult::BorrowedBookReaderMissing:
            std::cout << "借阅关系校验失败：存在已借出图书，但对应读者不存在或无效。" << std::endl;
            break;
        case ValidationResult::BorrowedBokkNotInReaderList:
            std::cout << "借阅关系校验失败：图书显示已被某读者借阅，但该读者记录中没有这本书。" << std::endl;
            break;
        case ValidationResult::UnborrowedBookHasReader:
            std::cout << "借阅关系校验失败：图书未借出，但却保存了借阅者编号。" << std::endl;
            break;
        case ValidationResult::ReaderBorrowedBookMissing:
            std::cout << "借阅关系校验失败：读者借阅列表中存在不存在的图书编号。" << std::endl;
            break;
        case ValidationResult::ReaderBorrowedBookStatusMismatch:
            std::cout << "借阅关系校验失败：读者记录借了某本书，但图书状态并非已借出。" << std::endl;
            break;
        case ValidationResult::ReaderBorrowedBookOwnerMismatch:
            std::cout << "借阅关系校验失败：读者记录借了某本书，但图书记录的借阅者不是该读者。" << std::endl;
            break;
    }

    LoadResult recordLoadResult = loadRecordsFromFile("records.csv");
    switch (recordLoadResult) {
        case LoadResult::Success:
            std::cout << "借阅记录数据加载成功。" << std::endl;
            break;
        case LoadResult::FileNotFound:
            std::cout << "未找到借阅记录数据文件，程序将以空数据启动。" << std::endl;
            break;
        case LoadResult::ParseError:
            std::cout << "借阅记录数据文件格式错误，加载失败。" << std::endl;
            break;
        case LoadResult::DuplicateId:
            std::cout << "借阅记录数据文件中存在重复编号，加载失败。" << std::endl;
            break;
    }

    while (true) {
        showMenu();
        int choice = inputInt("请选择功能：", 0, 22);

        switch (choice) {
            case 1:
                handleAddBook();
                break;
            case 2:
                showBooks();
                break;
            case 3:
                handleFindBook();
                break;
            case 4:
                handleDeleteBook();
                break;
            case 5:
                handleModifyBook();
                break;
            case 6:
                handleAddReader();
                break;
            case 7:
                showReaders();
                break;
            case 8:
                handleFindReader();
                break;
            case 9:
                handleDeleteReader();
                break;
            case 10:
                handleModifyReader();
                break;
            
            case 11:
                handleBorrowBook();
                break;
            case 12:
                handleReturnBook();
                break;
            case 13:{
                SaveResult saveResult =  saveToFile("books.csv");
                if (saveResult == SaveResult::Success) {
                    std::cout << "图书信息已成功保存到books.csv文件中。" << std::endl;
                } else {
                    std::cout << "文件打开失败，无法保存。" << std::endl;
                }
                break;
            }
            case 14:{
                LoadResult result =  loadFromFile("books.csv");
                switch (result) {
                    case LoadResult::Success:
                        std::cout << "图书数据加载成功。" << std::endl;
                        break;
                    case LoadResult::FileNotFound:
                        std::cout << "未找到图书数据文件，程序将以空数据启动。" << std::endl;
                        break;
                    case LoadResult::ParseError:
                        std::cout << "图书数据文件格式错误，加载失败。" << std::endl;
                        break;
                    case LoadResult::DuplicateId:
                        std::cout << "图书数据文件中存在重复编号，加载失败。" << std::endl;
                        break;
                }
                break;
            }
            case 15:{
                SaveResult readerSaveResult = saveReadersToFile("readers.csv");
                if (readerSaveResult == SaveResult::Success) {
                    std::cout << "读者信息已成功保存到reader.csv文件中。" << std::endl;
                } else {
                    std::cout << "文件打开失败，读者信息无法保存。" << std::endl;
                }
                break;
            }
            case 16:{
                LoadResult readerLoadResult = loadReadersFromFile("readers.csv");
                switch (readerLoadResult) {
                    case LoadResult::Success:
                        std::cout << "读者数据加载成功。" << std::endl;
                        break;
                    case LoadResult::FileNotFound:
                        std::cout << "未找到读者数据文件，程序将以空数据启动。" << std::endl;
                        break;
                    case LoadResult::ParseError:
                        std::cout << "读者数据文件格式错误，加载失败。" << std::endl;
                        break;
                    case LoadResult::DuplicateId:
                        std::cout << "读者数据文件中存在重复编号，加载失败。" << std::endl;
                        break;
                }
                break;
            }

            case 17:
                showAllRecords();
                break;
            case 18:
                showUnreturnedRecords();
                break;    
            case 19: {
                SaveResult recordSaveResult = saveRecordsToFile("records.csv");
                if (recordSaveResult == SaveResult::Success) {
                    std::cout << "借阅记录已成功保存到 records.csv 文件中。" << std::endl;
                } else {
                    std::cout << "文件打开失败，借阅记录无法保存。" << std::endl;
                }
                break;
            }
                
            case 20: {
                LoadResult recordLoadResult = loadRecordsFromFile("records.csv");
                switch (recordLoadResult) {
                    case LoadResult::Success:
                        std::cout << "借阅记录数据加载成功。" << std::endl;
                        break;
                    case LoadResult::FileNotFound:
                        std::cout << "未找到借阅记录数据文件，程序将以空数据启动。" << std::endl;
                        break;
                    case LoadResult::ParseError:
                        std::cout << "借阅记录数据文件格式错误，加载失败。" << std::endl;
                        break;
                    case LoadResult::DuplicateId:
                        std::cout << "借阅记录数据文件中存在重复编号，加载失败。" << std::endl;
                        break;
                }
                break;
            }

            case 21:
                handleShowReaderBorrowHistory();
                break;
            case 22:
                handleShowBookBorrowHistory();
                break;
                
            case 0: {
                SaveResult saveResult =  saveToFile("books.csv");
                if (saveResult == SaveResult::Success) {
                    std::cout << "图书信息已成功保存到books.csv文件中。" << std::endl;
                } else {
                    std::cout << "文件打开失败，无法保存。" << std::endl;
                }
                SaveResult readerSaveResult = saveReadersToFile("readers.csv");
                if (readerSaveResult == SaveResult::Success) {
                    std::cout << "读者信息已成功保存到reader.csv文件中。" << std::endl;
                } else {
                    std::cout << "文件打开失败，读者信息无法保存。" << std::endl;
                }

                SaveResult recordSaveResult = saveRecordsToFile("records.csv");
                if (recordSaveResult == SaveResult::Success) {
                    std::cout << "借阅记录已成功保存到 records.csv 文件中。" << std::endl;
                } else {
                    std::cout << "文件打开失败，借阅记录无法保存。" << std::endl;
                }

                return;
            }
                
        }
    }
    
}