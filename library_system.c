#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Book {
    int id;
    char title[50];
    char author[50];
    char shelf[10];
};

void addBook() {
    struct Book b;
    FILE *fp = fopen("books.txt", "a");
    if (!fp) { printf("File error!\n"); return; }

    printf("\033[1;32mEnter Book ID: \033[0m");
    scanf("%d", &b.id);
    printf("Enter Title: ");
    scanf(" %[^\n]", b.title);
    printf("Enter Author: ");
    scanf(" %[^\n]", b.author);
    printf("Enter Shelf Number: ");
    scanf(" %[^\n]", b.shelf);

    fprintf(fp, "%d;%s;%s;%s\n", b.id, b.title, b.author, b.shelf);
    fclose(fp);

    printf("\033[1;34mBook added successfully!\033[0m\n");
}

void displayBooks() {
    struct Book b;
    FILE *fp = fopen("books.txt", "r");
    if (!fp) { printf("No records found.\n"); return; }

    printf("\033[1;33m\n--- BOOK LIST ---\033[0m\n");
    while (fscanf(fp, "%d;%[^;];%[^;];%[^\n]\n", &b.id, b.title, b.author, b.shelf) != EOF) {
        printf("ID:%d | Title:%s | Author:%s | Shelf:%s\n", b.id, b.title, b.author, b.shelf);
    }
    fclose(fp);
}

int main() {
    int choice;
    do {
        printf("\033[1;36m\n===== MINI LIBRARY SYSTEM =====\033[0m\n");
        printf("1. Add Book\n2. Display Books\n0. Exit\nChoice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: addBook(); break;
            case 2: displayBooks(); break;
            case 0: printf("Exiting...\n"); break;
            default: printf("Invalid choice!\n");
        }
    } while(choice != 0);

    return 0;
}
