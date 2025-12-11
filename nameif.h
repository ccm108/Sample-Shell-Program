#ifndef NAMEIF_H
#define NAMEIF_H

typedef void (*nameif_process_f)(char *);

typedef struct {
    nameif_process_f process;
} nameif_t;

/* Bind a module (shared library) */
nameif_t *nameif_bind(const char *module, char *errmsg);

#endif /* NAMEIF_H */
