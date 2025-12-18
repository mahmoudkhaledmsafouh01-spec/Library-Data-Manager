#include <stdio.h>
#include "library.h"

int main(void) {
    Library lib;
    library_init(&lib);

    /* CREATE */
    Book b1 = {"Clean Code", "Robert Martin", 464, "Programming", false};
    Book b2 = {"1984", "George Orwell", 328, "Dystopia", true};

    library_add_book(&lib, b1);
    library_add_book(&lib, b2);

    /* READ */
    printf("Total books: %zu\n", library_total(&lib));

    Book *first = library_get_book(&lib, 0);
    if (first) {
        printf("First book: %s (%s)\n",
               first->title,
               first->read ? "read" : "unread");
    }

    /* UPDATE */
    size_t idx = library_find_by_title(&lib, "Clean Code");
    if (idx != (size_t)-1) {
        library_set_read(&lib, idx, true);
    }

    /* DELETE */
    library_remove_book(&lib, 1);

    /* STATS */
    printf("Read books: %zu\n", library_read_count(&lib));
    printf("Progress: %.2f%%\n", library_progress(&lib));

    /* CLEANUP */
    library_free(&lib);

    /* PAUSE FOR WINDOWS */
    printf("\nPress ENTER to exit...");
    getchar();

    return 0;
}
