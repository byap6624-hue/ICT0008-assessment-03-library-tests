# ICT0008 Assessment 3 — Library application and tests

This repository contains the Assessment 2 library application, the revised implementation, and the Assessment 3 tests and recorded results.

## Files

- `library_original.cpp` — original implementation for comparison.
- `library.cpp` — revised implementation with book data validation.
- `test_books.cpp` — valid and invalid book details, three sorting orders, and borrow/return tests.
- `test_wrong_type.cpp` — negative compilation test using an incorrect argument type.
- `baseline_test_output.txt`, `test_output.txt`, `wrong_type_output.txt`, `cli_output.txt` — recorded outputs.
- `README.txt` — original handover notes.

## Build and run

Requires a C++17 compiler such as clang++.

```sh
clang++ -std=c++17 -Wall -Wextra -pedantic library.cpp -o library
./library
```

Enter an ISBN to borrow a book, or `0` to exit.

## Run tests

```sh
clang++ -std=c++17 -Wall -Wextra -pedantic test_books.cpp -o test_books
./test_books
```

The negative test is expected to **fail to compile** because an integer is used where a string title is required:

```sh
clang++ -std=c++17 -Wall -Wextra -pedantic test_wrong_type.cpp -o wrong_type
```

The revised implementation validates nonblank titles and authors, 13-digit ISBNs and calendar dates. It does not validate ISBN checksums. Assertions must remain enabled when running the tests (do not compile with `-DNDEBUG`).
