ICT0008 Assessment 3 - Library application test and handover

Files
library_original.cpp - Assessment 2 source, retained for comparison.
library.cpp - revised source, with input validation and an explicit return from main.
test_books.cpp - valid/invalid input, ISBN sorting and borrow/return tests.
test_wrong_type.cpp - deliberately invalid C++ type; compilation is expected to fail.
baseline_test_output.txt - output from the original source before validation was added.
test_output.txt - output after the fix.
wrong_type_output.txt - compiler output from the deliberate negative test.
cli_output.txt - revised application output from valid, repeat, unknown and exit inputs.

Build and test with a C++17 compiler:
clang++ -std=c++17 -Wall -Wextra -pedantic library.cpp -o library
clang++ -std=c++17 -Wall -Wextra -pedantic test_books.cpp -o test_books
./test_books
clang++ -std=c++17 -Wall -Wextra -pedantic test_wrong_type.cpp -o wrong_type
The last command must fail; 42 is not a valid string argument.
Run ./library to use the catalogue. Enter an ISBN, then 0 to quit.

The revised setter rejects empty/blank titles and authors, ISBNs other than 13 digits, and invalid calendar dates. It does not check ISBN checksums. The program is a console prototype and does not implement all of the broader capabilities listed in the assessment brief. The student must demonstrate the application, provide any additional evidence required by the assessor, and obtain trainer acceptance.
