#include "lms.h"

Book books[MAX_BOOKS];
Issue issues[MAX_ISSUES];
int bookCount = 0, issueCount = 0;

int main(void)
{
    loadData();
    for (;;) {

	     printf("\t|---------------------------------|\n");
             printf("\t|       BOOK MANAGEMENT MENU      |\n");
             printf("\t|---------------------------------|\n");
             printf("\t|     1.    Add New Book          |\n");
             printf("\t|---------------------------------|\n");
             printf("\t|     2.    Update Book Details   |\n");
             printf("\t|---------------------------------|\n");
             printf("\t|     3.    Remove Book           |\n");
             printf("\t|---------------------------------|\n");
             printf("\t|     4.    Search Book           |\n");
             printf("\t|---------------------------------|\n");
             printf("\t|     5.    View All Books        |\n");
             printf("\t|---------------------------------|\n");
             printf("\t|     6.    Issue Book            |\n");
             printf("\t|---------------------------------|\n");
             printf("\t|     7.    Return Book           |\n");
             printf("\t|---------------------------------|\n");
             printf("\t|     8.    List Issued Book      |\n");
             printf("\t|---------------------------------|\n");
             printf("\t|     9.    Save                  |\n");
	     printf("\t|---------------------------------|\n");
             printf("\t|     10.   Exit                  |\n");
             printf("\t|---------------------------------|\n");
              
	    switch (readInt("Enter Your Choice: ", 1, 10)) { case 1:  addBook();    break;
            case 2:  updateBook(); break;
            case 3:  removeBook(); break;
            case 4:  searchBook(); break;
            case 5:  viewBooks();  break;
            case 6:  issueBook();  break;
            case 7:  returnBook(); break;
            case 8:  listIssued(); break;
            case 9:  saveData();   break;
            case 10: saveData();   return 0;
        }
    }
}
