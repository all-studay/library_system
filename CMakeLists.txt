cmake_minimum_required(VERSION 3.16)

project(library_system_gui LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_standard_project_setup()

qt_add_executable(library_system_gui
    main.cpp
    MainWindow.cpp
    MainWindow.h
    AddBookDialog.cpp
    AddBookDialog.h
    AddReaderDialog.cpp
    AddReaderDialog.h
    BorrowBookDialog.cpp
    BorrowBookDialog.h
    ReturnBookDialog.cpp
    ReturnBookDialog.h
    ReaderHistoryDialog.cpp
    ReaderHistoryDialog.h
    BookHistoryDialog.cpp
    BookHistoryDialog.h
    EditBookDialog.cpp
    EditBookDialog.h
    EditReaderDialog.cpp
    EditReaderDialog.h
    Book.cpp
    Book.h
    Reader.cpp
    Reader.h
    BorrowRecord.cpp
    BorrowRecord.h
    LibraryManager.cpp
    LibraryManager.h
)

target_link_libraries(library_system_gui PRIVATE Qt6::Widgets)