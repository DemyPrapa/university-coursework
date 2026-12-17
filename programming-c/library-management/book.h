#ifndef BOOK_H
#define BOOK_H

typedef struct book
{
    char title[50];
    int year;
    float price;
} book;

typedef struct books
{
    book *book_arr;
    int size;
} books_a;

void add_book(books_a *bo, char *title);
void print_book(book b);
int search_book(books_a *bo, char *title);
int delete_book(books_a *bo, char *title);
void sort_books(books_a *bo);

#endif
