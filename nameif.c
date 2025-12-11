#include "nameif.h"
#include <dlfcn.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

nameif_t *nameif_bind(const char *module, char *errmsg) {
    void *handle = dlopen(module, RTLD_NOW);
    if (!handle) {
        snprintf(errmsg, 256, "%s", dlerror());
        return NULL;
    }

    nameif_t *iface = malloc(sizeof(nameif_t));
    if (!iface) {
        snprintf(errmsg, 256, "malloc failed");
        dlclose(handle);
        return NULL;
    }

    iface->process = (nameif_process_f)dlsym(handle, "process");
    if (!iface->process) {
        snprintf(errmsg, 256, "%s", dlerror());
        free(iface);
        dlclose(handle);
        return NULL;
    }

    return iface;
}
