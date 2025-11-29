#ifndef DATABASE_H
#define DATABASE_H

int init_database();
int add_note(const char *note, const char *reminder_time);
char** get_due_reminders(int *count);
void free_notes(char **notes, int count);

#endif
