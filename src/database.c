#include "database.h"
#include "sqlite3.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

sqlite3 *db;

int init_database() {
    if (sqlite3_open("build/notes.db", &db)) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        return 0;
    }
    char *err = NULL;
    const char *sql = "CREATE TABLE IF NOT EXISTS notes ("
                      "id INTEGER PRIMARY KEY AUTOINCREMENT,"
                      "note TEXT,"
                      "reminder_time DATETIME,"
                      "is_done INTEGER DEFAULT 0);";
    if (sqlite3_exec(db, sql, 0, 0, &err) != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", err);
        return 0;
    }
    return 1;
}

int add_note(const char *note, const char *reminder_time) {
    char formatted[20];
    if (strlen(reminder_time) == 16) { // "YYYY-MM-DD HH:MM"
        snprintf(formatted, sizeof(formatted), "%s:00", reminder_time); // add ":00" seconds
    } else {
        strncpy(formatted, reminder_time, sizeof(formatted));
    }

    sqlite3_stmt *stmt;
    const char *sql = "INSERT INTO notes (note, reminder_time) VALUES (?, ?);";
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, 0) != SQLITE_OK) return 0;
    sqlite3_bind_text(stmt, 1, note, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, formatted, -1, SQLITE_STATIC);
    int rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);
    return rc == SQLITE_DONE;
}

char** get_due_reminders(int *count) {
    sqlite3_stmt *stmt;
    const char *sql = "SELECT note FROM notes WHERE reminder_time <= strftime('%Y-%m-%d %H:%M:%S','now','localtime') AND is_done=0;";

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, 0) != SQLITE_OK) {
        *count = 0;
        return NULL;
    }

    char **notes = malloc(100 * sizeof(char*));
    int i = 0;
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        const unsigned char *text = sqlite3_column_text(stmt, 0);
        notes[i] = _strdup((const char*)text);
        i++;
    }
    *count = i;
    sqlite3_finalize(stmt);

    // mark as done
    sqlite3_exec(db, "UPDATE notes SET is_done=1 WHERE reminder_time <= strftime('%Y-%m-%d %H:%M:%S','now','localtime') AND is_done=0;", 0, 0, 0);
    return notes;
}

void free_notes(char **notes, int count) {
    for (int i=0; i<count; i++) free(notes[i]);
    free(notes);
}
