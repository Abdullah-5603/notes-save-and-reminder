#include "service.h"
#include <windows.h>
#include <stdio.h>
#include "reminder.h"

#define SERVICE_NAME "NotesReminderService"

SERVICE_STATUS ServiceStatus;
SERVICE_STATUS_HANDLE hStatus;
volatile int stopRequested = 0;

void ServiceMain(int argc, char **argv);
void ServiceCtrlHandler(DWORD request);

void RunService() {
    SERVICE_TABLE_ENTRY ServiceTable[] = {
        { SERVICE_NAME, (LPSERVICE_MAIN_FUNCTION)ServiceMain },
        { NULL, NULL }
    };
    StartServiceCtrlDispatcher(ServiceTable);
}

void ServiceMain(int argc, char **argv) {
    hStatus = RegisterServiceCtrlHandler(SERVICE_NAME, ServiceCtrlHandler);

    ServiceStatus.dwServiceType = SERVICE_WIN32;
    ServiceStatus.dwControlsAccepted = SERVICE_ACCEPT_STOP;
    ServiceStatus.dwCurrentState = SERVICE_RUNNING;
    SetServiceStatus(hStatus, &ServiceStatus);

    start_reminder_loop(&stopRequested); // pass pointer to stop flag

    // when loop ends
    ServiceStatus.dwCurrentState = SERVICE_STOPPED;
    SetServiceStatus(hStatus, &ServiceStatus);
}

void ServiceCtrlHandler(DWORD request) {
    switch (request) {
        case SERVICE_CONTROL_STOP:
            stopRequested = 1;  // signal loop to stop
            ServiceStatus.dwCurrentState = SERVICE_STOP_PENDING;
            SetServiceStatus(hStatus, &ServiceStatus);
            break;
        default:
            break;
    }
}

void InstallService() {
    char cmd[512];
    sprintf(cmd,
        "sc create %s binPath= \"%s\" start= auto",
        SERVICE_NAME,
        "D:\\Work\\practice\\notes-save-and-reminder\\build\\notesd.exe");
    system(cmd);
    printf("Service installed.\n");
}

void UninstallService() {
    char cmd[256];
    sprintf(cmd, "sc stop %s & sc delete %s", SERVICE_NAME, SERVICE_NAME);
    system(cmd);
    printf("Service uninstalled.\n");
}
