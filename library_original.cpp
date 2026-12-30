#include <algorithm>
#include <array>
#include <iostream>
#include <string>

class Book {
    std::string title, author, isbn, dateAdd;
    bool available = true;
public:
    void setBookDetails(const std::string& t, const std::string& a,
                        const std::string& i, const std::string& date, bool isAvailable = true) {
        title = t; author = a; isbn = i; dateAdd = date; available = isAvailable;
    }
    const std::string& getISBN() const { return isbn; }
    void displayBookDetails() const {
        std::cout << "Title: " << title << " | Author: " << author << " | ISBN: " << isbn
                  << " | " << (available ? "Available" : "Borrowed") << '\n';
    }
    bool borrowBook() {
        if (!available) return false;
        available = false;
        return true;
    }
    void returnBook() { available = true; }
    template <std::size_t N>
    static void sortBookData(std::array<Book, N>& books) {
        std::sort(books.begin(), books.end(), [](const Book& a, const Book& b) {
            return a.getISBN() < b.getISBN();
        });
    }
};

int main() {
    std::array<Book, 5> books;
    books[0].setBookDetails("The Hobbit", "J. R. R. Tolkien", "9780547928227", "2024-01-10");
    books[1].setBookDetails("1984", "George Orwell", "9780451524935", "2024-02-15");
    books[2].setBookDetails("Pride and Prejudice", "Jane Austen", "9780141439518", "2024-03-12");
    books[3].setBookDetails("The Great Gatsby", "F. Scott Fitzgerald", "9780743273565", "2024-04-07", false);
    books[4].setBookDetails("Fahrenheit 451", "Ray Bradbury", "9781451673319", "2024-05-20");
    Book::sortBookData(books);
    std::cout << "Library catalogue (sorted by ISBN):\n";
    for (const auto& book : books) book.displayBookDetails();
    std::string input;
    while (true) {
        std::cout << "Enter ISBN to borrow (0 to quit): ";
        if (!std::getline(std::cin, input)) break;
        if (input == "0") break;
        auto it = std::find_if(books.begin(), books.end(), [&](const Book& book) {
            return book.getISBN() == input;
        });
        if (it == books.end()) std::cout << "Error: ISBN not found.\n";
        else if (!it->borrowBook()) std::cout << "Error: book is unavailable.\n";
        else { std::cout << "Book borrowed successfully.\n"; it->displayBookDetails(); }
    }
    std::cout << "Goodbye.\n";
}
