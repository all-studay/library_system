#include "MainWindow.h"
#include "AddBookDialog.h"
#include "LibraryManager.h"
#include "AddReaderDialog.h"
#include "BorrowBookDialog.h"
#include "ReturnBookDialog.h"
#include "ReaderHistoryDialog.h"
#include "BookHistoryDialog.h"
#include "EditBookDialog.h"
#include "EditReaderDialog.h"

#include <QCloseEvent>
#include <QComboBox>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QStatusBar>
#include <QTabWidget>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QVBoxLayout>
#include <QWidget>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent),
      manager(new LibraryManager()),
      booksFilePath("books.csv"),
      readersFilePath("readers.csv"),
      recordsFilePath("records.csv"),
      selectedBookId(-1),
      selectedReaderId(-1),
      centralWidgetContainer(nullptr),
      tabWidget(nullptr),
      bookSearchEdit(nullptr),
      bookStatusFilterBox(nullptr),
      bookTable(nullptr),
      readerTable(nullptr),
      recordTable(nullptr),
      refreshButton(nullptr),
      addBookButton(nullptr),
      deleteBookButton(nullptr),
      modifyBookButton(nullptr),
      addReaderButton(nullptr),
      deleteReaderButton(nullptr),
      modifyReaderButton(nullptr),
      borrowBookButton(nullptr),
      returnBookButton(nullptr),
      saveAllButton(nullptr),
      showUnreturnedButton(nullptr),
      showReaderHistoryButton(nullptr),
      showBookHistoryButton(nullptr),
      selectedBookLabel(nullptr),
      selectedReaderLabel(nullptr) {
    setupUi();
    setupConnections();
    manager->initialize(booksFilePath, readersFilePath, recordsFilePath);
    refreshAllTables();
}

MainWindow::~MainWindow() {
    delete manager;
}

void MainWindow::closeEvent(QCloseEvent* event) {
    QMessageBox::StandardButton reply = QMessageBox::question(
        this,
        "退出确认",
        "是否在退出前保存当前数据？",
        QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel,
        QMessageBox::Yes
    );

    if (reply == QMessageBox::Yes) {
        LibraryManager::SaveResult bookResult = manager->saveToFile(booksFilePath);
        LibraryManager::SaveResult readerResult = manager->saveReadersToFile(readersFilePath);
        LibraryManager::SaveResult recordResult = manager->saveRecordsToFile(recordsFilePath);

        if (bookResult == LibraryManager::SaveResult::Success &&
            readerResult == LibraryManager::SaveResult::Success &&
            recordResult == LibraryManager::SaveResult::Success) {
                event->accept();
        } else {
            QString errorMessage = "保存失败：\n";

            if (bookResult != LibraryManager::SaveResult::Success) {
                errorMessage += "- 图书数据保存失败\n";
            }
            if (readerResult != LibraryManager::SaveResult::Success) {
                errorMessage += "- 读者数据保存失败\n";
            }
            if (recordResult != LibraryManager::SaveResult::Success) {
                errorMessage += "- 借阅记录保存失败\n";
            }

            QMessageBox::warning(this, "退出失败", errorMessage);
            event->ignore();
        }

    } else if (reply == QMessageBox::No) {
        event->accept();
    } else {
        event->ignore();
    }
}

void MainWindow::setupUi() {
    resize(1100, 700);
    setWindowTitle("图书管理系统 - Qt Widgets");

    centralWidgetContainer = new QWidget(this);
    setCentralWidget(centralWidgetContainer);

    auto* mainLayout = new QHBoxLayout(centralWidgetContainer);

    auto* leftLayout = new QVBoxLayout();
    refreshButton = new QPushButton("刷新数据", this);
    addBookButton = new QPushButton("添加图书", this);
    deleteBookButton = new QPushButton("删除图书", this);
    modifyBookButton = new QPushButton("修改图书", this);
    addReaderButton = new QPushButton("添加读者", this);
    deleteReaderButton = new QPushButton("删除读者", this);
    modifyReaderButton = new QPushButton("修改读者", this);
    borrowBookButton = new QPushButton("借书", this);
    returnBookButton = new QPushButton("还书", this);
    saveAllButton = new QPushButton("保存全部", this);
    showUnreturnedButton = new QPushButton("显示未归还记录", this);
    showReaderHistoryButton = new QPushButton("查询读者借阅历史", this);
    showBookHistoryButton = new QPushButton("查询图书借阅历史", this);


    leftLayout->addWidget(refreshButton);
    leftLayout->addWidget(addBookButton);
    leftLayout->addWidget(deleteBookButton);
    leftLayout->addWidget(modifyBookButton);
    leftLayout->addWidget(addReaderButton);
    leftLayout->addWidget(deleteReaderButton);
    leftLayout->addWidget(modifyReaderButton);
    leftLayout->addWidget(borrowBookButton);
    leftLayout->addWidget(returnBookButton);
    leftLayout->addWidget(saveAllButton);
    leftLayout->addWidget(showUnreturnedButton);
    leftLayout->addWidget(showReaderHistoryButton);
    leftLayout->addWidget(showBookHistoryButton);
    leftLayout->addStretch();

    tabWidget = new QTabWidget(this);
    bookSearchEdit = new QLineEdit(this);
    bookSearchEdit->setPlaceholderText("搜索图书编号、书名、作者或分类");

    bookStatusFilterBox = new QComboBox(this);
    bookStatusFilterBox->addItem("全部");
    bookStatusFilterBox->addItem("可借阅");
    bookStatusFilterBox->addItem("已借出");


    bookTable = new QTableWidget(this);
    bookTable->setColumnCount(6);
    bookTable->setHorizontalHeaderLabels(
        {"编号", "书名", "作者", "分类", "状态", "借阅者编号"});
    bookTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    bookTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    bookTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    bookTable->setSortingEnabled(true);

    readerTable = new QTableWidget(this);
    readerTable->setColumnCount(3);
    readerTable->setHorizontalHeaderLabels(
        {"编号", "姓名", "当前借阅数量"});
    readerTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    readerTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    readerTable->setSelectionBehavior(QAbstractItemView::SelectRows);

    recordTable = new QTableWidget(this);
    recordTable->setColumnCount(5);
    recordTable->setHorizontalHeaderLabels(
        {"图书编号", "读者编号", "借阅日期", "归还日期", "状态"});
    recordTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    recordTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    recordTable->setSelectionBehavior(QAbstractItemView::SelectRows);

    QWidget* bookPage = new QWidget(this);
    QVBoxLayout* bookPageLayout = new QVBoxLayout(bookPage);

    QHBoxLayout* bookFilterLayout = new QHBoxLayout();
    bookFilterLayout->addWidget(bookSearchEdit);
    bookFilterLayout->addWidget(bookStatusFilterBox);

    bookPageLayout->addLayout(bookFilterLayout);
    bookPageLayout->addWidget(bookTable);

    tabWidget->addTab(bookPage, "图书");

    tabWidget->addTab(readerTable, "读者");
    tabWidget->addTab(recordTable, "借阅记录");

    mainLayout->addLayout(leftLayout, 1);
    mainLayout->addWidget(tabWidget, 4);

    selectedBookLabel = new QLabel("当前选中图书编号：无", this);
    selectedReaderLabel = new QLabel("当前选中图书编号：无", this);

    statusBar()->addPermanentWidget(selectedBookLabel);
    statusBar()->addPermanentWidget(selectedReaderLabel);

}

void MainWindow::setupConnections() {
    connect(refreshButton, &QPushButton::clicked, this, &MainWindow::onRefreshData);
    connect(addBookButton, &QPushButton::clicked, this, &MainWindow::onAddBook);
    connect(deleteBookButton, &QPushButton::clicked, this, &MainWindow::onDeleteBook);
    connect(modifyBookButton, &QPushButton::clicked, this, &MainWindow::onModifyBook);
    connect(addReaderButton, &QPushButton::clicked, this, &MainWindow::onAddReader);
    connect(deleteReaderButton, &QPushButton::clicked, this, &MainWindow::onDeleteReader);
    connect(modifyReaderButton, &QPushButton::clicked, this, &MainWindow::onModifyReader);
    connect(borrowBookButton, &QPushButton::clicked, this, &MainWindow::onBorrowBook);
    connect(returnBookButton, &QPushButton::clicked, this, &MainWindow::onReturnBook);
    connect(saveAllButton, &QPushButton::clicked, this, &MainWindow::onSaveAll);
    connect(showUnreturnedButton, &QPushButton::clicked, this, &MainWindow::onShowUnreturnedRecords);
    connect(showReaderHistoryButton, &QPushButton::clicked, this, &MainWindow::onShowReaderBorrowHistory);
    connect(showBookHistoryButton, &QPushButton::clicked, this, &MainWindow::onShowBookBorrowHistory);

    connect(bookTable, &QTableWidget::cellClicked, this, &MainWindow::onBookTableCellClicked);
    connect(bookTable, &QTableWidget::cellDoubleClicked, this, &MainWindow::onBookTableCellDoubleClicked);

    connect(readerTable, &QTableWidget::cellClicked, this, &MainWindow::onReaderTableCellClicked);
    connect(readerTable, &QTableWidget::cellDoubleClicked, this, &MainWindow::onReaderTableCellDoubleClicked);


    connect(bookSearchEdit, &QLineEdit::textChanged, this, &MainWindow::onBookFilterChanged);
    connect(bookStatusFilterBox, &QComboBox::currentTextChanged, this, &MainWindow::onBookFilterChanged);
}

void MainWindow::refreshAllTables() {
    refreshBookTable();
    refreshReaderTable();
    refreshRecordTable();
}

void MainWindow::refreshBookTable() {
    const auto& books = manager->getBooks();
    bookTable->setRowCount(static_cast<int>(books.size()));

    for (int row = 0; row < static_cast<int>(books.size()); ++row) {
        const auto& book = books[row];

        bookTable->setItem(row, 0, new QTableWidgetItem(QString::number(book.getId())));
        bookTable->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(book.getTitle())));
        bookTable->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(book.getAuthor())));
        bookTable->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(book.getCategory())));
        bookTable->setItem(row, 4, new QTableWidgetItem(book.getIsBorrowed() ? "已借出" : "可借阅"));
        bookTable->setItem(row, 5, new QTableWidgetItem(QString::number(book.getBorrowerReaderId())));
    }

    applyBookFilter();
}

void MainWindow::refreshReaderTable() {
    const auto& readers = manager->getReaders();
    readerTable->setRowCount(static_cast<int>(readers.size()));

    for (int row = 0; row < static_cast<int>(readers.size()); ++row) {
        const auto& reader = readers[row];

        readerTable->setItem(row, 0, new QTableWidgetItem(QString::number(reader.getId())));
        readerTable->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(reader.getName())));
        readerTable->setItem(
            row, 2,
            new QTableWidgetItem(QString::number(static_cast<int>(reader.getBorrowedBookIds().size())))
        );
    }
}

void MainWindow::refreshRecordTable() {
    const auto& records = manager->getRecords();
    recordTable->setRowCount(static_cast<int>(records.size()));

    for (int row = 0; row < static_cast<int>(records.size()); ++row) {
        const auto& record = records[row];

        recordTable->setItem(row, 0, new QTableWidgetItem(QString::number(record.getBookId())));
        recordTable->setItem(row, 1, new QTableWidgetItem(QString::number(record.getReaderId())));
        recordTable->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(record.getBorrowDate())));
        recordTable->setItem(
            row, 3,
            new QTableWidgetItem(record.getReturnDate().empty()
                                     ? "-"
                                     : QString::fromStdString(record.getReturnDate()))
        );
        recordTable->setItem(row, 4, new QTableWidgetItem(record.getIsReturned() ? "已归还" : "未归还"));
    }
}

void MainWindow::onAddBook() {
    AddBookDialog dialog(this);

    if(dialog.exec() != QDialog::Accepted) {
        return;
    }

    Book book = dialog.getBook();

    if (book.getId() <= 0) {
        QMessageBox::warning(this, "输入错误", "图书编号必须为正整数。");
        return;
    }
    if (book.getTitle().empty()) {
        QMessageBox::warning(this, "输入错误", "书名不能为空。");
        return;
    }
    if (book.getAuthor().empty()) {
        QMessageBox::warning(this, "输入错误", "作者不能为空。");
        return;
    }
    if (book.getCategory().empty()) {
        QMessageBox::warning(this, "输入错误", "分类不能为空。");
        return;
    }

    bool success = manager->addBook(book);

    if (success) {
        refreshBookTable();
        QMessageBox::information(this, "添加成功", "图书已添加成功。");
    } else {
        QMessageBox::warning(this, "添加失败", "图书编号已存在，无法重复添加。");
    }
}

void MainWindow::onAddReader() {
    AddReaderDialog dialog(this);

    if (dialog.exec() != QDialog::Accepted) {
        return;
    }

    Reader reader = dialog.getReader();

    if (reader.getId() <= 0) {
        QMessageBox::warning(this, "输入错误", "读者编号必须为正整数。");
        return;
    }

    if (reader.getName().empty()) {
        QMessageBox::warning(this, "输入错误", "读者姓名不能为空。");
        return;
    }

    bool success = manager->addReader(reader);

    if (success) {
        refreshReaderTable();
        QMessageBox::information(this, "添加成功", "读者已成功添加。");
    } else {
        QMessageBox::warning(this, "添加失败", "读者编号已存在，无法重复添加。");
    }
}

void MainWindow::onBorrowBook() {
    BorrowBookDialog dialog(this);

    dialog.setBookId(selectedBookId);
    dialog.setReaderId(selectedReaderId);

    if (dialog.exec() != QDialog::Accepted) {
        return;
    }

    int bookId = dialog.getBookId();
    int readerId = dialog.getReaderId();
    std::string borrowDate = dialog.getBorrowDate();

    if (bookId <= 0) {
        QMessageBox::warning(this, "输入错误", "图书编号必须为正整数。");
        return;
    }

    if (readerId <= 0) {
        QMessageBox::warning(this, "输入错误", "读者编号必须为正整数。");
        return;
    }

    if (borrowDate.empty()) {
        QMessageBox::warning(this, "输入错误", "借阅日期不能为空。");
        return;
    }

    LibraryManager::BorrowResult result = manager->borrowBook(bookId, readerId, borrowDate);

    switch (result) {
        case LibraryManager::BorrowResult::Success:
            refreshAllTables();
            QMessageBox::information(this, "借书成功", "图书借阅成功。");
            break;
        case LibraryManager::BorrowResult::BookNotFound:
            QMessageBox::warning(this, "借书失败", "未找到对应图书编号。");
            break;
        case LibraryManager::BorrowResult::ReaderNotFound:
            QMessageBox::warning(this, "借书失败", "未找到对应读者编号。");
            break;
        case LibraryManager::BorrowResult::AlreadyBorrowed:
            QMessageBox::warning(this, "借书失败", "该图书已被借出。");
            break;
    }
}

void MainWindow::onReturnBook() {
    ReturnBookDialog dialog(this);
    dialog.setBookId(selectedBookId);
    dialog.setReaderId(selectedReaderId);


    if (dialog.exec() != QDialog::Accepted) {
        return;
    }

    int bookId = dialog.getBookId();
    int readerId = dialog.getReaderId();
    std::string returnDate = dialog.getReturnDate();

    if (bookId <= 0) {
        QMessageBox::warning(this, "输入错误", "图书编号必须为正整数。");
        return;
    }

    if (readerId <= 0) {
        QMessageBox::warning(this, "输入错误", "读者编号必须为正整数。");
        return;
    }

    if (returnDate.empty()) {
        QMessageBox::warning(this, "输入错误", "归还日期不能为空。");
        return;
    }

    LibraryManager::ReturnResult result = manager->returnBook(bookId, readerId, returnDate);

    switch (result) {
        case LibraryManager::ReturnResult::Success:
            refreshAllTables();
            QMessageBox::information(this, "还书成功", "图书归还成功。");
            break;
        case LibraryManager::ReturnResult::BookNotFound:
            QMessageBox::warning(this, "还书失败", "未找到对应图书编号。");
            break;
        case LibraryManager::ReturnResult::ReaderNotFound:
            QMessageBox::warning(this, "还书失败", "未找到对应读者编号。");
            break;
        case LibraryManager::ReturnResult::NotBorrowed:
            QMessageBox::warning(this, "还书失败", "该图书当前未借出。");
            break;
        case LibraryManager::ReturnResult::BorrowedByOtherReader:
            QMessageBox::warning(this, "还书失败", "该图书并非由该读者借阅。");
            break;
    }
}

void MainWindow::onSaveAll() {
    LibraryManager::SaveResult bookResult = manager->saveToFile(booksFilePath);
    LibraryManager::SaveResult readerResult = manager->saveReadersToFile(readersFilePath);
    LibraryManager::SaveResult recordResult = manager->saveRecordsToFile(recordsFilePath);

    if (bookResult == LibraryManager::SaveResult::Success &&
        readerResult == LibraryManager::SaveResult::Success &&
        recordResult == LibraryManager::SaveResult::Success
    ) {
        QMessageBox::information(this, "保存成功", "图书、读者和借阅记录已全部保存。");
    } else {
        QString errorMessage = "保存失败：\n";
        if (bookResult != LibraryManager::SaveResult::Success) {
            errorMessage += "- 图书数据保存失败\n";
        }
        if (readerResult != LibraryManager::SaveResult::Success) {
            errorMessage += "- 读者数据保存失败\n";
        }
        if (recordResult != LibraryManager::SaveResult::Success) {
            errorMessage += "- 借阅记录保存失败\n";
        }
        QMessageBox::warning(this, "保存失败", errorMessage);
    }
}


void MainWindow::onRefreshData() {
    LibraryManager::LoadResult bookResult = manager->loadFromFile(booksFilePath);
    LibraryManager::LoadResult readerResult = manager->loadReadersFromFile(readersFilePath);
    LibraryManager::LoadResult recordResult = manager->loadRecordsFromFile(recordsFilePath);

    selectedBookId = -1;
    selectedReaderId = -1;
    selectedBookLabel->setText("当前选中图书编号：无");
    selectedReaderLabel->setText("当前选中读者编号：无");

    refreshAllTables();

    if (bookResult == LibraryManager::LoadResult::Success &&
        readerResult == LibraryManager::LoadResult::Success &&
        recordResult == LibraryManager::LoadResult::Success
    ) {
        QMessageBox::information(this, "刷新成功", "图书、读者和借阅记录已重新加载。");
    } else {
        QString errorMessage = "保存失败：\n";
        if (bookResult != LibraryManager::LoadResult::Success) {
            errorMessage += "- 图书数据加载失败\n";
        }
        if (readerResult != LibraryManager::LoadResult::Success) {
            errorMessage += "- 读者数据加载失败\n";
        }
        if (recordResult != LibraryManager::LoadResult::Success) {
            errorMessage += "- 借阅记录加载失败\n";
        }
        QMessageBox::warning(this, "部分刷新失败", errorMessage);
    }
}

void MainWindow::refreshUnreturnedRecordTable() {
    const auto& records = manager->getRecords();

    int unreturnedCount = 0;
    for (const auto& record : records) {
        if (!record.getIsReturned()) {
            ++unreturnedCount;
        }
    }

    recordTable->setRowCount(unreturnedCount);

    int row = 0;
    for (const auto& record : records) {
        if (!record.getIsReturned()) {
            recordTable->setItem(row, 0, new QTableWidgetItem(QString::number(record.getBookId())));
            recordTable->setItem(row, 1, new QTableWidgetItem(QString::number(record.getReaderId())));
            recordTable->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(record.getBorrowDate())));
            recordTable->setItem(row, 3, new QTableWidgetItem("-"));
            recordTable->setItem(row, 4, new QTableWidgetItem("未归还"));
            ++row;
        }
    }
}


void MainWindow::refreshReaderBorrowHistoryTable(int readerId){
    const auto& records = manager->getRecords();

    int count = 0;
    for (const auto& record : records) {
        if (record.getReaderId() == readerId) {
            ++count;
        }
    }

    recordTable->setRowCount(count);

    int row = 0;
    for (const auto& record : records) {
        if (record.getReaderId() == readerId) {
            recordTable->setItem(row, 0, new QTableWidgetItem(QString::number(record.getBookId())));
            recordTable->setItem(row, 1, new QTableWidgetItem(QString::number(record.getReaderId())));
            recordTable->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(record.getBorrowDate())));
            recordTable->setItem(
                row, 3,
                new QTableWidgetItem(record.getReturnDate().empty() ? "-" : QString::fromStdString(record.getReturnDate()))
            );
            recordTable->setItem(row, 4, new QTableWidgetItem(record.getIsReturned() ? "已归还" : "未归还"));
            ++row;
        }
    }
}

void MainWindow::refreshBookBorrowHistoryTable(int bookId){
    const auto& records = manager->getRecords();

    int count = 0;
    for (const auto& record : records) {
        if (record.getBookId() == bookId) {
            ++count;
        }
    }

    recordTable->setRowCount(count);

    int row = 0;
    for (const auto& record : records) {
        if (record.getBookId() == bookId) {
            recordTable->setItem(row, 0, new QTableWidgetItem(QString::number(record.getBookId())));
            recordTable->setItem(row, 1, new QTableWidgetItem(QString::number(record.getReaderId())));
            recordTable->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(record.getBorrowDate())));
            recordTable->setItem(
                row, 3,
                new QTableWidgetItem(record.getReturnDate().empty() ? "-" : QString::fromStdString(record.getReturnDate()))
            );
            recordTable->setItem(row, 4, new QTableWidgetItem(record.getIsReturned() ? "已归还" : "未归还"));
            ++row;
        }
    }
}

void MainWindow::onShowReaderBorrowHistory() {
    ReaderHistoryDialog dialog(this);
    dialog.setReaderId(selectedReaderId);

    if (dialog.exec() != QDialog::Accepted) {
        return;
    }

    int readerId = dialog.getReaderId();

    if (readerId <= 0) {
        QMessageBox::warning(this, "输入错误", "读者编号必须是正整数");
        return;
    }

    bool foundReader = false;
    const auto& readers = manager->getReaders();
    for (const auto& reader : readers) {
        if (reader.getId() == readerId) {
            foundReader = true;
            break;                
        }
    }

    if (!foundReader) {
        QMessageBox::warning(this, "查询失败", "未找到对应读者编号。");
        return;
    }

    tabWidget->setCurrentWidget(recordTable);
    refreshReaderBorrowHistoryTable(readerId);
}

void MainWindow::onShowBookBorrowHistory() {
    BookHistoryDialog dialog(this);
    dialog.setBookId(selectedBookId);

    if (dialog.exec() != QDialog::Accepted) {
        return;
    }

    int bookId = dialog.getBookId();

    if (bookId <= 0) {
        QMessageBox::warning(this, "输入错误", "图书编号必须是正整数");
        return;
    }

    bool foundBook = false;
    const auto& books = manager->getBooks();
    for (const auto& book : books) {
        if (book.getId() == bookId) {
            foundBook = true;
            break;                
        }
    }

    if (!foundBook) {
        QMessageBox::warning(this, "查询失败", "未找到对应图书编号。");
        return;
    }

    tabWidget->setCurrentWidget(recordTable);
    refreshBookBorrowHistoryTable(bookId);
}

void MainWindow::onShowUnreturnedRecords() {
    tabWidget->setCurrentWidget(recordTable);
    refreshUnreturnedRecordTable();
}




void MainWindow::onBookTableCellClicked(int row, int column) {
    Q_UNUSED(column);

    QTableWidgetItem* item = bookTable->item(row, 0);
    if (item != nullptr) {
        selectedBookId = item->text().toInt();
        selectedBookLabel->setText("当前选中图书编号：" + QString::number(selectedBookId));
    }
}

void MainWindow::onReaderTableCellClicked(int row, int column) {
    Q_UNUSED(column);

    QTableWidgetItem* item = readerTable->item(row, 0);
    if (item != nullptr) {
        selectedReaderId = item->text().toInt();
        selectedReaderLabel->setText("当前选中读者编号：" + QString::number(selectedReaderId));

    }
}

void MainWindow::onDeleteBook() {
    if (selectedBookId <= 0) {
        QMessageBox::warning(this, "删除失败", "请现在图书表中选择要删除的图书。");
        return;
    }

    QMessageBox::StandardButton reply = QMessageBox::question(
        this,
        "确认删除",
        "确定要删除图书编号为 " + QString::number(selectedBookId) + " 的图书吗？",
        QMessageBox::Yes | QMessageBox::No,
        QMessageBox::No
    );

    if (reply != QMessageBox::Yes) {
        return;
    }

    LibraryManager::DeleteResult result = manager->deleteBook(selectedBookId);

    switch (result) {
        case LibraryManager::DeleteResult::Success:
            selectedBookId = -1;
            selectedBookLabel->setText("当前选中图书编号：无");
            refreshBookTable();
            QMessageBox::information(this, "删除成功", "图书已成功删除。");
            break;
        case LibraryManager::DeleteResult::NotFound:
            QMessageBox::warning(this, "删除失败", "未找到对应图书编号。");
            break;
    }
}

void MainWindow::onDeleteReader() {
    if (selectedReaderId <= 0) {
        QMessageBox::warning(this, "删除失败", "请先在读者表中选择要删除的读者。");
        return;
    }

    QMessageBox::StandardButton reply = QMessageBox::question(
        this,
        "确认删除",
        "确定要删除读者编号为 " + QString::number(selectedReaderId) + " 的读者吗？",
        QMessageBox::Yes | QMessageBox::No,
        QMessageBox::No
    );

    if (reply != QMessageBox::Yes) {
        return;
    }

    LibraryManager::DeleteReaderResult result = manager->deleteReader(selectedReaderId);

    switch (result) {
        case LibraryManager::DeleteReaderResult::Success:
            selectedReaderId = -1;
            selectedReaderLabel->setText("当前选中读者编号：无");
            refreshReaderTable();
            QMessageBox::information(this, "删除成功", "读者已成功删除。");
            break;
        case LibraryManager::DeleteReaderResult::NotFound:
            QMessageBox::warning(this, "删除成功", "未找到对应读者编号。");
            break;
        case LibraryManager::DeleteReaderResult::HasBorrowedBooks:
            QMessageBox::warning(this, "删除失败", "该读者当前仍有未归还图书，无法删除。");
            break;
    }
}

void MainWindow::onModifyBook() {
    if (selectedBookId <= 0) {
        QMessageBox::warning(this, "修改失败", "请现在图书表中选择要修改的图书。");
        return;
    }

    auto bookOpt = manager->getBookById(selectedBookId);
    if (!bookOpt.has_value()) {
        QMessageBox::warning(this, "修改失败", "未找到对应图书编号。");
        return;
    }

    EditBookDialog dialog(this);
    dialog.setBookData(*bookOpt);
    if (dialog.exec() != QDialog::Accepted) {
        return;
    }

    Book newData = dialog.getBookData();

    if (newData.getTitle().empty()) {
        QMessageBox::warning(this, "输入错误", "书名不能为空。");
        return;
    }
    if (newData.getAuthor().empty()) {
        QMessageBox::warning(this, "输入错误", "作者不能为空。");
        return;
    }

    if (newData.getCategory().empty()) {
        QMessageBox::warning(this, "输入错误", "分类不能为空。");
        return;
    }

    LibraryManager::ModifyResult result = manager->modifyBook(selectedBookId, newData);

    switch (result) {
        case LibraryManager::ModifyResult::Success: 
            refreshBookTable();
            QMessageBox::information(this, "修改成功", "图书信息已成功修改。");
            break;
        case LibraryManager::ModifyResult::NotFound:
            QMessageBox::warning(this, "修改失败", "未找到对应图书编号。");
            break;
    }
}

void MainWindow::onModifyReader() {
    if (selectedReaderId <= 0) {
        QMessageBox::warning(this, "修改失败", "请先在读者表中选择要修改的读者。");
        return;
    }

    auto readerOpt = manager->getReaderById(selectedReaderId);
    if (!readerOpt.has_value()) {
        QMessageBox::warning(this, "修改失败", "未找到对应读者编号。");
        return;
    }

    EditReaderDialog dialog(this);
    dialog.setReaderData(*readerOpt);

    if (dialog.exec() != QDialog::Accepted) {
        return;
    }

    Reader newData = dialog.getReaderData();

    if (newData.getName().empty()) {
        QMessageBox::warning(this, "输入错误", "读者姓名不能为空。");
        return;
    }

    LibraryManager::ModifyResult result = manager->modifyReader(selectedReaderId, newData);

    switch (result) {
        case LibraryManager::ModifyResult::Success:
            refreshReaderTable();
            QMessageBox::information(this, "修改成功", "读者信息已成功修改。");
            break;
        case LibraryManager::ModifyResult::NotFound:
            QMessageBox::warning(this, "修改失败", "未找到对应读者编号。");
            break;
    }
}

void MainWindow::onBookFilterChanged() {
    applyBookFilter();
}

void MainWindow::applyBookFilter() {
    QString keyword = bookSearchEdit->text().trimmed().toLower();
    QString statusFilter = bookStatusFilterBox->currentText();

    for (int row = 0; row < bookTable->rowCount(); ++row) {
        QString idText = bookTable->item(row, 0) ? bookTable->item(row, 0)->text().toLower() : "";
        QString titleText = bookTable->item(row, 1) ? bookTable->item(row, 1)->text().toLower() : "";
        QString authorText = bookTable->item(row, 2) ? bookTable->item(row, 2)->text().toLower() : "";
        QString categoryText = bookTable->item(row, 3) ? bookTable->item(row, 3)->text().toLower() : "";
        QString statusText = bookTable->item(row, 4) ? bookTable->item(row, 4)->text().toLower() : "";

        bool matchKeyword = 
            keyword.isEmpty() ||
            idText.contains(keyword) ||
            titleText.contains(keyword) ||
            authorText.contains(keyword) ||
            categoryText.contains(keyword);
        bool matchStatus = false;

        if (statusFilter == "全部") {
            matchStatus = true;

        } else if (statusFilter == "可借阅") {
            matchStatus = (statusText == "可借阅");
        } else if (statusFilter == "已借出") {
            matchStatus = (statusText == "已借出");
        }

        bool visible = matchKeyword && matchStatus;
        bookTable->setRowHidden(row, !visible);


    }
}

void MainWindow::onBookTableCellDoubleClicked(int row, int column) {
    Q_UNUSED(column);

    QTableWidgetItem* item = bookTable->item(row, 0);
    if (item != nullptr) {
        selectedBookId = item->text().toInt();
        selectedBookLabel->setText("当前选中图书编号：" + QString::number(selectedBookId));
        onModifyBook();
    }
}

void MainWindow::onReaderTableCellDoubleClicked(int row, int column) {
    Q_UNUSED(column);

    QTableWidgetItem* item = readerTable->item(row, 0);
    if (item != nullptr) {
        selectedReaderId = item->text().toInt();
        selectedReaderLabel->setText("当前选中读者编号：" + QString::number(selectedReaderId));
        onModifyReader();
    }
}