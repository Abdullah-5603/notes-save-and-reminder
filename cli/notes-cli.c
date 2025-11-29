#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../src/database.h"

int main(int argc, char **argv) {
    if (argc != 3) {
        printf("Usage: notes-cli \"note text\" \"YYYY-MM-DD HH:MM\"\n");
        return 1;
    }

    const char *note = argv[1];
    const char *time = argv[2];

    if (!init_database()) {
        printf("Failed to open database.\n");
        return 1;
    }

    if (add_note(note, time)) {
        printf("Note added successfully.\n");
    } else {
        printf("Failed to add note.\n");
    }

    return 0;
}
