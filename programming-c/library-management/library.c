#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "author.h"
#include "book.h"
#include "writes.h"

#define FILENAME "library.txt"

int menu();
int read_int(char *message);
void read_text(char *message, char *text);
void save_to_file(authors_a *au, books_a *bo, writes_a *wr);
void load_from_file(authors_a *au, books_a *bo, writes_a *wr);

int main()
{
    authors_a au = {NULL, 0};
    books_a bo = {NULL, 0};
    writes_a wr = {NULL, 0};
    char text[50];
    int choice, pos, id, i;

    load_from_file(&au, &bo, &wr);

    choice = menu();
    while (choice != 7) {
        if (choice == 1) {
            add_author(&au);
        }
        else if (choice == 2) {
            id = read_int("Writer id of this book: ");
            if (search_author_id(&au, id) == -1) {
                printf("Author not found. Add the author first.\n");
            }
            else {
                read_text("Title: ", text);
                if (search_book(&bo, text) != -1) {
                    printf("This book already exists.\n");
                }
                else {
                    add_book(&bo, text);
                    add_writes(&wr, text, id);
                }
            }
        }
        else if (choice == 3) {
            read_text("Surname: ", text);
            pos = search_author_surname(&au, text);
            if (pos == -1) {
                printf("Surname not found.\n");
            }
            // authors with the same surname are next to each other
            while (pos != -1 && pos < au.size && strcmp(au.author_arr[pos].surname, text) == 0) {
                print_author(au.author_arr[pos]);
                for (i = 0; i < wr.size; i++) {
                    if (wr.writes_arr[i].writer_id == au.author_arr[pos].writer_id) {
                        printf("  Book: %s\n", wr.writes_arr[i].title);
                    }
                }
                pos++;
            }
        }
        else if (choice == 4) {
            read_text("Title: ", text);
            pos = search_book(&bo, text);
            if (pos == -1) {
                printf("Title not found.\n");
            }
            else {
                print_book(bo.book_arr[pos]);
                for (i = 0; i < wr.size; i++) {
                    if (strcmp(wr.writes_arr[i].title, text) == 0) {
                        print_author(au.author_arr[search_author_id(&au, wr.writes_arr[i].writer_id)]);
                    }
                }
            }
        }
        else if (choice == 5) {
            id = read_int("Writer id: ");
            for (i = 0; i < wr.size; i++) {
                if (wr.writes_arr[i].writer_id == id) break;
            }
            if (i < wr.size) {
                printf("This author has books. Delete the books first.\n");
            }
            else if (!delete_author(&au, id)) {
                printf("Author not found.\n");
            }
        }
        else if (choice == 6) {
            read_text("Title: ", text);
            if (delete_book(&bo, text)) {
                delete_writes(&wr, text);
            }
            else {
                printf("Book not found.\n");
            }
        }
        else {
            printf("Choose a number from 1 to 7.\n");
        }
        choice = menu();
    }

    save_to_file(&au, &bo, &wr);
    free(au.author_arr);
    free(bo.book_arr);
    free(wr.writes_arr);
    return 0;
}

int menu()
{
    printf("\nMenu:\n");
    printf("1. Insert new writer record\n");
    printf("2. Insert new book record\n");
    printf("3. Search a writer record\n");
    printf("4. Search a book record\n");
    printf("5. Delete a writer record\n");
    printf("6. Delete a book record\n");
    printf("7. Save and exit\n");
    return read_int("Choice: ");
}

// reads one line, up to 49 characters
void read_text(char *message, char *text)
{
    char line[200];

    printf("%s", message);
    if (fgets(line, sizeof(line), stdin) == NULL) {
        exit(1);
    }
    line[strcspn(line, "\r\n")] = '\0';
    line[49] = '\0';
    strcpy(text, line);
}

int read_int(char *message)
{
    char text[50];

    read_text(message, text);
    return atoi(text);
}

/* ---------- authors ---------- */

void add_author(authors_a *au)
{
    author a;
    int i;

    // the new id is the biggest id + 1
    a.writer_id = 1;
    for (i = 0; i < au->size; i++) {
        if (au->author_arr[i].writer_id >= a.writer_id) {
            a.writer_id = au->author_arr[i].writer_id + 1;
        }
    }

    printf("Writer id: %d\n", a.writer_id);
    read_text("Surname: ", a.surname);
    read_text("Name: ", a.name);

    au->author_arr = realloc(au->author_arr, (au->size + 1) * sizeof(author));
    au->author_arr[au->size] = a;
    au->size++;
    sort_authors(au);
}

void print_author(author a)
{
    printf("%d %s %s\n", a.writer_id, a.surname, a.name);
}

int search_author_id(authors_a *au, int writer_id)
{
    int i;

    for (i = 0; i < au->size; i++) {
        if (au->author_arr[i].writer_id == writer_id) {
            return i;
        }
    }
    return -1;
}

// binary search, returns the first author with this surname
int search_author_surname(authors_a *au, char *surname)
{
    int l = 0, r = au->size - 1, mid, cmp, pos = -1;

    while (l <= r) {
        mid = (l + r) / 2;
        cmp = strcmp(au->author_arr[mid].surname, surname);
        if (cmp == 0) pos = mid;
        if (cmp >= 0) r = mid - 1;
        else l = mid + 1;
    }
    return pos;
}

int delete_author(authors_a *au, int writer_id)
{
    int i, pos = search_author_id(au, writer_id);

    if (pos == -1) return 0;
    for (i = pos; i < au->size - 1; i++) {
        au->author_arr[i] = au->author_arr[i + 1];
    }
    au->size--;
    return 1;
}

// bubble sort by surname, stops when nothing changes
void sort_authors(authors_a *au)
{
    int i = au->size - 1, j, swapped = 1;
    author temp;

    while (swapped && i >= 1) {
        swapped = 0;
        for (j = 0; j < i; j++) {
            if (strcmp(au->author_arr[j].surname, au->author_arr[j + 1].surname) > 0) {
                temp = au->author_arr[j];
                au->author_arr[j] = au->author_arr[j + 1];
                au->author_arr[j + 1] = temp;
                swapped = 1;
            }
        }
        i--;
    }
}

/* ---------- books ---------- */

void add_book(books_a *bo, char *title)
{
    book b;
    char text[50];

    strcpy(b.title, title);
    b.year = read_int("Year: ");
    read_text("Price: ", text);
    b.price = atof(text);

    bo->book_arr = realloc(bo->book_arr, (bo->size + 1) * sizeof(book));
    bo->book_arr[bo->size] = b;
    bo->size++;
    sort_books(bo);
}

void print_book(book b)
{
    printf("%s (%d), %.2f euro\n", b.title, b.year, b.price);
}

// binary search by title
int search_book(books_a *bo, char *title)
{
    int l = 0, r = bo->size - 1, mid, cmp;

    while (l <= r) {
        mid = (l + r) / 2;
        cmp = strcmp(bo->book_arr[mid].title, title);
        if (cmp == 0) return mid;
        if (cmp > 0) r = mid - 1;
        else l = mid + 1;
    }
    return -1;
}

int delete_book(books_a *bo, char *title)
{
    int i, pos = search_book(bo, title);

    if (pos == -1) return 0;
    for (i = pos; i < bo->size - 1; i++) {
        bo->book_arr[i] = bo->book_arr[i + 1];
    }
    bo->size--;
    return 1;
}

void sort_books(books_a *bo)
{
    int i = bo->size - 1, j, swapped = 1;
    book temp;

    while (swapped && i >= 1) {
        swapped = 0;
        for (j = 0; j < i; j++) {
            if (strcmp(bo->book_arr[j].title, bo->book_arr[j + 1].title) > 0) {
                temp = bo->book_arr[j];
                bo->book_arr[j] = bo->book_arr[j + 1];
                bo->book_arr[j + 1] = temp;
                swapped = 1;
            }
        }
        i--;
    }
}

/* ---------- which author wrote which book ---------- */

void add_writes(writes_a *wr, char *title, int writer_id)
{
    wr->writes_arr = realloc(wr->writes_arr, (wr->size + 1) * sizeof(writes));
    strcpy(wr->writes_arr[wr->size].title, title);
    wr->writes_arr[wr->size].writer_id = writer_id;
    wr->size++;
}

void delete_writes(writes_a *wr, char *title)
{
    int i, kept = 0;

    for (i = 0; i < wr->size; i++) {
        if (strcmp(wr->writes_arr[i].title, title) != 0) {
            wr->writes_arr[kept] = wr->writes_arr[i];
            kept++;
        }
    }
    wr->size = kept;
}

/* ---------- file ---------- */

// each part starts with the number of records, then one value per line
void save_to_file(authors_a *au, books_a *bo, writes_a *wr)
{
    int i;
    FILE *fp = fopen(FILENAME, "w");

    if (fp == NULL) {
        printf("Could not save the file.\n");
        return;
    }

    fprintf(fp, "%d\n", au->size);
    for (i = 0; i < au->size; i++) {
        fprintf(fp, "%d\n%s\n%s\n", au->author_arr[i].writer_id,
                au->author_arr[i].surname, au->author_arr[i].name);
    }
    fprintf(fp, "%d\n", bo->size);
    for (i = 0; i < bo->size; i++) {
        fprintf(fp, "%s\n%d\n%.2f\n", bo->book_arr[i].title,
                bo->book_arr[i].year, bo->book_arr[i].price);
    }
    fprintf(fp, "%d\n", wr->size);
    for (i = 0; i < wr->size; i++) {
        fprintf(fp, "%s\n%d\n", wr->writes_arr[i].title, wr->writes_arr[i].writer_id);
    }
    fclose(fp);
}

// reads one line from the file without the newline
static void read_line(FILE *fp, char *text)
{
    text[0] = '\0';
    if (fgets(text, 50, fp) != NULL) {
        if (strchr(text, '\n') == NULL) fgetc(fp);  // line of 49 characters
        text[strcspn(text, "\r\n")] = '\0';
    }
}

void load_from_file(authors_a *au, books_a *bo, writes_a *wr)
{
    char text[50];
    int i;
    FILE *fp = fopen(FILENAME, "r");

    if (fp == NULL) return;  // first run, nothing saved yet

    read_line(fp, text);
    au->size = atoi(text);
    au->author_arr = malloc((au->size + 1) * sizeof(author));
    for (i = 0; i < au->size; i++) {
        read_line(fp, text);
        au->author_arr[i].writer_id = atoi(text);
        read_line(fp, au->author_arr[i].surname);
        read_line(fp, au->author_arr[i].name);
    }

    read_line(fp, text);
    bo->size = atoi(text);
    bo->book_arr = malloc((bo->size + 1) * sizeof(book));
    for (i = 0; i < bo->size; i++) {
        read_line(fp, bo->book_arr[i].title);
        read_line(fp, text);
        bo->book_arr[i].year = atoi(text);
        read_line(fp, text);
        bo->book_arr[i].price = atof(text);
    }

    read_line(fp, text);
    wr->size = atoi(text);
    wr->writes_arr = malloc((wr->size + 1) * sizeof(writes));
    for (i = 0; i < wr->size; i++) {
        read_line(fp, wr->writes_arr[i].title);
        read_line(fp, text);
        wr->writes_arr[i].writer_id = atoi(text);
    }
    fclose(fp);
}
