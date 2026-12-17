#ifndef AUTHOR_H
#define AUTHOR_H

typedef struct author
{
    int writer_id;
    char surname[50];
    char name[50];
} author;

typedef struct authors
{
    author *author_arr;
    int size;
} authors_a;

void add_author(authors_a *au);
void print_author(author a);
int search_author_id(authors_a *au, int writer_id);
int search_author_surname(authors_a *au, char *surname);
int delete_author(authors_a *au, int writer_id);
void sort_authors(authors_a *au);

#endif
