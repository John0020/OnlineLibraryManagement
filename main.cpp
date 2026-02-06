#include <iostream>
#include <vector>
#include <algorithm>
#include <string>

using namespace std;

// ======= Book Class =======
class Book {
public:
    string title;
    string author;
    string ISBN;
    bool isAvailable;

    Book(string t, string a, string i) {
        title = t;
        author = a;
        ISBN = i;
        isAvailable = true;
    }

    void displayBookInfo() {
        cout << "Title: " << title << ", Author: " << author
             << ", ISBN: " << ISBN
             << ", Available: " << (isAvailable ? "Yes" : "No") << endl;
    }

    bool borrowBook() {
        if (isAvailable) {
            isAvailable = false;
            return true;
        }
        return false;
    }

    void returnBook() {
        isAvailable = true;
    }
};

// ======= User Class =======
class User {
public:
    string name;
    int userId;
    vector<Book*> borrowedBooks;

    User(string n, int id) {
        name = n;
        userId = id;
    }

    bool borrowBook(Book &book) {
        if (book.borrowBook()) {
            borrowedBooks.push_back(&book);
            return true;
        }
        return false;
    }

    void returnBook(Book &book) {
        book.returnBook();
        borrowedBooks.erase(remove(borrowedBooks.begin(), borrowedBooks.end(), &book), borrowedBooks.end());
    }

    void displayUserInfo() {
        cout << "User: " << name << ", ID: " << userId << endl;
        cout << "Borrowed Books: ";
        if (borrowedBooks.empty()) {
            cout << "None";
        } else {
            for (auto b : borrowedBooks) cout << b->title << " ";
        }
        cout << endl;
    }
};

// ======= Library Class =======
class Library {
public:
    vector<Book> books;
    vector<User> users;

    void addBook(Book b) {
        books.push_back(b);
        cout << "Book \"" << b.title << "\" added.\n";
    }

    void removeBook(string isbn) {
        books.erase(remove_if(books.begin(), books.end(), [&](Book &b){ return b.ISBN == isbn; }), books.end());
        cout << "Book with ISBN " << isbn << " removed.\n";
    }

    void addUser(User u) {
        users.push_back(u);
        cout << "User \"" << u.name << "\" added.\n";
    }

    Book* searchBookByTitle(string title) {
        for (auto &b : books) if (b.title == title) return &b;
        return nullptr;
    }

    User* getUserById(int id) {
        for (auto &u : users) if (u.userId == id) return &u;
        return nullptr;
    }

    void displayAllBooks() {
        cout << "\nAll Books:\n";
        if (books.empty()) { cout << "No books in library.\n"; return; }
        for (auto &b : books) b.displayBookInfo();
    }

    void displayAllUsers() {
        cout << "\nAll Users:\n";
        if (users.empty()) { cout << "No users in library.\n"; return; }
        for (auto &u : users) u.displayUserInfo();
    }
};

// ======= Main Program =======
int main() {
    Library lib;

    // ===== Add Books =====
    lib.addBook(Book("C++ Basics", "John Doe", "101"));
    lib.addBook(Book("Data Structures", "Jane Doe", "102"));
    lib.addBook(Book("Clean Code", "Robert Martin", "103"));

    // ===== Add Users =====
    lib.addUser(User("Alice", 1));
    lib.addUser(User("Bob", 2));

    // ===== Display Books and Users =====
    lib.displayAllBooks();
    lib.displayAllUsers();

    // ===== Borrow Books =====
    cout << "\n--- Borrowing Books ---\n";
    User* user1 = lib.getUserById(1);
    Book* book1 = lib.searchBookByTitle("C++ Basics");
    if (user1 && book1 && user1->borrowBook(*book1))
        cout << user1->name << " borrowed \"" << book1->title << "\" successfully.\n";
    else
        cout << "Cannot borrow book.\n";

    // Borrow the same book again
    User* user2 = lib.getUserById(2);
    if (user2 && book1 && user2->borrowBook(*book1))
        cout << user2->name << " borrowed \"" << book1->title << "\" successfully.\n";
    else
        cout << user2->name << " cannot borrow \"" << book1->title << "\" (already borrowed).\n";

    // ===== Return Book =====
    cout << "\n--- Returning Books ---\n";
    if (user1 && book1) {
        user1->returnBook(*book1);
        cout << user1->name << " returned \"" << book1->title << "\".\n";
    }

    // Borrow again after return
    if (user2 && book1 && user2->borrowBook(*book1))
        cout << user2->name << " borrowed \"" << book1->title << "\" after return.\n";

    // ===== Final Status =====
    lib.displayAllBooks();
    lib.displayAllUsers();

    return 0;
}