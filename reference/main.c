/*
 * CST103 | Team 17 | Interface proposal v1.0
 * AI-generated integration sandbox only. Do not submit or adapt for assessment.
 * Build only this file. The repository's library.h.c is an earlier draft.
 */
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 20
#define MAX_MEMBERS 10
#define MAX_BORROW 3
#define MAX_BORROW_DAYS 14
#define FINE_PER_DAY 0.50
#define ID_LEN 20

typedef struct {
    char ID[ID_LEN], title[100], author[50];
    int total_copies, available_copies;
} Book;

typedef struct {
    char member_ID[ID_LEN], member_name[100];
    char borrowed_books[MAX_BORROW][ID_LEN];
    int borrowed_count;
    int borrowed_days[MAX_BORROW];   //Wang Hoayue

    double fine_total; /* RM, not cents */
} Member;

Book books[MAX_BOOKS];
Member members[MAX_MEMBERS];
int book_count, member_count;

/* Public API: preserve these names and parameter types during integration. */
void initData(void);
int findBook(const char *id);
int findMember(const char *id);
void addBook(void);
void registerMember(void);
void borrowBook(void);
void returnBook(void);
void displayMenu(void);
void displayAllBooks(void);
void searchBook(void);
void viewMemberDetails(void);
int readInt(const char *prompt, int min, int max);
void readString(const char *prompt, char *out, int capacity);
int readCents(const char *prompt);
void payFine(void);

/* 05 | Dispatch one action per iteration. No recursive menus. */
int main(void)
{
    initData();
    for (;;) {
        displayMenu();
        switch (readInt("Choice: ", 0, 8)) {
            case 1: addBook(); break;
            case 2: registerMember(); break;
            case 3: displayAllBooks(); break;
            case 4: searchBook(); break;
            case 5: borrowBook(); break;
            case 6: returnBook(); break;
            case 7: viewMemberDetails(); break;
            case 8: payFine(); break;
            case 0: puts("Goodbye!"); return 0;
        }
    }
}

/* 01 | Empty in-memory store. Optional sample records belong here. */
void initData(void)
{
    book_count = member_count = 0;
}

int findBook(const char *id)
{
    for (int i = 0; i < book_count; ++i)
        if (strcmp(books[i].ID, id) == 0) return i;
    return -1;
}

int findMember(const char *id)
{
    for (int i = 0; i < member_count; ++i)
        if (strcmp(members[i].member_ID, id) == 0) return i;
    return -1;
}

/* TODO 01 | Check capacity, unique ID and 1..10 copies before insertion. */
void addBook(void) { puts("[TODO 01] Add New Book"); }
void registerMember(void) { puts("[TODO 01] Register New Member"); }

/* TODO 02 | Validate stock, loan limit, debt and duplicates before mutation. */
void borrowBook(void) { puts("[TODO 02] Borrow Book"); }

/* TODO 03 | Select an active loan, validate 1..365 days, update stock and debt. */
void returnBook(void) { puts("[TODO 03] Return Book"); }

/* 04 | Display only. Caller controls navigation. */
void displayMenu(void)
{
    puts("\nCAMPUS LIBRARY BORROWING SYSTEM  [interface demo]\n"
         "1. Add New Book\n2. Register New Member\n3. Display All Books\n"
         "4. Search Book\n5. Borrow Book\n6. Return Book\n"
         "7. View Member Details\n8. Pay Fine\n0. Exit");
}

/* TODO 04 | Only show data needed by the selected operation. */
void displayAllBooks(void) { puts("[TODO 04] Display All Books"); }
void searchBook(void) { puts("[TODO 04] Search Book"); }
void viewMemberDetails(void) { puts("[TODO 04] View Member Details"); }

/* 05 | Consume the entire line even on overflow. Capacity includes the NUL. */
void readString(const char *prompt, char *out, int capacity)
{
    if (!out || capacity < 2) {
        fputs("Invalid input buffer.\n", stderr);
        exit(EXIT_FAILURE);
    }
    for (;;) {
        fputs(prompt, stdout);
        fflush(stdout);
        int c, n = 0, bad = 0;
        while ((c = getchar()) != EOF && c != '\n') {
            if (c == 0 || n >= capacity - 1) bad = 1;
            else out[n++] = (char)c;
        }
        if (ferror(stdin)) { perror("stdin"); exit(EXIT_FAILURE); }
        if (c == EOF && !n && !bad) { puts("\nGoodbye!"); exit(EXIT_SUCCESS); }
        while (n && isspace((unsigned char)out[n - 1])) --n;
        int start = 0;
        while (start < n && isspace((unsigned char)out[start])) ++start;
        if (!bad && start < n) {
            memmove(out, out + start, (size_t)(n - start));
            out[n - start] = '\0';
            return;
        }
        printf("Enter nonblank text up to %d bytes.\n", capacity - 1);
    }
}

int readInt(const char *prompt, int min, int max)
{
    char line[64], *end;
    for (;;) {
        readString(prompt, line, sizeof line);
        errno = 0;
        long value = strtol(line, &end, 10);
        if (!errno && end != line && !*end && value >= min && value <= max)
            return (int)value;
        printf("Enter an integer from %d to %d.\n", min, max);
    }
}

/* Convert decimal RM directly to cents. Reject overflow and excess precision. */
int readCents(const char *prompt)
{
    char line[64];
    for (;;) {
        readString(prompt, line, sizeof line);
        char *p = line;
        int rm = 0, cents = 0;
        while (isdigit((unsigned char)*p)) {
            int digit = *p - '0';
            if (rm > (INT_MAX / 100 - digit) / 10) break;
            rm = rm * 10 + digit;
            ++p;
        }
        if (p != line && *p == '.' && isdigit((unsigned char)p[1])) {
            ++p;
            cents = 10 * (*p++ - '0');
            if (isdigit((unsigned char)*p)) cents += *p++ - '0';
        }
        if (!*p && (rm || cents) && rm <= (INT_MAX - cents) / 100)
            return rm * 100 + cents;
        puts("Enter a positive RM amount, e.g. 1.50.");
    }
}

/* TODO 05 | Display balance, accept at most the debt, subtract in cents. */
void payFine(void) { puts("[TODO 05] Pay Fine"); }
