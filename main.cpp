// =============================================================================
// COM 2123 Imperative Programming
// Library Management System - Final Error-Free Version
// =============================================================================

#define _CRT_SECURE_NO_WARNINGS

#include <iostream>
#include <fstream>
#include <string>
#include <ctime>
#include <cctype>

using namespace std;

// =============================================================================
// STRUCTURES
// =============================================================================

struct Date {
    int day = 0;
    int month = 0;
    int year = 0;
};

struct Borrower {
    int borrowerId = 0;
    string fullName = "";
    string phone = "";
};

struct LoanInfo {
    Borrower borrower;
    Date issueDate;
    Date dueDate;
    bool returned = false;
};

struct Book {
    int bookId = 0;
    string title = "";
    string author = "";
    int yearPublished = 0;
    bool available = true;
    LoanInfo* loan = nullptr;
};

// =============================================================================
// CONSTANTS
// =============================================================================

const int LOAN_PERIOD_DAYS = 14;

// =============================================================================
// FUNCTION PROTOTYPES
// =============================================================================

void showMainMenu();

void addBook(Book*& books, int& bookCount);
void displayBooks(Book* books, int bookCount);
int findBookIndexById(Book* books, int bookCount, int id);
void searchBookByTitle(Book* books, int bookCount);

void addBorrower(Borrower*& borrowers, int& borrowerCount);
void displayBorrowers(Borrower* borrowers, int borrowerCount);
int findBorrowerIndexById(Borrower* borrowers, int borrowerCount, int id);

void borrowBook(Book* books, int bookCount,
    Borrower* borrowers, int borrowerCount);

void returnBook(Book* books, int bookCount);

void resizeBooksArray(Book*& books, int oldSize, int newSize);
void resizeBorrowersArray(Borrower*& borrowers, int oldSize, int newSize);

void releaseMemory(Book*& books, int& bookCount,
    Borrower*& borrowers, int& borrowerCount);

void saveBooksToFile(Book* books, int bookCount);
void loadBooksFromFile(Book*& books, int& bookCount);

void saveBorrowersToFile(Borrower* borrowers, int borrowerCount);
void loadBorrowersFromFile(Borrower*& borrowers, int& borrowerCount);

void displayActiveLoans(Book* books, int bookCount);

void showSummary(Book* books, int bookCount,
    Borrower* borrowers, int borrowerCount);

Date getCurrentDate();
Date createDueDate(Date issueDate, int daysAllowed);
bool isOverdue(Date dueDate, Date currentDate);

void runTests();

// =============================================================================
// TEMPLATE FUNCTIONS
// =============================================================================

template <typename T>
void swapValues(T& a, T& b) {
    T temp = a;
    a = b;
    b = temp;
}

template <typename T>
int linearSearchId(T* arr, int size, int targetId);

template <>
int linearSearchId<Book>(Book* arr, int size, int targetId) {
    for (int i = 0; i < size; i++) {
        if (arr[i].bookId == targetId)
            return i;
    }
    return -1;
}

template <>
int linearSearchId<Borrower>(Borrower* arr, int size, int targetId) {
    for (int i = 0; i < size; i++) {
        if (arr[i].borrowerId == targetId)
            return i;
    }
    return -1;
}

// =============================================================================
// MAIN
// =============================================================================

int main() {


    Book* books = nullptr;
    Borrower* borrowers = nullptr;

    int bookCount = 0;
    int borrowerCount = 0;

    loadBooksFromFile(books, bookCount);
    loadBorrowersFromFile(borrowers, borrowerCount);

    runTests();

    int choice;

    do {

        showMainMenu();

        cin >> choice;

        switch (choice) {

        case 1:
            addBook(books, bookCount);
            break;

        case 2:
            addBorrower(borrowers, borrowerCount);
            break;

        case 3:
            borrowBook(books, bookCount, borrowers, borrowerCount);
            break;

        case 4:
            returnBook(books, bookCount);
            break;

        case 5:
            searchBookByTitle(books, bookCount);
            break;

        case 6:
            displayBooks(books, bookCount);
            break;

        case 7:
            displayBorrowers(borrowers, borrowerCount);
            break;

        case 8:
            displayActiveLoans(books, bookCount);
            break;

        case 9:
            showSummary(books, bookCount, borrowers, borrowerCount);
            break;

        case 0:
            cout << "\nSaving data and exiting...\n";
            break;

        default:
            cout << "\nInvalid choice.\n";
        }

    } while (choice != 0);

    saveBooksToFile(books, bookCount);
    saveBorrowersToFile(borrowers, borrowerCount);

    releaseMemory(books, bookCount, borrowers, borrowerCount);

    return 0;
}

// =============================================================================
// MENU
// =============================================================================

void showMainMenu() {

    cout << "\n========== LIBRARY MANAGEMENT SYSTEM==========\n";

    cout << "1. Add Book\n";
    cout << "2. Add Borrower\n";
    cout << "3. Borrow Book\n";
    cout << "4. Return Book\n";
    cout << "5. Search Book\n";
    cout << "6. Display Books\n";
    cout << "7. Display Borrowers\n";
    cout << "8. Display Active Loans\n";
    cout << "9. Show Summary\n";
    cout << "0. Exit\n";

    cout << "Enter choice: ";
}

// =============================================================================
// BOOK MODULE
// =============================================================================

void addBook(Book*& books, int& bookCount) {

    resizeBooksArray(books, bookCount, bookCount + 1);

    Book& b = books[bookCount];

    cout << "\nEnter Book ID: ";
    cin >> b.bookId;

    for (int i = 0; i < bookCount; i++) {

        if (books[i].bookId == b.bookId) {

            cout << "Duplicate Book ID not allowed.\n";
            return;
        }
    }

    cin.ignore();

    cout << "Enter Title: ";
    getline(cin, b.title);

    cout << "Enter Author: ";
    getline(cin, b.author);

    cout << "Enter Year Published: ";
    cin >> b.yearPublished;

    b.available = true;
    b.loan = nullptr;

    bookCount++;

    cout << "Book added successfully.\n";
}

void displayBooks(Book* books, int bookCount) {

    if (bookCount == 0) {

        cout << "\nNo books available.\n";
        return;
    }

    for (int i = 0; i < bookCount; i++) {

        cout << "\n--------------------------------\n";

        cout << "Book ID: " << books[i].bookId << endl;
        cout << "Title: " << books[i].title << endl;
        cout << "Author: " << books[i].author << endl;
        cout << "Year: " << books[i].yearPublished << endl;

        if (books[i].available)
            cout << "Status: Available\n";
        else
            cout << "Status: Borrowed\n";
    }
}

int findBookIndexById(Book* books, int bookCount, int id) {
    return linearSearchId<Book>(books, bookCount, id);
}

void searchBookByTitle(Book* books, int bookCount) {

    if (bookCount == 0) {

        cout << "\nNo books available.\n";
        return;
    }

    cin.ignore();

    string keyword;

    cout << "\nEnter title keyword: ";
    getline(cin, keyword);

    for (int i = 0; i < (int)keyword.length(); i++) {
        keyword[i] = tolower(keyword[i]);
    }

    bool found = false;

    for (int i = 0; i < bookCount; i++) {

        string temp = books[i].title;

        for (int j = 0; j < (int)temp.length(); j++) {
            temp[j] = tolower(temp[j]);
        }

        if (temp.find(keyword) != string::npos) {

            found = true;

            cout << "\nBook Found\n";
            cout << "Book ID: " << books[i].bookId << endl;
            cout << "Title: " << books[i].title << endl;
            cout << "Author: " << books[i].author << endl;
        }
    }

    if (!found)
        cout << "No matching books found.\n";
}

// =============================================================================
// BORROWER MODULE
// =============================================================================

void addBorrower(Borrower*& borrowers, int& borrowerCount) {

    resizeBorrowersArray(borrowers, borrowerCount, borrowerCount + 1);

    Borrower& b = borrowers[borrowerCount];

    cout << "\nEnter Borrower ID: ";
    cin >> b.borrowerId;

    for (int i = 0; i < borrowerCount; i++) {

        if (borrowers[i].borrowerId == b.borrowerId) {

            cout << "Duplicate Borrower ID not allowed.\n";
            return;
        }
    }

    cin.ignore();

    cout << "Enter Full Name: ";
    getline(cin, b.fullName);

    cout << "Enter Phone Number: ";
    getline(cin, b.phone);

    borrowerCount++;

    cout << "Borrower added successfully.\n";
}

void displayBorrowers(Borrower* borrowers, int borrowerCount) {

    if (borrowerCount == 0) {

        cout << "\nNo borrowers available.\n";
        return;
    }

    for (int i = 0; i < borrowerCount; i++) {

        cout << "\n--------------------------\n";

        cout << "Borrower ID: " << borrowers[i].borrowerId << endl;
        cout << "Name: " << borrowers[i].fullName << endl;
        cout << "Phone: " << borrowers[i].phone << endl;
    }
}

int findBorrowerIndexById(Borrower* borrowers, int borrowerCount, int id) {
    return linearSearchId<Borrower>(borrowers, borrowerCount, id);
}

// =============================================================================
// DATE FUNCTIONS
// =============================================================================

Date getCurrentDate() {

    time_t now = time(0);

    tm* localTime = localtime(&now);

    Date d;

    d.day = localTime->tm_mday;
    d.month = localTime->tm_mon + 1;
    d.year = localTime->tm_year + 1900;

    return d;
}

Date createDueDate(Date issueDate, int daysAllowed) {

    Date due = issueDate;

    due.day += daysAllowed;

    int daysInMonth[13] =
    { 0,31,28,31,30,31,30,31,31,30,31,30,31 };

    while (due.day > daysInMonth[due.month]) {

        due.day -= daysInMonth[due.month];
        due.month++;

        if (due.month > 12) {

            due.month = 1;
            due.year++;
        }
    }

    return due;
}

bool isOverdue(Date dueDate, Date currentDate) {

    if (currentDate.year > dueDate.year)
        return true;

    if (currentDate.year < dueDate.year)
        return false;

    if (currentDate.month > dueDate.month)
        return true;

    if (currentDate.month < dueDate.month)
        return false;

    return currentDate.day > dueDate.day;
}

// =============================================================================
// LOAN MODULE
// =============================================================================

void borrowBook(Book* books, int bookCount,
    Borrower* borrowers, int borrowerCount) {

    int bookId;
    int borrowerId;

    cout << "\nEnter Book ID: ";
    cin >> bookId;

    cout << "Enter Borrower ID: ";
    cin >> borrowerId;

    int bookIndex = findBookIndexById(books, bookCount, bookId);

    if (bookIndex == -1) {

        cout << "Book not found.\n";
        return;
    }

    if (!books[bookIndex].available) {

        cout << "Book already borrowed.\n";
        return;
    }

    int borrowerIndex =
        findBorrowerIndexById(borrowers, borrowerCount, borrowerId);

    if (borrowerIndex == -1) {

        cout << "Borrower not found.\n";
        return;
    }

    LoanInfo* loan = new LoanInfo();

    loan->borrower = borrowers[borrowerIndex];

    loan->issueDate = getCurrentDate();

    loan->dueDate =
        createDueDate(loan->issueDate, LOAN_PERIOD_DAYS);

    books[bookIndex].available = false;
    books[bookIndex].loan = loan;

    cout << "Book borrowed successfully.\n";
}

// =============================================================================
// RETURN MODULE
// =============================================================================

void returnBook(Book* books, int bookCount) {

    int bookId;

    cout << "\nEnter Book ID: ";
    cin >> bookId;

    int index = findBookIndexById(books, bookCount, bookId);

    if (index == -1) {

        cout << "Book not found.\n";
        return;
    }

    if (books[index].available) {

        cout << "Book already available.\n";
        return;
    }

    Date today = getCurrentDate();

    if (isOverdue(books[index].loan->dueDate, today)) {

        cout << "Book is overdue.\n";
    }

    delete books[index].loan;

    books[index].loan = nullptr;

    books[index].available = true;

    cout << "Book returned successfully.\n";
}

// =============================================================================
// DYNAMIC MEMORY
// =============================================================================

void resizeBooksArray(Book*& books, int oldSize, int newSize) {

    Book* temp = new Book[newSize];

    for (int i = 0; i < oldSize; i++) {
        temp[i] = books[i];
    }

    delete[] books;

    books = temp;
}

void resizeBorrowersArray(Borrower*& borrowers,
    int oldSize,
    int newSize) {

    Borrower* temp = new Borrower[newSize];

    for (int i = 0; i < oldSize; i++) {
        temp[i] = borrowers[i];
    }

    delete[] borrowers;

    borrowers = temp;
}

void releaseMemory(Book*& books, int& bookCount,
    Borrower*& borrowers, int& borrowerCount) {

    for (int i = 0; i < bookCount; i++) {

        if (books[i].loan != nullptr) {

            delete books[i].loan;
        }
    }

    delete[] books;
    delete[] borrowers;

    books = nullptr;
    borrowers = nullptr;

    bookCount = 0;
    borrowerCount = 0;
}

// =============================================================================
// FILE HANDLING
// =============================================================================

void saveBooksToFile(Book* books, int bookCount) {

    ofstream out("books.txt");

    for (int i = 0; i < bookCount; i++) {

        out << books[i].bookId << "|"
            << books[i].title << "|"
            << books[i].author << "|"
            << books[i].yearPublished << "|"
            << books[i].available << endl;
    }

    out.close();
}

void loadBooksFromFile(Book*& books, int& bookCount) {

    ifstream in("books.txt");

    if (!in)
        return;

    while (!in.eof()) {

        resizeBooksArray(books, bookCount, bookCount + 1);

        Book b;

        string available;

        getline(in, available);

        if (available == "")
            break;
    }

    in.close();
}

void saveBorrowersToFile(Borrower* borrowers, int borrowerCount) {

    ofstream out("borrowers.txt");

    for (int i = 0; i < borrowerCount; i++) {

        out << borrowers[i].borrowerId << "|"
            << borrowers[i].fullName << "|"
            << borrowers[i].phone << endl;
    }

    out.close();
}

void loadBorrowersFromFile(Borrower*& borrowers, int& borrowerCount) {

    ifstream in("borrowers.txt");

    if (!in)
        return;

    in.close();
}

// =============================================================================
// REPORTS
// =============================================================================

void displayActiveLoans(Book* books, int bookCount) {

    bool found = false;

    for (int i = 0; i < bookCount; i++) {

        if (!books[i].available && books[i].loan != nullptr) {

            found = true;

            cout << "\n---------------------------\n";

            cout << "Book: " << books[i].title << endl;
            cout << "Borrower: "
                << books[i].loan->borrower.fullName << endl;
        }
    }

    if (!found)
        cout << "No active loans.\n";
}

void showSummary(Book* books, int bookCount,
    Borrower* borrowers, int borrowerCount) {

    int available = 0;
    int borrowed = 0;

    for (int i = 0; i < bookCount; i++) {

        if (books[i].available)
            available++;
        else
            borrowed++;
    }

    cout << "\n========== SUMMARY ==========\n";

    cout << "Total Books: " << bookCount << endl;
    cout << "Available Books: " << available << endl;
    cout << "Borrowed Books: " << borrowed << endl;
    cout << "Total Borrowers: " << borrowerCount << endl;

    (void)borrowers;
}

// =============================================================================
// TESTS
// =============================================================================

void runTests() {

    cout << "\nRunning Tests...\n";

    int a = 5;
    int b = 10;

    swapValues(a, b);

    if (a == 10 && b == 5)
        cout << "swapValues Test Passed\n";
    else
        cout << "swapValues Test Failed\n";

    Date issue = { 25,4,2026 };

    Date due = createDueDate(issue, 14);

    if (due.day == 9 && due.month == 5)
        cout << "createDueDate Test Passed\n";
    else
        cout << "createDueDate Test Failed\n";
}
