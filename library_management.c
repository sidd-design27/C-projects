/*
 * Library Management System
 * Beginner-friendly C project using structures and file handling.
 * Data is saved in books.dat in the same folder as the executable.
 *
 * Compile: gcc library_management.c -o library
 * Run:     ./library        (Windows: library.exe)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "books.dat"
#define TITLE_LEN 100
#define AUTHOR_LEN 80

typedef struct {
    int id;
    char title[TITLE_LEN];
    char author[AUTHOR_LEN];
    int totalCopies;
    int availableCopies;
} Book;

void addBook(void);
void listBooks(void);
void searchBook(void);
void issueBook(void);
void returnBook(void);
void clearInput(void);

int main(void) {
    int choice;

    do {
        printf("\n========== LIBRARY MANAGEMENT SYSTEM ==========\n");
        printf("1. Add a book\n");
        printf("2. View all books\n");
        printf("3. Search for a book\n");
        printf("4. Issue a book\n");
        printf("5. Return a book\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Please enter a valid number.\n");
            clearInput();
            continue;
        }
        clearInput();

        switch (choice) {
            case 1: addBook(); break;
            case 2: listBooks(); break;
            case 3: searchBook(); break;
            case 4: issueBook(); break;
            case 5: returnBook(); break;
            case 0: printf("Exiting library system. Goodbye!\n"); break;
            default: printf("Invalid choice. Try again.\n");
        }
    } while (choice != 0);

    return 0;
}

void clearInput(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* discard extra input */
    }
}

void addBook(void) {
    Book book;
    FILE *file = fopen(FILE_NAME, "ab");
    if (file == NULL) {
        perror("Could not open book file");
        return;
    }

    printf("Enter book ID (positive number): ");
    if (scanf("%d", &book.id) != 1 || book.id <= 0) {
        printf("Invalid ID.\n");
        clearInput();
        fclose(file);
        return;
    }
    clearInput();

    /* Check that the ID is not already in use. */
    FILE *readFile = fopen(FILE_NAME, "rb");
    Book existing;
    if (readFile != NULL) {
        while (fread(&existing, sizeof(Book), 1, readFile) == 1) {
            if (existing.id == book.id) {
                printf("A book with that ID already exists.\n");
                fclose(readFile);
                fclose(file);
                return;
            }
        }
        fclose(readFile);
    }

    printf("Enter book title: ");
    if (fgets(book.title, sizeof(book.title), stdin) == NULL) {
        fclose(file);
        return;
    }
    book.title[strcspn(book.title, "\n")] = '\0';

    printf("Enter author: ");
    if (fgets(book.author, sizeof(book.author), stdin) == NULL) {
        fclose(file);
        return;
    }
    book.author[strcspn(book.author, "\n")] = '\0';

    printf("Enter total number of copies: ");
    if (scanf("%d", &book.totalCopies) != 1 || book.totalCopies <= 0) {
        printf("Number of copies must be positive.\n");
        clearInput();
        fclose(file);
        return;
    }
    clearInput();

    book.availableCopies = book.totalCopies;
    if (fwrite(&book, sizeof(Book), 1, file) != 1) {
        printf("Could not save the book.\n");
    } else {
        printf("Book added successfully.\n");
    }
    fclose(file);
}

void listBooks(void) {
    FILE *file = fopen(FILE_NAME, "rb");
    Book book;
    int found = 0;

    if (file == NULL) {
        printf("No books have been added yet.\n");
        return;
    }

    printf("\n%-8s %-30s %-22s %-10s %-10s\n",
           "ID", "TITLE", "AUTHOR", "TOTAL", "AVAILABLE");
    printf("--------------------------------------------------------------------------------\n");

    while (fread(&book, sizeof(Book), 1, file) == 1) {
        printf("%-8d %-30.30s %-22.22s %-10d %-10d\n",
               book.id, book.title, book.author,
               book.totalCopies, book.availableCopies);
        found = 1;
    }

    if (!found) printf("No books found.\n");
    fclose(file);
}

void searchBook(void) {
    int id, found = 0;
    Book book;
    FILE *file = fopen(FILE_NAME, "rb");

    if (file == NULL) {
        printf("No books are stored yet.\n");
        return;
    }

    printf("Enter book ID to search: ");
    if (scanf("%d", &id) != 1) {
        printf("Invalid ID.\n");
        clearInput();
        fclose(file);
        return;
    }
    clearInput();

    while (fread(&book, sizeof(Book), 1, file) == 1) {
        if (book.id == id) {
            printf("\nBook found:\nID: %d\nTitle: %s\nAuthor: %s\n"
                   "Total copies: %d\nAvailable copies: %d\n",
                   book.id, book.title, book.author,
                   book.totalCopies, book.availableCopies);
            found = 1;
            break;
        }
    }

    if (!found) printf("No book found with ID %d.\n", id);
    fclose(file);
}

static int updateAvailability(int id, int issuing) {
    FILE *file = fopen(FILE_NAME, "rb+");
    Book book;

    if (file == NULL) {
        printf("No books are stored yet.\n");
        return 0;
    }

    while (fread(&book, sizeof(Book), 1, file) == 1) {
        if (book.id == id) {
            if (issuing && book.availableCopies == 0) {
                printf("No copies are currently available.\n");
                fclose(file);
                return 0;
            }
            if (!issuing && book.availableCopies == book.totalCopies) {
                printf("All copies are already marked as available.\n");
                fclose(file);
                return 0;
            }

            book.availableCopies += issuing ? -1 : 1;
            if (fseek(file, -(long)sizeof(Book), SEEK_CUR) != 0 ||
                fwrite(&book, sizeof(Book), 1, file) != 1) {
                printf("Could not update the book record.\n");
                fclose(file);
                return 0;
            }

            printf(issuing ? "Book issued successfully.\n" :
                             "Book returned successfully.\n");
            fclose(file);
            return 1;
        }
    }

    printf("Book ID not found.\n");
    fclose(file);
    return 0;
}

void issueBook(void) {
    int id;
    printf("Enter book ID to issue: ");
    if (scanf("%d", &id) != 1) {
        printf("Invalid ID.\n");
        clearInput();
        return;
    }
    clearInput();
    updateAvailability(id, 1);
}

void returnBook(void) {
    int id;
    printf("Enter book ID to return: ");
    if (scanf("%d", &id) != 1) {
        printf("Invalid ID.\n");
        clearInput();
        return;
    }
    clearInput();
    updateAvailability(id, 0);
}
