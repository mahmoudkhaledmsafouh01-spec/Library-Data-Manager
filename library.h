#ifndef LIBRARY_H
#define LIBRARY_H

#include <stdbool.h>
#include <stddef.h>

/* ============================================================
   DATA STRUCTURES
============================================================ */

typedef struct {
    char title[100];
    char author[100];
    int pages;
    char category[50];
    bool read;
} Book;

typedef struct {
    Book *books;
    size_t size;
    size_t capacity;
} Library;

/* ============================================================
   LIFECYCLE
============================================================ */

void library_init(Library *lib);
void library_free(Library *lib);

/* ============================================================
   CRUD OPERATIONS
============================================================ */

/* CREATE */
bool library_add_book(Library *lib, Book book);

/* READ */
Book *library_get_book(Library *lib, size_t index);
size_t library_find_by_title(const Library *lib, const char *title);

/* UPDATE */
bool library_update_book(Library *lib, size_t index, Book updated);
bool library_set_read(Library *lib, size_t index, bool read);

/* DELETE */
bool library_remove_book(Library *lib, size_t index);

/* ============================================================
   STATISTICS
============================================================ */

size_t library_total(const Library *lib);
size_t library_read_count(const Library *lib);
double library_progress(const Library *lib);

#endif
