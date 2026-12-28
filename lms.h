#ifndef LMS_H
#define LMS_H

#include <stdio.h>
#include <time.h>

#define MAX_BOOKS    500
#define MAX_ISSUES   2000
#define TEXT_LEN     100
#define LOAN_DAYS    7
#define FINE_PER_DAY 5
#define BOOKS_FILE   "books.txt"
#define ISSUES_FILE  "issued.txt"

typedef struct {
    int id;
    char title[TEXT_LEN];
    char author[TEXT_LEN];
    int quantity;               /* copies available now */
} Book;

typedef struct {
    int issueId, bookId, userId;
    char userName[TEXT_LEN];
    time_t issueDate, dueDate;
    time_t returnDate;          /* 0 = not returned yet */
    int fine;
} Issue;

extern Book books[MAX_BOOKS];
extern Issue issues[MAX_ISSUES];
extern int bookCount, issueCount;

/* utils.c */
void readText(const char *prompt, char *out, int size);
int readInt(const char *prompt, int min, int max);
char readChoice(const char *prompt);
int containsIgnoreCase(const char *text, const char *part);
time_t today(void);
time_t addDays(time_t date, int days);
void formatDate(time_t date, char *out, int size);
int calculateFine(time_t due, time_t returned);

/* books.c */
int findBook(int id);
void addBook(void);
void updateBook(void);
void removeBook(void);
void searchBook(void);
void viewBooks(void);

/* issues.c */
void issueBook(void);
void returnBook(void);
void listIssued(void);

/* files.c */
void loadData(void);
void saveData(void);

#endif
