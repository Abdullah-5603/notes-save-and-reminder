#include <stdio.h>
#include <windows.h>
#include <time.h>
#include "database.h"

void start_reminder_loop(volatile int *stopFlag) {
    printf("Starting reminder loop...\n");
    while (!*stopFlag) {
        // Show current system time
        time_t now = time(NULL);
        struct tm *tm_now = localtime(&now);
        printf("Checking reminders at %04d-%02d-%02d %02d:%02d:%02d\n",
               tm_now->tm_year + 1900, tm_now->tm_mon + 1, tm_now->tm_mday,
               tm_now->tm_hour, tm_now->tm_min, tm_now->tm_sec);

        int count = 0;
        char **due = get_due_reminders(&count);
        printf("Found %d due reminders\n", count);

        for (int i = 0; i < count; i++) {
            printf("[REMINDER] %s\n", due[i]); // Console output
            MessageBoxA(NULL, due[i], "Reminder", MB_OK); // Optional popup
        }

        free_notes(due, count);

        Sleep(5000); // check every 5 seconds
    }
}
