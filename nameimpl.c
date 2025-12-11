#include <stdio.h>

/* This function must be named exactly "process" */
void process(char *name) {
    printf("[PLUGIN] Name processed: %s\n", name);

    // Convert to uppercase
    for (int i = 0; name[i]; i++) {
        if (name[i] >= 'a' && name[i] <= 'z')
            name[i] -= 32;
    }

    printf("[PLUGIN] Uppercase name: %s\n", name);
}