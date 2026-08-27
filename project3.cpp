#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstring>
#include <cstdio>

using namespace std;

// =====================================================
// BOOK CLASS
// =====================================================

class Book {
private:
    int bookId;
    char title[100];
    char author[100];
    bool issued;
    int issuedTo;

public:
    Book() {
        bookId = 0;
        strcpy(title, "");
        strcpy(author, "");
        issued = false;
        issuedTo = 0;
    }

    void addBook() {
        cout << "\n========== ADD BOOK ==========\n";

        cout << "Enter Book ID: ";
        cin >> bookId;

        cin.ignore();

        cout << "Enter Book Title: ";
        cin.getline(title, 100);

        cout << "Enter Author Name: ";
        cin.getline(author, 100);

        issued = false;
        issuedTo = 0;

        cout << "\nBook added successfully!\n";
    }

    void displayBook() const {
        cout << "\n----------------------------------------\n";
        cout << "Book ID       : " << bookId << endl;
        cout << "Title         : " << title << endl;
        cout << "Author        : " << author << endl;

        if (issued) {
            cout << "Status        : Issued\n";
            cout << "Issued To     : Member ID "
                 << issuedTo << endl;
        } else {
            cout << "Status        : Available\n";
        }

        cout << "----------------------------------------\n";
    }

    int getBookId() const {
        return bookId;
    }

    const char* getTitle() const {
        return title;
    }

    const char* getAuthor() const {
        return author;
    }

    bool isIssued() const {
        return issued;
    }

    int getIssuedTo() const {
        return issuedTo;
    }

    void issueBook(int memberId) {
        issued = true;
        issuedTo = memberId;
    }

    void returnBook() {
        issued = false;
        issuedTo = 0;
    }
};

// =====================================================
// MEMBER CLASS
// =====================================================

class Member {
private:
    int memberId;
    char name[100];
    char phone[20];

public:
    Member() {
        memberId = 0;
        strcpy(name, "");
        strcpy(phone, "");
    }

    void addMember() {
        cout << "\n========== ADD MEMBER ==========\n";

        cout << "Enter Member ID: ";
        cin >> memberId;

        cin.ignore();

        cout << "Enter Member Name: ";
        cin.getline(name, 100);

        cout << "Enter Phone Number: ";
        cin.getline(phone, 20);

        cout << "\nMember added successfully!\n";
    }

    void displayMember() const {
        cout << "\n----------------------------------------\n";
        cout << "Member ID     : " << memberId << endl;
        cout << "Name          : " << name << endl;
        cout << "Phone         : " << phone << endl;
        cout << "----------------------------------------\n";
    }

    int getMemberId() const {
        return memberId;
    }
};

// =====================================================
// FILE NAMES
// =====================================================

const char* BOOK_FILE = "books.dat";
const char* MEMBER_FILE = "members.dat";

// =====================================================
// BOOK ID CHECK
// =====================================================

bool bookExists(int id) {

    ifstream file(BOOK_FILE, ios::binary);

    if (!file)
        return false;

    Book book;

    while (file.read(reinterpret_cast<char*>(&book),
                     sizeof(Book))) {

        if (book.getBookId() == id) {
            file.close();
            return true;
        }
    }

    file.close();
    return false;
}

// =====================================================
// MEMBER ID CHECK
// =====================================================

bool memberExists(int id) {

    ifstream file(MEMBER_FILE, ios::binary);

    if (!file)
        return false;

    Member member;

    while (file.read(reinterpret_cast<char*>(&member),
                     sizeof(Member))) {

        if (member.getMemberId() == id) {
            file.close();
            return true;
        }
    }

    file.close();
    return false;
}

// =====================================================
// ADD BOOK
// =====================================================

void addBook() {

    Book book;

    book.addBook();

    if (bookExists(book.getBookId())) {
        cout << "\nBook ID already exists.\n";
        return;
    }

    ofstream file(BOOK_FILE,
                  ios::binary | ios::app);

    if (!file) {
        cout << "Error opening book file.\n";
        return;
    }

    file.write(reinterpret_cast<char*>(&book),
               sizeof(Book));

    file.close();

    cout << "Book record saved successfully.\n";
}

// =====================================================
// ADD MEMBER
// =====================================================

void addMember() {

    Member member;

    member.addMember();

    if (memberExists(member.getMemberId())) {
        cout << "\nMember ID already exists.\n";
        return;
    }

    ofstream file(MEMBER_FILE,
                  ios::binary | ios::app);

    if (!file) {
        cout << "Error opening member file.\n";
        return;
    }

    file.write(reinterpret_cast<char*>(&member),
               sizeof(Member));

    file.close();

    cout << "Member record saved successfully.\n";
}

// =====================================================
// DISPLAY ALL BOOKS
// =====================================================

void displayBooks() {

    ifstream file(BOOK_FILE, ios::binary);

    if (!file) {
        cout << "\nNo books found.\n";
        return;
    }

    Book book;
    bool found = false;

    cout << "\n========== ALL BOOKS ==========\n";

    while (file.read(reinterpret_cast<char*>(&book),
                     sizeof(Book))) {

        book.displayBook();
        found = true;
    }

    file.close();

    if (!found)
        cout << "No books available.\n";
}

// =====================================================
// DISPLAY ALL MEMBERS
// =====================================================

void displayMembers() {

    ifstream file(MEMBER_FILE, ios::binary);

    if (!file) {
        cout << "\nNo members found.\n";
        return;
    }

    Member member;
    bool found = false;

    cout << "\n========== ALL MEMBERS ==========\n";

    while (file.read(reinterpret_cast<char*>(&member),
                     sizeof(Member))) {

        member.displayMember();
        found = true;
    }

    file.close();

    if (!found)
        cout << "No members available.\n";
}

// =====================================================
// SEARCH BOOK BY TITLE
// =====================================================

void searchByTitle() {

    char searchTitle[100];

    cout << "\n========== SEARCH BY TITLE ==========\n";

    cin.ignore();

    cout << "Enter title: ";
    cin.getline(searchTitle, 100);

    ifstream file(BOOK_FILE, ios::binary);

    if (!file) {
        cout << "\nNo books found.\n";
        return;
    }

    Book book;
    bool found = false;

    while (file.read(reinterpret_cast<char*>(&book),
                     sizeof(Book))) {

        if (strstr(book.getTitle(), searchTitle) != nullptr) {

            book.displayBook();
            found = true;
        }
    }

    file.close();

    if (!found)
        cout << "\nNo book found with that title.\n";
}

// =====================================================
// SEARCH BOOK BY AUTHOR
// =====================================================

void searchByAuthor() {

    char searchAuthor[100];

    cout << "\n========== SEARCH BY AUTHOR ==========\n";

    cin.ignore();

    cout << "Enter author name: ";
    cin.getline(searchAuthor, 100);

    ifstream file(BOOK_FILE, ios::binary);

    if (!file) {
        cout << "\nNo books found.\n";
        return;
    }

    Book book;
    bool found = false;

    while (file.read(reinterpret_cast<char*>(&book),
                     sizeof(Book))) {

        if (strstr(book.getAuthor(), searchAuthor) != nullptr) {

            book.displayBook();
            found = true;
        }
    }

    file.close();

    if (!found)
        cout << "\nNo book found by that author.\n";
}

// =====================================================
// ISSUE BOOK
// =====================================================

void issueBook() {

    int bookId;
    int memberId;
    bool bookFound = false;

    cout << "\n========== ISSUE BOOK ==========\n";

    cout << "Enter Book ID: ";
    cin >> bookId;

    cout << "Enter Member ID: ";
    cin >> memberId;

    if (!memberExists(memberId)) {
        cout << "\nMember does not exist.\n";
        return;
    }

    fstream file(BOOK_FILE,
                 ios::binary | ios::in | ios::out);

    if (!file) {
        cout << "\nNo book records found.\n";
        return;
    }

    Book book;

    while (file.read(reinterpret_cast<char*>(&book),
                     sizeof(Book))) {

        if (book.getBookId() == bookId) {

            bookFound = true;

            if (book.isIssued()) {
                cout << "\nBook is already issued.\n";
                break;
            }

            book.issueBook(memberId);

            streampos position = file.tellg();

            file.seekp(
                position -
                static_cast<streamoff>(sizeof(Book))
            );

            file.write(reinterpret_cast<char*>(&book),
                       sizeof(Book));

            cout << "\nBook issued successfully!\n";

            break;
        }
    }

    file.close();

    if (!bookFound)
        cout << "\nBook not found.\n";
}

// =====================================================
// RETURN BOOK
// =====================================================

void returnBook() {

    int bookId;
    bool found = false;

    cout << "\n========== RETURN BOOK ==========\n";

    cout << "Enter Book ID: ";
    cin >> bookId;

    fstream file(BOOK_FILE,
                 ios::binary | ios::in | ios::out);

    if (!file) {
        cout << "\nNo book records found.\n";
        return;
    }

    Book book;

    while (file.read(reinterpret_cast<char*>(&book),
                     sizeof(Book))) {

        if (book.getBookId() == bookId) {

            found = true;

            if (!book.isIssued()) {
                cout << "\nThis book is not currently issued.\n";
                break;
            }

            book.returnBook();

            streampos position = file.tellg();

            file.seekp(
                position -
                static_cast<streamoff>(sizeof(Book))
            );

            file.write(reinterpret_cast<char*>(&book),
                       sizeof(Book));

            cout << "\nBook returned successfully!\n";

            break;
        }
    }

    file.close();

    if (!found)
        cout << "\nBook not found.\n";
}

// =====================================================
// MAIN MENU
// =====================================================

int main() {

    int choice;

    do {

        cout << "\n\n";
        cout << "============================================\n";
        cout << "        LIBRARY MANAGEMENT SYSTEM\n";
        cout << "============================================\n";
        cout << "1. Add Book\n";
        cout << "2. Add Member\n";
        cout << "3. Display All Books\n";
        cout << "4. Display All Members\n";
        cout << "5. Search Book by Title\n";
        cout << "6. Search Book by Author\n";
        cout << "7. Issue Book\n";
        cout << "8. Return Book\n";
        cout << "9. Exit\n";
        cout << "============================================\n";

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {

            case 1:
                addBook();
                break;

            case 2:
                addMember();
                break;

            case 3:
                displayBooks();
                break;

            case 4:
                displayMembers();
                break;

            case 5:
                searchByTitle();
                break;

            case 6:
                searchByAuthor();
                break;

            case 7:
                issueBook();
                break;

            case 8:
                returnBook();
                break;

            case 9:
                cout << "\nThank you for using the Library Management System!\n";
                break;

            default:
                cout << "\nInvalid choice. Please try again.\n";
        }

    } while (choice != 9);

    return 0;
}
