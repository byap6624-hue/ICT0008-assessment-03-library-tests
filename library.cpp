#include <algorithm>
#include <array>
#include <iostream>
#include <cctype>
#include <stdexcept>
#include <string>

class Book {
    static bool validDate(const std::string& d) {
        if (d.size() != 10 || d[4] != '-' || d[7] != '-') return false;
        for (std::size_t i = 0; i < d.size(); ++i)
            if (i != 4 && i != 7 && !std::isdigit(static_cast<unsigned char>(d[i]))) return false;
        int year = std::stoi(d.substr(0, 4)), month = std::stoi(d.substr(5, 2)), day = std::stoi(d.substr(8, 2));
        if (year < 1 || month < 1 || month > 12) return false;
        const int days[] = {31,28,31,30,31,30,31,31,30,31,30,31};
        int limit = days[month - 1];
        if (month == 2 && (year % 400 == 0 || (year % 4 == 0 && year % 100 != 0))) ++limit;
        return day >= 1 && day <= limit;
    }
    static bool nonblank(const std::string& value) {
        return value.find_first_not_of(" \t\r\n") != std::string::npos;
    }
    std::string title, author, isbn, dateAdd;
    bool available = true;
public:
    void setBookDetails(const std::string& t, const std::string& a,
                        const std::string& i, const std::string& date, bool isAvailable = true) {
        if (!nonblank(t) || !nonblank(a)) throw std::invalid_argument("Title and author must not be blank");
        if (i.size() != 13 || !std::all_of(i.begin(), i.end(), [](unsigned char ch) { return std::isdigit(ch); }))
            throw std::invalid_argument("ISBN must contain 13 digits");
        if (!validDate(date)) throw std::invalid_argument("Date must be a valid YYYY-MM-DD date");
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
    return 0;
}
