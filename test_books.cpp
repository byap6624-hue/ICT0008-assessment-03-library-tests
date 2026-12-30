// Assessment 3 test of the unchanged Assessment 2 implementation.
#define main assessment2_main
#include "library.cpp"
#undef main
#include <cassert>
#include <iostream>

static Book makeBook(const std::string& t, const std::string& a, const std::string& isbn,
                     const std::string& date, bool available = true) {
    Book b; b.setBookDetails(t, a, isbn, date, available); return b;
}
static void checkSort(const char* name, std::array<Book, 3> books) {
    std::cout << name << " before:";
    for (const auto& b : books) std::cout << ' ' << b.getISBN();
    Book::sortBookData(books);
    std::cout << "\n" << name << " after: ";
    for (const auto& b : books) std::cout << ' ' << b.getISBN();
    std::cout << '\n';
    assert(books[0].getISBN() == "9780141439518");
    assert(books[1].getISBN() == "9780451524935");
    assert(books[2].getISBN() == "9780547928227");
}
int main() {
    Book a = makeBook("Pride and Prejudice", "Jane Austen", "9780141439518", "2024-03-12");
    Book b = makeBook("1984", "George Orwell", "9780451524935", "2024-02-15");
    Book c = makeBook("The Hobbit", "J. R. R. Tolkien", "9780547928227", "2024-01-10");
    std::cout << "VALID INITIALISATION\n";
    a.displayBookDetails(); b.displayBookDetails(); c.displayBookDetails();
    assert(a.getISBN() == "9780141439518" && b.getISBN() == "9780451524935" && c.getISBN() == "9780547928227");
    std::cout << "\nSORT TESTS\n";
    checkSort("Ascending", {a,b,c}); checkSort("Descending", {c,b,a}); checkSort("Mixed", {b,c,a});
    std::cout << "\nBORROW / RETURN\n";
    assert(a.borrowBook()); assert(!a.borrowBook()); a.returnBook(); assert(a.borrowBook());
    std::cout << "Borrow, second borrow rejection, return and re-borrow: PASS\n";
    std::cout << "\nINVALID INFORMATION\n";
    auto invalid = [](const char* label, const std::string& title, const std::string& isbn, const std::string& date) {
        try { (void)makeBook(title, "Author", isbn, date); std::cout << label << ": FAIL (accepted)\n"; assert(false); }
        catch (const std::invalid_argument& e) { std::cout << label << ": rejected (" << e.what() << ")\n"; }
    };
    invalid("Blank title", "", "9780141439518", "2024-03-12");
    invalid("Invalid ISBN", "1984", "not-an-isbn", "2024-02-15");
    invalid("Invalid date", "The Hobbit", "9780547928227", "2024-99-99");
    invalid("Non-leap day", "The Hobbit", "9780547928227", "2023-02-29");
    (void)makeBook("Leap day", "Author", "9780547928227", "2024-02-29");
    std::cout << "Valid leap date accepted. All tests passed.\n";
}
