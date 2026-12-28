#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

struct Book {
    int id;
    char title[50];
    char author[50];
    char category[30];
    int total;
    int available;
};

struct Book books[MAX];
int count = 0;

/* Read one line of text */
void readText(char text[], int size)
{
    int c;

    if (fgets(text, size, stdin) == NULL) {
        exit(0);
    }
    if (strchr(text, '\n') != NULL) {
        text[strcspn(text, "\n")] = '\0';
    } else {
        while ((c = getchar()) != '\n' && c != EOF) {
            /* skip the rest of a long line */
        }
    }
}

/* Read one number (gives -1 if it is not a number) */
int readNumber(void)
{
    char text[20];
    int n;

    readText(text, sizeof(text));
    if (sscanf(text, "%d", &n) != 1) {
        return -1;
    }
    return n;
}

/* Return the position of a book, or -1 if not found */
int findBook(int id)
{
    int i;

    for (i = 0; i < count; i++) {
        if (books[i].id == id) {
            return i;
        }
    }
    return -1;
}

void showBook(int i)
{
    printf("ID: %d | %s | %s | %s | Available: %d/%d\n",
           books[i].id, books[i].title, books[i].author,
           books[i].category, books[i].available, books[i].total);
}

void showAll(void)
{
    int i;

    if (count == 0) {
        printf("No books yet.\n");
    }
    for (i = 0; i < count; i++) {
        showBook(i);
    }
}

void addBook(void)
{
    struct Book b;

    if (count == MAX) {
        printf("Library is full.\n");
        return;
    }

    printf("Book ID: ");
    b.id = readNumber();
    if (b.id <= 0 || findBook(b.id) != -1) {
        printf("Invalid or repeated ID.\n");
        return;
    }

    printf("Title: ");
    readText(b.title, sizeof(b.title));
    printf("Author: ");
    readText(b.author, sizeof(b.author));
    printf("Category: ");
    readText(b.category, sizeof(b.category));

    printf("Total copies: ");
    b.total = readNumber();
    if (b.total <= 0) {
        printf("Copies must be more than 0.\n");
        return;
    }
    b.available = b.total;

    books[count] = b;
    count++;
    printf("Book added.\n");
}

void searchById(void)
{
    int i;

    printf("Book ID: ");
    i = findBook(readNumber());

    if (i == -1) {
        printf("Book not found.\n");
    } else {
        showBook(i);
    }
}

/* choice 2 searches titles, choice 3 searches authors */
void searchByText(int choice)
{
    char key[50];
    int i;
    int found = 0;

    printf("Enter text to search: ");
    readText(key, sizeof(key));

    for (i = 0; i < count; i++) {
        if ((choice == 2 && strstr(books[i].title, key) != NULL) ||
            (choice == 3 && strstr(books[i].author, key) != NULL)) {
            showBook(i);
            found = 1;
        }
    }
    if (found == 0) {
        printf("Book not found.\n");
    }
}

void issueBook(void)
{
    int i;

    printf("Book ID: ");
    i = findBook(readNumber());

    if (i == -1) {
        printf("Book not found.\n");
    } else if (books[i].available == 0) {
        printf("No copies available.\n");
    } else {
        books[i].available--;
        printf("Book issued.\n");
    }
}

void returnBook(void)
{
    int i;

    printf("Book ID: ");
    i = findBook(readNumber());

    if (i == -1) {
        printf("Book not found.\n");
    } else if (books[i].available == books[i].total) {
        printf("All copies are already here.\n");
    } else {
        books[i].available++;
        printf("Book returned.\n");
    }
}

/* Bubble sort: choice 7 = by title, choice 8 = by availability */
void sortBooks(int choice)
{
    int i, j;
    struct Book temp;

    for (i = 0; i < count - 1; i++) {
        for (j = 0; j < count - 1 - i; j++) {
            if ((choice == 7 && strcmp(books[j].title, books[j + 1].title) > 0) ||
                (choice == 8 && books[j].available < books[j + 1].available)) {
                temp = books[j];
                books[j] = books[j + 1];
                books[j + 1] = temp;
            }
        }
    }
    showAll();
}

int main(void)
{
    int choice;

    do {
        printf("\n1.Add  2.Search title  3.Search author  4.Search ID\n");
        printf("5.Issue  6.Return  7.Sort by title  8.Sort by availability\n");
        printf("9.Show all  0.Exit\n");
        printf("Choice: ");
        choice = readNumber();

        switch (choice) {
        case 1: addBook(); break;
        case 2:
        case 3: searchByText(choice); break;
        case 4: searchById(); break;
        case 5: issueBook(); break;
        case 6: returnBook(); break;
        case 7:
        case 8: sortBooks(choice); break;
        case 9: showAll(); break;
        case 0: printf("Goodbye.\n"); break;
        default: printf("Wrong choice.\n");
        }
    } while (choice != 0);

    return 0;
}
