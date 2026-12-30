// Negative compile test: incorrect argument type should be rejected.
#define main assessment2_main
#include "library.cpp"
#undef main
int main() {
    Book b;
    b.setBookDetails(42, "Jane Austen", "9780141439518", "2024-03-12", true);
}
