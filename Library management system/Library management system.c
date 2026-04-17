#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<windows.h>
#include<ctype.h>

typedef struct {
    int id;
    char title[30];
    char author[30];
    int count;
}Book;

void addBook(Book* books, int n) {
    for (int i = 0; i < n; i++) {
        printf("Enter Book %d Title, Author Name, Book id, And amount of copies\n", i + 1);
        getchar();
        gets_s((books + i)->title, 30);
        (books + i)->title[0] = toupper((books + i)->title[0]);
        gets_s((books + i)->author, 30);
        scanf_s("%d %d", &(books + i)->id, &(books + i)->count);


    }
}
void displayBooks(Book* books, int n) {
    printf("%17cid%5ctitle%30cauthor%29ccount", ' ', ' ', ' ', ' ');
    for (int i = 0; i < n; i++) {

        printf("\nBook %2d:\t", i + 1);
        printf("%2d\t", (books + i)->id);
        printf("%-35s", (books + i)->title);
        printf("%-35s", (books + i)->author);
        printf("%d\n", (books + i)->count);
    }
    printf("\n\n");
}
int search(Book* books, char* key, int high, int low) {
    int x;
    key[0] = toupper((key[0]));
    if (low > high)
        return -1;
    int mid = (high + low) / 2;
    x = strcmp((books + mid)->title, key);
    if (x == 0) {
        return mid;
    }
    else if (x > 0) {
        return search(books, key, mid - 1, low);
    }
    else
        return search(books, key, high, mid + 1);

}
void borrow(Book* books, int index) {
    if ((books + index)->count == 0)
        printf("Book isn't avaliable\n");
    else {
        (books + index)->count--;
        printf("Borrow is done \nremaining amount of the book: %d\n", (books + index)->count);

    }
}
void ReturnBook(Book* books, int index) {
    (books + index)->count++;
    printf("Return is done \nAvaliable amount of the book: %d\n", (books + index)->count);
}
void sort(Book* books, int x) {
    Book temp;
    for (int i = 0; i < x - 1; i++) {
        for (int j = 0; j < x - 1 - i; j++) {
            int s = strcmp((books + j)->title, (books + j + 1)->title);
            if (s > 0) {
                temp = *(books + j);
                *(books + j) = *(books + j + 1);
                *(books + j + 1) = temp;
            }
        }
    }
}



int main() {
    Book* books, * temp;
    int x, ch, s;  // x for no of books, ch for choice, s for answer of the search
    char k[50];
    printf("Welcome to the Library\n");
    printf("enter number of books\n");
    scanf_s("%d", &x);
    while (x == 0) {
        printf("Enter no. of books again\n");
        scanf_s("%d", &x);
    }
    books = (Book*)malloc(x * sizeof(Book));
    addBook(books, x);
    printf("Choose a service: \n1-Add a Book\n2-Sort Books Alphabetically\n3-Print Books\n4-Search for a book (by the Book's title)\n5-Borrow a book\n6-Return a book\n7-Exit\n");
    scanf_s("%d", &ch);
    getchar();
    while (ch != 7) {
        if (ch == 1) {  //Add a book
            temp = (Book*)realloc(books, (x + 1) * sizeof(Book));
            if (temp == 0)
                printf("Couldn't add a book");
            else
            {
                books = temp;

                printf("Enter Book %d Title, Author Name, Book id, And amount of Copies\n", x + 1);

                gets_s((books + x)->title, 30);
                (books + x)->title[0] = toupper((books + x)->title[0]);
                gets_s((books + x)->author, 30);
                scanf_s("%d %d", &(books + x)->id, &(books + x)->count);
                getchar();
                x++;
            }

        }
        else if (ch == 2) {  //sort
            sort(books, x);
            printf("Sorted Succefully\n");
        }
        else if (ch == 3) {  //print books
            displayBooks(books, x);
        }
        else if (ch == 4) {  // search for a book
            sort(books, x);
            printf("Enter the book's title (take care of punctuation)\n");

            gets_s(k, 30);

            s = search(books, k, x - 1, 0);
            if (s == -1)
                printf("Not Found\n");
            else
                printf("Found %s at shelf %d\n", k, s);
        }
        else if (ch == 5) {  //borrow a book
            printf("Enter the book's title (take care of punctuation)\n");
            gets_s(k, 30);
            s = search(books, k, x - 1, 0);
            if (s == -1)
                printf("This book isn't found\n");
            else {
                borrow(books, s);
            }


        }
        else if (ch == 6) {  //return a book
            printf("Enter the book's title (take care of punctuation)\n");
            gets_s(k, 30);

            s = search(books, k, x - 1, 0);
            if (s == -1)
                printf("This book isn't found\n");
            else {
                ReturnBook(books, s);
            }
        }

        Sleep(2000);
        printf("Choose a service: \n1-Add a Book\n2-Sort Books\n3-Print Books\n4-Search for a book (by the Book's title)\n5-Borrow a book\n6-Return a book\n7-Exit\n");
        scanf_s("%d", &ch);
        getchar();
    }

    return 0;
}