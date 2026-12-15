//  LIBRARY MANAGEMENT SYSTEM using C++ only
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <algorithm>
#include <limits>
using namespace std;
//  BOOK CLASS
class Book {
public:
    int    id;
    string title;
    string author;
    string isbn;
    string genre;
    int    year;
    int    totalCopies;
    int    availableCopies;
    Book() {}
    Book(int id, string title, string author, string isbn,
        string genre, int year, int copies)
        : id(id), title(title), author(author), isbn(isbn),
        genre(genre), year(year),
        totalCopies(copies), availableCopies(copies) {}
    bool isAvailable() const {
        return availableCopies > 0;
    }
    void display() const {
        cout << " ID       : " << left << setw(28) << id         << "\n";
        cout << " Title    : " << left << setw(28) << title      << "\n";
        cout << " Author   : " << left << setw(28) << author     << "\n";
        cout << " ISBN     : " << left << setw(28) << isbn       << "\n";
        cout << " Genre    : " << left << setw(28) << genre      << "\n";
        cout << " Year     : " << left << setw(28) << year       << "\n";
        cout << " Copies   : " << left << setw(28)
        << (to_string(availableCopies) + " / " + to_string(totalCopies)) << "\n";
        cout << " Status   : " << left << setw(28)
        << (isAvailable() ? "✔️ Available" : "X All Issued") << "\n";
    }
};
//  MEMBER CLASS
class Member {
public:
    int    memberId;
    string name;
    string contact;
    vector<int> borrowedBookIds;  // IDs of books currently borrowed
    Member() {}
    Member(int id, string name, string contact)
        : memberId(id), name(name), contact(contact) {}
    void display() const {
        cout << " Member ID : " << left << setw(27) << memberId  << "\n";
        cout << " Name      : " << left << setw(27) << name      << "\n";
        cout << " Contact   : " << left << setw(27) << contact   << "\n";
        cout << " Borrowed  : " << left << setw(27)
        << borrowedBookIds.size() << "\n";
    }
};
//  LIBRARY CLASS
class Library {
private:
    vector<Book>   books;
    vector<Member> members;
    int nextBookId   = 1;
    int nextMemberId = 1;
    const string BOOKS_FILE   = "books.dat";
    const string MEMBERS_FILE = "members.dat";
    //Helpers
    void printHeader(const string& title) {
        cout  << left << setw(40) << title << "\n";
    }
    void printSeparator() {
        cout << "  ---\n";
    }
    Book* findBookById(int id) {
        for (auto& b : books)
            if (b.id == id) return &b;
        return nullptr;
    }
    Member* findMemberById(int id) {
        for (auto& m : members)
            if (m.memberId == id) return &m;
        return nullptr;
    }
    string toLower(const string& s) {
        string result = s;
        transform(result.begin(), result.end(), result.begin(), ::tolower);
        return result;
    }
public:
    //Save & Load
    void saveBooks() {
        ofstream f(BOOKS_FILE);
        for (auto& b : books) {
            f << b.id << "\n" << b.title << "\n" << b.author << "\n"
                << b.isbn << "\n" << b.genre << "\n" << b.year << "\n"
                << b.totalCopies << "\n" << b.availableCopies << "\n";
        }
        f.close();
    }
    void loadBooks() {
        ifstream f(BOOKS_FILE);
        if (!f.is_open()) return;
        Book b;
        while (f >> b.id) {
            f.ignore();
            getline(f, b.title);
            getline(f, b.author);
            getline(f, b.isbn);
            getline(f, b.genre);
            f >> b.year >> b.totalCopies >> b.availableCopies;
            f.ignore();
            books.push_back(b);
            if (b.id >= nextBookId) nextBookId = b.id + 1;
        }
        f.close();
    }
    void saveMembers() {
        ofstream f(MEMBERS_FILE);
        for (auto& m : members) {
            f << m.memberId << "\n" << m.name << "\n" << m.contact << "\n";
            f << m.borrowedBookIds.size() << "\n";
            for (int id : m.borrowedBookIds) f << id << "\n";
        }
        f.close();
    }
    void loadMembers() {
        ifstream f(MEMBERS_FILE);
        if (!f.is_open()) return;
        Member m;
        while (f >> m.memberId) {
            f.ignore();
            getline(f, m.name);
            getline(f, m.contact);
            m.borrowedBookIds.clear();
            int cnt; f >> cnt; f.ignore();
            for (int i = 0; i < cnt; i++) {
                int bid; f >> bid; f.ignore();
                m.borrowedBookIds.push_back(bid);
            }
            members.push_back(m);
            if (m.memberId >= nextMemberId) nextMemberId = m.memberId + 1;
        }
        f.close();
    }
    //1.ADD BOOK
    void addBook() {
        printHeader("ADD NEW BOOK");
        Book b;
        b.id = nextBookId++;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "  Title   : "; getline(cin, b.title);
        cout << "  Author  : "; getline(cin, b.author);
        cout << "  ISBN    : "; getline(cin, b.isbn);
        cout << "  Genre   : "; getline(cin, b.genre);
        cout << "  Year    : "; cin >> b.year;
        cout << "  Copies  : "; cin >> b.totalCopies;
        b.availableCopies = b.totalCopies;
        books.push_back(b);
        saveBooks();
        cout << "\n  ✔️ Book added successfully! (ID: " << b.id << ")\n";
    }
    //2.DISPLAY ALL BOOKS
    void displayAllBooks() {
        printHeader("ALL BOOKS");
        if (books.empty()) {
            cout << "  No books found in the library.\n";
            return;
        }
        cout << "  Total books: " << books.size() << "\n";
        for (auto& b : books) b.display();
    }
    //3.SEARCH BOOK
    void searchBook() {
        printHeader("SEARCH BOOK");
        cout << "  Search by:\n";
        cout << "  [1] Title\n  [2] Author\n  [3] ISBN\n  [4] ID\n";
        cout << "  Choice: ";
        int ch; cin >> ch;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        string keyword;
        bool   found = false;
        if (ch == 4) {
            cout << "  Enter Book ID: ";
            int id; cin >> id;
            Book* b = findBookById(id);
            if (b) { b->display(); found = true; }
        } else {
            cout << "  Enter keyword: ";
            getline(cin, keyword);
            string kw = toLower(keyword);
            for (auto& b : books) {
                bool match = false;
                if (ch == 1 && toLower(b.title).find(kw)  != string::npos) match = true;
                if (ch == 2 && toLower(b.author).find(kw) != string::npos) match = true;
                if (ch == 3 && toLower(b.isbn).find(kw)   != string::npos) match = true;
                if (match) { b.display(); found = true; }
            }
        }
        if (!found) cout << "  X No matching books found.\n";
    }
    //4.UPDATE BOOK
    void updateBook() {
        printHeader("UPDATE BOOK");
        cout << "  Enter Book ID to update: ";
        int id; cin >> id;
        Book* b = findBookById(id);
        if (!b) { cout << "  X Book not found.\n"; return; }
        b->display();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "  New Title   (Enter to keep): ";
        string s; getline(cin, s);
        if (!s.empty()) b->title = s;
        cout << "  New Author  (Enter to keep): ";
        getline(cin, s);
        if (!s.empty()) b->author = s;
        cout << "  New Genre   (Enter to keep): ";
        getline(cin, s);
        if (!s.empty()) b->genre = s;
        saveBooks();
        cout << "  ✔️ Book updated successfully!\n";
    }
    //5.DELETE BOOK
    void deleteBook() {
        printHeader("DELETE BOOK");
        cout << "  Enter Book ID to delete: ";
        int id; cin >> id;
        auto it = find_if(books.begin(), books.end(),
                    [id](const Book& b){ return b.id == id; });
        if (it == books.end()) { cout << "  X Book not found.\n"; return; }
        cout << "  Deleting: " << it->title << "\n";
        cout << "  Confirm? (y/n): ";
        char c; cin >> c;
        if (c == 'y' || c == 'Y') {
            books.erase(it);
            saveBooks();
            cout << "  ✔️ Book deleted.\n";
        } else {
            cout << "  Cancelled.\n";
        }
    }
    //6.ADD MEMBER
    void addMember() {
        printHeader("ADD NEW MEMBER");
        Member m;
        m.memberId = nextMemberId++;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "  Name    : "; getline(cin, m.name);
        cout << "  Contact : "; getline(cin, m.contact);
        members.push_back(m);
        saveMembers();
        cout << "\n  ✔️ Member added! (ID: " << m.memberId << ")\n";
    }
    //7.DISPLAY ALL MEMBERS
    void displayAllMembers() {
        printHeader("ALL MEMBERS");
        if (members.empty()) {
            cout << "  No members registered.\n";
            return;
        }
        cout << "  Total members: " << members.size() << "\n";
        for (auto& m : members) m.display();
    }
    //8.ISSUE BOOK
    void issueBook() {
        printHeader("ISSUE BOOK");
        cout << "  Member ID : "; int mid; cin >> mid;
        cout << "  Book ID   : "; int bid; cin >> bid;
        Member* m = findMemberById(mid);
        Book*   b = findBookById(bid);
        if (!m) { cout << "  X Member not found.\n"; return; }
        if (!b) { cout << "  X Book not found.\n"; return; }
        if (!b->isAvailable()) {
            cout << "  X No copies available right now.\n"; return;
        }
        //Check already borrowed
        for (int id : m->borrowedBookIds) {
            if (id == bid) {
                cout << "  X Member already has this book.\n"; return;
            }
        }
        b->availableCopies--;
        m->borrowedBookIds.push_back(bid);
        saveBooks();
        saveMembers();
        cout << "\n  ✔️ \"" << b->title << "\" issued to " << m->name << ".\n";
        cout << "  Remaining copies: " << b->availableCopies << "\n";
    }
    //9. RETURN BOOK
    void returnBook() {
        printHeader("RETURN BOOK");
        cout << "  Member ID : "; int mid; cin >> mid;
        cout << "  Book ID   : "; int bid; cin >> bid;
        Member* m = findMemberById(mid);
        Book*   b = findBookById(bid);
        if (!m) { cout << "  X Member not found.\n"; return; }
        if (!b) { cout << "  X Book not found.\n"; return; }
        auto it = find(m->borrowedBookIds.begin(), m->borrowedBookIds.end(), bid);
        if (it == m->borrowedBookIds.end()) {
            cout << "  X This member did not borrow that book.\n"; return;
        }
        m->borrowedBookIds.erase(it);
        b->availableCopies++;
        saveBooks();
        saveMembers();
        cout << "\n  ✔️ \"" << b->title << "\" returned by " << m->name << ".\n";
        cout << "  Available copies: " << b->availableCopies << "\n";
    }
    //10. VIEW MEMBER BORROWED
    void viewBorrowedBooks() {
        printHeader("BORROWED BOOKS BY MEMBER");
        cout << "  Member ID: "; int mid; cin >> mid;
        Member* m = findMemberById(mid);
        if (!m) { cout << "  X Member not found.\n"; return; }
        cout << "\n  Member: " << m->name << "\n";
        if (m->borrowedBookIds.empty()) {
            cout << "  No books currently borrowed.\n"; return;
        }
        cout << "  Currently borrowed:\n";
        for (int id : m->borrowedBookIds) {
            Book* b = findBookById(id);
            if (b) cout << "    -> [" << b->id << "] " << b->title
                        << " by " << b->author << "\n";
        }
    }
    //MAIN MENU
    void run() {
        loadBooks();
        loadMembers();
        cout << " \v";
        cout << "      LIBRARY MANAGEMENT SYSTEM    \n";
        int choice;
        do {
            cout << "\n  ---------- MAIN MENU ---------\n";
            cout << "    BOOKS                                 \n";
            cout << "     [1] Add Book                         \n";
            cout << "     [2] Display All Books                \n";
            cout << "     [3] Search Book                      \n";
            cout << "     [4] Update Book                      \n";
            cout << "     [5] Delete Book                      \n";
            cout << "    MEMBERS                               \n";
            cout << "     [6] Add Member                       \n";
            cout << "     [7] Display All Members              \n";
            cout << "    TRANSACTIONS                          \n";
            cout << "     [8] Issue Book                       \n";
            cout << "     [9] Return Book                      \n";
            cout << "     [10] View Member's Borrowed Books    \n";
            cout << "     [0] Exit                             \n";
            cout << "    ---------------------------\n";
            cout << "  Choice: ";
            cin >> choice;
            switch (choice) {
                case 1:  addBook();             break;
                case 2:  displayAllBooks();     break;
                case 3:  searchBook();          break;
                case 4:  updateBook();          break;
                case 5:  deleteBook();          break;
                case 6:  addMember();           break;
                case 7:  displayAllMembers();   break;
                case 8:  issueBook();           break;
                case 9:  returnBook();          break;
                case 10: viewBorrowedBooks();   break;
                case 0:
                    cout << "\n  Goodbye! Data is saved.\n"; break;
                default:
                    cout << "  ✘ Invalid option. Try again.\n";
            }
        } while (choice != 0);
    }
};
//MAIN
int main() {
    Library lib;
    lib.run();
    return 0;
}