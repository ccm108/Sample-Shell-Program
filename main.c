#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>     // fork, exec, pipe
#include <sys/types.h>
#include <sys/wait.h>   // wait
#include "nameif.h"

int main() {
    int choice;
    char name[100];
    nameif_t *iface = NULL;
    char errmsg[256];

    while (1) {
        printf("\n===== MINI SHELL MENU =====\n");
        printf("1. Enter Name\n");
        printf("2. Run ls\n");
        printf("3. Run mkdir\n");
        printf("4. Load TEFEL Module\n");
        printf("5. Call TEFEL Module\n");
        printf("6. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        getchar(); // consume newline

        if (choice == 1) {
            printf("Enter your name: ");
            fgets(name, sizeof(name), stdin);
            name[strcspn(name, "\n")] = '\0'; // remove newline

        } else if (choice == 2) {
            pid_t pid = fork();
            if (pid == 0) {
                char *args[] = {"ls", NULL};
                execvp(args[0], args);
                perror("exec");
                exit(1);
            } else {
                wait(NULL);
            }

        } else if (choice == 3) {
            char dirname[100];
            printf("Enter directory name: ");
            fgets(dirname, sizeof(dirname), stdin);
            dirname[strcspn(dirname, "\n")] = '\0';

            pid_t pid = fork();
            if (pid == 0) {
                char *args[] = {"mkdir", dirname, NULL};
                execvp(args[0], args);
                perror("exec");
                exit(1);
            } else {
                wait(NULL);
            }

        } else if (choice == 4) {
            iface = nameif_bind("./libnameimpl.dylib", errmsg);
            if (iface == NULL) {
                printf("Failed to load module: %s\n", errmsg);
            } else {
                printf("Module loaded successfully.\n");
            }

        } else if (choice == 5) {
            if (!iface) {
                printf("Module not loaded yet.\n");
            } else {
                printf("Enter a name for the module to process: ");
                fgets(name, sizeof(name), stdin);
                name[strcspn(name, "\n")] = '\0';
                iface->process(name);
            }

        } else if (choice == 6) {
            printf("Exiting shell...\n");
            break;
        } else {
            printf("Invalid choice. Try again.\n");
        }
    }

    return 0;
}