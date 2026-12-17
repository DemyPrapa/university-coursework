#ifndef WRITES_H
#define WRITES_H

// connects a book with its author
typedef struct writes
{
    char title[50];
    int writer_id;
} writes;

typedef struct writess
{
    writes *writes_arr;
    int size;
} writes_a;

void add_writes(writes_a *wr, char *title, int writer_id);
void delete_writes(writes_a *wr, char *title);

#endif
