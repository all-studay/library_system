#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
class QTabWidget;
class QTableWidget;
class QPushButton;
class QWidget;
class QLabel;
class QLineEdit;
class QComboBox;
QT_END_NAMESPACE

class LibraryManager;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

protected:
    void closeEvent(QCloseEvent* event) override;

private slots:
    void refreshAllTables();
    void onRefreshData();
    void onAddBook();
    void onDeleteBook();
    void onModifyBook();
    void onAddReader();
    void onDeleteReader();
    void onModifyReader();
    void onBorrowBook();
    void onReturnBook();
    void onSaveAll();
    void onShowUnreturnedRecords();
    void onShowReaderBorrowHistory();
    void onShowBookBorrowHistory();
    void onBookTableCellClicked(int row, int column);
    void onBookTableCellDoubleClicked(int row, int column);
    void onReaderTableCellClicked(int row, int column);
    void onReaderTableCellDoubleClicked(int row, int column);
    void onBookFilterChanged();


private:
    void setupUi();
    void setupConnections();

    void refreshBookTable();
    void refreshReaderTable();
    void refreshRecordTable();
    void refreshUnreturnedRecordTable();
    void refreshReaderBorrowHistoryTable(int readerId);
    void refreshBookBorrowHistoryTable(int bookId);
    void applyBookFilter();

private:
    LibraryManager* manager;

    std::string booksFilePath;
    std::string readersFilePath;
    std::string recordsFilePath;

    int selectedBookId;
    int selectedReaderId;

    QWidget* centralWidgetContainer;
    QTabWidget* tabWidget;

    QLineEdit* bookSearchEdit;
    QComboBox* bookStatusFilterBox;

    QTableWidget* bookTable;
    QTableWidget* readerTable;
    QTableWidget* recordTable;

    QPushButton* refreshButton;
    QPushButton* addBookButton;
    QPushButton* deleteBookButton;
    QPushButton* modifyBookButton;
    QPushButton* addReaderButton;
    QPushButton* deleteReaderButton;
    QPushButton* modifyReaderButton;
    QPushButton* borrowBookButton;
    QPushButton* returnBookButton;
    QPushButton* saveAllButton;
    QPushButton* showUnreturnedButton;
    QPushButton* showReaderHistoryButton;
    QPushButton* showBookHistoryButton;

    QLabel* selectedBookLabel;
    QLabel* selectedReaderLabel;
};

#endif