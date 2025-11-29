#include "service.h"
#include "reminder.h"
#include <stdio.h>
#include <string.h>

int main(int argc, char **argv) {
    volatile int stopFlag = 0;  // stop flag for the reminder loop

    if (argc > 1) {
        if (strcmp(argv[1], "install") == 0) {
            InstallService();
            return 0;
        }
        if (strcmp(argv[1], "uninstall") == 0) {
            UninstallService();
            return 0;
        }
        if (strcmp(argv[1], "console") == 0) {
            printf("Running in console mode...\n");
            start_reminder_loop(&stopFlag);  // pass the stop flag
            return 0;
        }
    }

    RunService();
    return 0;
}
