#include "lms.h"

int findBook(int id)
{
    for (int i = 0; i < bookCount; i++)
        if (books[i].id == id) return i;
    return -1;
}

static void printBook(const Book *b)
{
    printf("ID: %-5d Title: %s | Author: %s | Available: %d\n",
           b->id, b->title, b->author, b->quantity);
}

/* Prints matches on title (or author) and returns how many were found. */
static int printMatches(const char *text, int byAuthor, int *last)
{
    int found = 0;
    for (int i = 0; i < bookCount; i++) {
        const char *field = byAuthor ? books[i].author : books[i].title;
        if (containsIgnoreCase(field, text)) {
            printBook(&books[i]);
            if (last) *last = i;
            found++;
        }
    }
    if (!found) puts("No matching book.");
    return found;
}

/* Submenu shared by Update and Remove. Returns an index or -1. */
static int selectBook(void)
{
    puts("\nA. By Book ID\nB. By Book Name\nC. Back to Main Menu");
    char choice = readChoice("Choice: ");
    int index = -1;

    if (choice == 'A') {
        index = findBook(readInt("Book ID: ", 1, 999999));
        if (index < 0) puts("Book not found.");
    } else if (choice == 'B') {
        char name[TEXT_LEN];
        readText("Book name: ", name, sizeof name);
        int found = printMatches(name, 0, &index);
        if (found > 1) {
            index = findBook(readInt("Several matches. Enter Book ID: ", 1, 999999));
            if (index < 0) puts("Book not found.");
        }
    } else if (choice != 'C') {
        puts("Invalid choice.");
    }
    return index;
}

void addBook(void)
{
    if (bookCount == MAX_BOOKS) { puts("Library is full."); return; }

    Book b;
    b.id = readInt("Book ID: ", 1, 999999);
    if (findBook(b.id) >= 0) { puts("That ID already exists."); return; }
    readText("Title: ", b.title, sizeof b.title);
    readText("Author: ", b.author, sizeof b.author);
    b.quantity = readInt("Quantity: ", 0, 10000);
    books[bookCount++] = b;
    puts("Book added.");
}

void updateBook(void)
{
    int i = selectBook();
    if (i < 0) return;
    printBook(&books[i]);
    readText("New title: ", books[i].title, TEXT_LEN);
    readText("New author: ", books[i].author, TEXT_LEN);
    books[i].quantity = readInt("New available quantity: ", 0, 10000);
    puts("Book updated.");
}

void removeBook(void)
{
    int i = selectBook();
    if (i < 0) return;
    for (int k = 0; k < issueCount; k++)
        if (issues[k].bookId == books[i].id && issues[k].returnDate == 0) {
            puts("Cannot remove: copies are still issued.");
            return;
        }
    printBook(&books[i]);
    if (readChoice("Delete this book? (y/n): ") != 'Y') return;
    for (; i < bookCount - 1; i++) books[i] = books[i + 1];
    bookCount--;
    puts("Book removed.");
}

void searchBook(void)
{
    puts("\nA. By Book ID\nB. By Book Name\nC. By Author Name\nD. Back to Main Menu");
    char choice = readChoice("Choice: ");

    if (choice == 'A') {
        int i = findBook(readInt("Book ID: ", 1, 999999));
        if (i < 0) puts("Book not found.");
        else printBook(&books[i]);
    } else if (choice == 'B' || choice == 'C') {
        char text[TEXT_LEN];
        readText("Search text: ", text, sizeof text);
        printMatches(text, choice == 'C', NULL);
    } else if (choice != 'D') {
        puts("Invalid choice.");
    }
}

void viewBooks(void)
{
    if (bookCount == 0) puts("No books yet.");
    for (int i = 0; i < bookCount; i++) printBook(&books[i]);
}
