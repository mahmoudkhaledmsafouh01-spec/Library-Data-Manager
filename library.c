#include "library.h"
#include <stdlib.h>
#include <string.h>

#define INITIAL_CAPACITY 4

/* ============================================================
   INTERNAL HELPERS
============================================================ */

static bool library_resize(Library *lib, size_t new_capacity) {
    Book *tmp = realloc(lib->books, new_capacity * sizeof(Book));
    if (!tmp) return false;
    lib->books = tmp;
    lib->capacity = new_capacity;
    return true;
}

/* ============================================================
   LIFECYCLE
============================================================ */

void library_init(Library *lib) {
    lib->size = 0;
    lib->capacity = INITIAL_CAPACITY;
    lib->books = malloc(lib->capacity * sizeof(Book));
}

void library_free(Library *lib) {
    free(lib->books);
    lib->books = NULL;
    lib->size = 0;
    lib->capacity = 0;
}

/* ============================================================
   CREATE
============================================================ */

bool library_add_book(Library *lib, Book book) {
    if (lib->size >= lib->capacity) {
        if (!library_resize(lib, lib->capacity * 2)) {
            return false;
        }
    }
    lib->books[lib->size++] = book;
    return true;
}

/* ============================================================
   READ
============================================================ */

Book *library_get_book(Library *lib, size_t index) {
    if (index >= lib->size) return NULL;
    return &lib->books[index];
}

size_t library_find_by_title(const Library *lib, const char *title) {
    for (size_t i = 0; i < lib->size; i++) {
        if (strcmp(lib->books[i].title, title) == 0) {
            return i;
        }
    }
    return (size_t)-1;
}

/* ============================================================
   UPDATE
============================================================ */

bool library_update_book(Library *lib, size_t index, Book updated) {
    if (index >= lib->size) return false;
    lib->books[index] = updated;
    return true;
}

bool library_set_read(Library *lib, size_t index, bool read) {
    if (index >= lib->size) return false;
    lib->books[index].read = read;
    return true;
}

/* ============================================================
   DELETE
============================================================ */

bool library_remove_book(Library *lib, size_t index) {
    if (index >= lib->size) return false;

    for (size_t i = index; i < lib->size - 1; i++) {
        lib->books[i] = lib->books[i + 1];
    }
    lib->size--;
    return true;
}

/* ============================================================
   STATISTICS
============================================================ */

size_t library_total(const Library *lib) {
    return lib->size;
}

size_t library_read_count(const Library *lib) {
    size_t count = 0;
    for (size_t i = 0; i < lib->size; i++) {
        if (lib->books[i].read) count++;
    }
    return count;
}

double library_progress(const Library *lib) {
    if (lib->size == 0) return 0.0;
    return (double)library_read_count(lib) * 100.0 / lib->size;
}
