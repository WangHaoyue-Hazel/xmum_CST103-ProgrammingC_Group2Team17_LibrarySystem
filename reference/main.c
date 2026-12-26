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

/* 01 | Sample catalogue for integration testing. */
void initData(void)
{
    const Book samples[] = {
        {"B1001", "The Hobbit", "J.R.R. Tolkien", 3, 3},
        {"B1002", "1984", "George Orwell", 2, 2},
        {"B1003", "Jane Eyre", "Charlotte Bronte", 1, 1},
        {"B1004", "Pride and Prejudice", "Jane Austen", 2, 2},
        {"B1005", "The Time Machine", "H.G. Wells", 3, 3},
        {"B1006", "Little Women", "Louisa May Alcott", 1, 1}
    };
    memcpy(books, samples, sizeof samples);
    book_count = (int)(sizeof samples / sizeof samples[0]);
    member_count = 0;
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

/* Allow a blank field to cancel entry without changing other menu prompts. */
static void readField(const char *prompt, char *out, int capacity, int allow_blank);

void addBook(void)
{
    Book book = {0};
    if (book_count >= MAX_BOOKS) {
        puts("Book list is full.");
        return;
    }
    readField("Book ID: ", book.ID, ID_LEN, 1);
    if (!book.ID[0]) {
        puts("ID cannot be empty.");
        return;
    }
    if (findBook(book.ID) != -1) {
        puts("This ID already exists.");
        return;
    }
    readString("Title: ", book.title, sizeof book.title);
    readString("Author: ", book.author, sizeof book.author);
    book.total_copies = readInt("Copies (1-10): ", 1, 10);
    book.available_copies = book.total_copies;
    books[book_count++] = book;
    puts("Book added.");
}

void registerMember(void)
{
    Member member = {0};
    if (member_count >= MAX_MEMBERS) {
        puts("Member list is full.");
        return;
    }
    readField("Member ID: ", member.member_ID, ID_LEN, 1);
    if (!member.member_ID[0]) {
        puts("ID cannot be empty.");
        return;
    }
    if (findMember(member.member_ID) != -1) {
        puts("This ID already exists.");
        return;
    }
    readField("Name: ", member.member_name, sizeof member.member_name, 1);
    if (!member.member_name[0]) {
        puts("Name cannot be empty.");
        return;
    }
    members[member_count++] = member;
    puts("Member registered.");
}

/* 02 | Borrow a book. */
void borrowBook(void)
{
    char member_id[ID_LEN];
    char book_id[ID_LEN];
    int member_index;
    int book_index;
    int loan_index;

    readString("Enter Member ID: ", member_id, (int)sizeof member_id);
    member_index = findMember(member_id);
    if (member_index == -1) {
        printf("No member found with ID \"%s\".\n", member_id);
        return;
    }

    readString("Enter Book ID to borrow: ", book_id, (int)sizeof book_id);
    book_index = findBook(book_id);
    if (book_index == -1) {
        printf("No book found with ID \"%s\".\n", book_id);
        return;
    }

    if (books[book_index].available_copies <= 0) {
        printf("Sorry, no copies of \"%s\" are available.\n",
               books[book_index].title);
        return;
    }

    if (members[member_index].borrowed_count < 0 ||
        members[member_index].borrowed_count > MAX_BORROW) {
        puts("The member record is invalid. Please contact library staff.");
        return;
    }
    if (members[member_index].borrowed_count == MAX_BORROW) {
        printf("Borrowing limit reached: a member may borrow at most %d books.\n",
               MAX_BORROW);
        return;
    }

    if (members[member_index].fine_total != 0.00) {
        printf("Borrowing is blocked: the outstanding fine of RM %.2f "
               "must be paid first.\n",
               members[member_index].fine_total);
        return;
    }

    for (loan_index = 0;
         loan_index < members[member_index].borrowed_count;
         ++loan_index) {
        if (strcmp(members[member_index].borrowed_books[loan_index],
                   books[book_index].ID) == 0) {
            printf("This member has already borrowed \"%s\".\n",
                   books[book_index].title);
            return;
        }
    }

    strcpy(members[member_index].borrowed_books[
               members[member_index].borrowed_count],
           books[book_index].ID);
    members[member_index].borrowed_count++;
    books[book_index].available_copies--;

    printf("\"%s\" successfully borrowed.\n", books[book_index].title);
    printf("Loan period: %d days.\n", MAX_BORROW_DAYS);
}

/* 03 | Return book and fine calculation functions - Member 3: Wang Haoyue (CST2609061) */
/*
 * Author      : Wang Haoyue
 * Function    : cal_total_fine
 * Purpose     : Calculate the fine from days kept. Return zero within the
 *               loan period and charge RM0.50 per overdue day.
 * Ethics note : Apply the same loan period and fine rate to every member.
 */
static double cal_total_fine (int borrowed_days){
                    
        if (borrowed_days <= MAX_BORROW_DAYS){
            printf("No fine, please return the book on time.\n");
            return 0.0;
        }
        else{
            return (borrowed_days - MAX_BORROW_DAYS) * FINE_PER_DAY;
            
        }
    }

    /*
 * Author      : Wang Haoyue
 * Function    : removeBook
 * Purpose     : Remove the selected book ID, shift the remaining IDs left
 *               and decrease the member borrowed count.
 * Ethics note : Accurate loan records help prevent incorrect borrowing counts.
 */
static void removeBook(int memberIndex, int borrowedIndex){
        for (int j = borrowedIndex; j < members[memberIndex].borrowed_count - 1; j++)
        {
            strcpy(
                members[memberIndex].borrowed_books[j],
                members[memberIndex].borrowed_books[j + 1]
            );
        }
        members[memberIndex].borrowed_books[
        members[memberIndex].borrowed_count - 1][0] = '\0';
        members[memberIndex].borrowed_count--;
    }

    /*
 * Author      : Wang Haoyue
 * Function    : choice_payment
 * Purpose     : Read the payment choice. Return 0 to pay later or 1 to
 *               continue paying.
 * Ethics note : Clear options allow members to choose when to pay.
 */
static int choice_payment(void)
    {
        return readInt("0. Pay later\n1. Continue paying\nChoice: ", 0, 1);
        
    } //let member to choice whether to proceed paying or not

    /*
 * Author      : Wang Haoyue
 * Function    : exit_or_not
 * Purpose     : Display a prompt asking whether to exit the return operation.
 *               This helper is currently unused.
 * Ethics note : A clear exit prompt helps users avoid leaving accidentally.
 */
static char exit_or_not(void){
        char exit;
        printf("Do you want to exit the returning system ? : [Y/N]");
        scanf("%s",&exit);
        return exit;

    }

/*
 * Author      : Wang Haoyue
 * Function    : returnBook
 * Purpose     : Identify the member and active loan, validate the days kept,
 *               calculate the fine and update loan and stock records.
 * Ethics note : Validate input before updating records and apply the
 *               same fine rules to all members.
 */
void returnBook(void){

        int memberIndex;  //Index of member in members[]
        char inputMemberID[ID_LEN];  //book ID of the user's search
        int found=0;
        char searchID[ID_LEN];
        

        int borrowed_days;

        int bookIndex=-1;    //the book index in the library list
         
        int returnIndex = -1;     //the book the member want to return

        char exit;

        initData();   //call the test data function
        do{
            readString("Please enter your member ID:\n", inputMemberID,ID_LEN);
            memberIndex = findMember(inputMemberID);  //use the functioin to find the memberID, if failed, return -1 and ask user toenter again until the right.


            if(memberIndex == -1)
            {
                printf("Member not found.\n");
            }
        
        }while(memberIndex == -1);

        int count = members[memberIndex].borrowed_count;
        if (count == 0) {
            puts("No books to return.");
            return;
        }
        
        do{
            found = 0;
            readString("Please select a book to return from the borrow_list:ID\n", searchID,ID_LEN);
            bookIndex = findBook(searchID);
            if(bookIndex == -1){
                puts("Invalid input, please enter the book ID again.");
            }
            else{
            for(int i=0; i < members[memberIndex].borrowed_count; i++)
            {
                if(strcmp(books[bookIndex].ID, members[memberIndex].borrowed_books[i])==0){
                    
                    returnIndex = i;
                    found = 1;
                    break;    //back to the if-else
                }
            }
            }
            
            }while(found == 0);

            borrowed_days = readInt("Enter number of days kept: ", 1, 365); 
                
            
        //pay fine

    
        double fine_unpaid = 0.0;
        double fine_paid = 0.0;
        double total_fine;

        if(found==1){

            total_fine = cal_total_fine(borrowed_days);

            if (total_fine == 0.0) {
                puts("No fine is due.");
            } else{
                printf("Fine charged: RM %.2f\n", total_fine);
            }
            if (borrowed_days > MAX_BORROW_DAYS) {
                while (fine_paid < total_fine) {
                    int choice_pay = choice_payment();
                    if (choice_pay == 0) {
                        puts("The unpaid fine is saved.");
                        break;
                    }
                    double payment = readCents("Enter payment in RM: ") / 100.0;
                    if (payment > total_fine - fine_paid) {
                        puts("Payment exceeds the remaining fine. Please try again.");
                        continue;
                    }
                    fine_paid += payment;
                }
            }

            fine_unpaid = total_fine - fine_paid;
            members[memberIndex].fine_total += fine_unpaid;
            ++books[bookIndex].available_copies;
            removeBook(memberIndex, returnIndex);
            puts("Book returned successfully.");
            printf("Fine charged: RM %.2f\n", total_fine);
            printf("Paid now: RM %.2f\n", fine_paid);
            printf("Outstanding fine: RM %.2f\n", members[memberIndex].fine_total);
            return;
        }
}

/* 04 | Display and query functions - Member 4: Jia Beishuo (ENG2509006) */

/*
 * Author      : Jia Beishuo
 * Function    : displayMenu
 * Purpose     : Print the main menu. It only displays text and does not read
 *               input, change records or call any operation.
 * Ethics note : Every operation is listed in plain English so that users can
 *               see all choices before selecting one. The menu contains no
 *               personal data, which keeps the shared screen private.
 */
void displayMenu(void)
{
    puts("\n==============================================================");
    puts("               CAMPUS LIBRARY BORROWING SYSTEM");
    puts("==============================================================");
    puts("1. Add New Book");
    puts("2. Register New Member");
    puts("3. Display All Books");
    puts("4. Search Book");
    puts("5. Borrow Book");
    puts("6. Return Book");
    puts("7. View Member Details");
    puts("8. Pay Fine");
    puts("0. Exit");
    puts("==============================================================");
}

/*
 * Author      : Jia Beishuo
 * Function    : displayAllBooks
 * Purpose     : Display every book currently stored, in a structured table.
 *               Only records 0 .. book_count - 1 are shown. Available copies
 *               are shown as available/total.
 * Ethics note : Only the catalogue fields needed for this operation are shown
 *               (ID, title, author and stock). Member information is not
 *               displayed here. A clear message is printed when the catalogue
 *               is empty instead of showing an empty table.
 */
void displayAllBooks(void)
{
    int i;

    if (book_count <= 0) {
        puts("\nNo books are currently in the library catalogue.");
        return;
    }

    puts("\n--------------------------------------------------------------");
    puts("                       LIST OF ALL BOOKS");
    puts("--------------------------------------------------------------");
    puts("Book ID    Title                          Author               Available/Total");
    puts("-----------------------------------------------------------------------");

    for (i = 0; i < book_count; i++) {
        printf("%-10s %-30s %-20s %d/%d\n",
               books[i].ID,
               books[i].title,
               books[i].author,
               books[i].available_copies,
               books[i].total_copies);
    }

    puts("-----------------------------------------------------------------------");
    printf("Total books: %d\n", book_count);
}

/*
 * Author      : Jia Beishuo
 * Function    : searchBook
 * Purpose     : Search the catalogue by exact Book ID or by a title keyword.
 *               Mode 1 uses findBook() for an exact, case-sensitive ID match.
 *               Mode 2 uses strstr() for a partial, case-sensitive title match.
 *               Every matching book is displayed; a clear message is printed
 *               when there is no match.
 * Ethics note : The search is read-only. It does not change stock, loan lists
 *               or fines. The user is told exactly which search mode is active
 *               and what was searched, so the result is transparent. Only
 *               catalogue fields are shown; no member data is disclosed.
 */
void searchBook(void)
{
    char query[ID_LEN];
    char keyword[100];
    int mode;
    int i;
    int matches = 0;
    int header_printed = 0;

    puts("\n--------------------------------------------------------------");
    puts("                         SEARCH BOOK");
    puts("--------------------------------------------------------------");

    mode = readInt("Search by (1 = Book ID, 2 = Title keyword): ", 1, 2);

    if (mode == 1) {
        readString("Enter Book ID: ", query, (int)sizeof query);

        i = findBook(query);
        if (i < 0) {
            printf("No book found with Book ID \"%s\".\n", query);
            return;
        }

        puts("");
        puts("Book ID    Title                          Author               Available/Total");
        puts("-----------------------------------------------------------------------");
        printf("%-10s %-30s %-20s %d/%d\n",
               books[i].ID,
               books[i].title,
               books[i].author,
               books[i].available_copies,
               books[i].total_copies);
        puts("\n1 book(s) found.");
    } else {
        readString("Enter title keyword: ", keyword, (int)sizeof keyword);

        for (i = 0; i < book_count; i++) {
            if (strstr(books[i].title, keyword) != NULL) {
                if (!header_printed) {
                    puts("");
                    puts("Book ID    Title                          Author               Available/Total");
                    puts("-----------------------------------------------------------------------");
                    header_printed = 1;
                }
                printf("%-10s %-30s %-20s %d/%d\n",
                       books[i].ID,
                       books[i].title,
                       books[i].author,
                       books[i].available_copies,
                       books[i].total_copies);
                matches++;
            }
        }

        if (matches == 0) {
            printf("No book found with title containing \"%s\".\n", keyword);
        } else {
            printf("\n%d book(s) found.\n", matches);
        }
    }
}

/*
 * Author      : Jia Beishuo
 * Function    : viewMemberDetails
 * Purpose     : Look up one member by Member ID and display the details needed
 *               for this operation: the member's name, borrowed book IDs with
 *               titles, number of books borrowed and outstanding fine.
 *               findBook() is used to add the title for each borrowed book ID.
 * Ethics note : Only the member selected by the user is displayed; the full
 *               member list is never printed. The fine is shown to two decimal
 *               places, and a reminder is shown when a fine blocks borrowing so
 *               that the user understands the consequence of the balance.
 */
void viewMemberDetails(void)
{
    char id[ID_LEN];
    int index;
    int i;
    int limit;
    int shown = 0;
    const Member *member;

    puts("\n--------------------------------------------------------------");
    puts("                      MEMBER DETAILS");
    puts("--------------------------------------------------------------");

    readString("Enter Member ID: ", id, (int)sizeof id);
    index = findMember(id);

    if (index < 0) {
        printf("No member found with Member ID \"%s\".\n", id);
        return;
    }

    member = &members[index];

    printf("\nMember ID        : %s\n", member->member_ID);
    printf("Member Name      : %s\n", member->member_name);
    puts("Borrowed Books   :");

    /*
     * The loop is capped by MAX_BORROW so that a damaged or inconsistent
     * borrowed_count value can never make the program read past the array.
     * Empty slots in the borrowed list are skipped.
     */
    limit = member->borrowed_count;
    if (limit > MAX_BORROW) {
        limit = MAX_BORROW;
    }
    if (limit < 0) {
        limit = 0;
    }

    for (i = 0; i < limit; i++) {
        int book_index;

        if (member->borrowed_books[i][0] == '\0') {
            continue;
        }

        book_index = findBook(member->borrowed_books[i]);
        printf("  %d. %s - ",
               i + 1,
               member->borrowed_books[i]);

        if (book_index >= 0) {
            printf("%s\n", books[book_index].title);
        } else {
            puts("(book record not found)");
        }
        shown++;
    }

    if (shown == 0) {
        puts("  None");
    }

    printf("Total Borrowed   : %d of %d\n",
           member->borrowed_count,
           MAX_BORROW);
    printf("Outstanding Fine : RM %.2f\n", member->fine_total);

    if (member->fine_total > 0.0) {
        puts("Note: Borrowing is blocked until the outstanding fine is fully paid.");
    }
}

/* 05 | Consume the entire line even on overflow. Capacity includes the NUL. */
void readString(const char *prompt, char *out, int capacity)
{
    readField(prompt, out, capacity, 0);
}

static void readField(const char *prompt, char *out, int capacity, int allow_blank)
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
        if (!bad && (allow_blank || start < n)) {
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

/* 05 | Settle a deferred balance using the same payment rules. */
void payFine(void)
{
    char id[ID_LEN];
    readString("Member ID: ", id, ID_LEN);
    int m = findMember(id);
    if (m < 0) {
        puts("Member not found.");
        return;
    }
    collectFine(m);
}
