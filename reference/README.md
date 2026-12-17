# CST103 · Interface sandbox v1.0

AI-generated reference for discussing interfaces only. The course requires original work. Do not submit or adapt this code as assessed work.

Run from this directory on macOS or Linux.

    cc -std=c11 -Wall -Wextra -pedantic main.c -o demo
    ./demo
    sh smoke.sh

Compile only main.c. The earlier library.h.c draft in the repository root is independent. No database or saved state is needed.

| Team role | Interface | Demo status |
|---|---|---|
| 01 Data | initData, findBook, findMember | Empty store, exact string lookup, zero-based index or -1 |
| 01 Entry | addBook, registerMember | 1, 2 placeholders |
| 02 Loans | borrowBook | 5 placeholder |
| 03 Returns | returnBook | 6 placeholder |
| 04 Display | displayMenu, displayAllBooks, searchBook, viewMemberDetails | Menu runs, 3, 4, 7 placeholders |
| 05 Integration | main, readString, readInt, readCents, payFine | Dispatch and exit run, 8 placeholder |

Use the shared arrays only up to their counts. IDs include letters. Text capacity includes the terminator. Integer bounds are inclusive. readCents accepts positive RM amounts with zero to two decimal places and returns integer cents. Member.fine_total is in RM. Only the return operation adds debt and only payment reduces it.

The smoke check verifies the original demo placeholders, not completed business operations. It does not count as the group's test evidence.
