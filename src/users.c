#include <stdio.h>
#include <string.h>
#include "users.h"

static int next_user_id() {
    FILE *f = fopen(USER_FILE, "r");
    int id = 0;
    char line[256];
    while (f && fgets(line, sizeof(line), f)) id++;
    if (f) fclose(f);
    return id + 1;
}

int register_user(const char *n, const char *r, const char *p, User *u) {
    FILE *f = fopen(USER_FILE, "a");
    if (!f) return 0;

    int id = next_user_id();
    fprintf(f, "%d|%s|%s|%s\n", id, n, r, p);
    fclose(f);

    if (u) {
        u->id = id;
        strcpy(u->name, n);
        strcpy(u->role, r);
        strcpy(u->password, p);
    }
    return 1;
}

int login_user(const char *n, const char *r, const char *p, User *u) {
    FILE *f = fopen(USER_FILE, "r");
    char line[256], name[64], role[16], pass[64];
    int id;

    while (f && fgets(line, sizeof(line), f)) {
        sscanf(line, "%d|%63[^|]|%15[^|]|%63[^\n]", &id, name, role, pass);
        if (!strcmp(n,name) && !strcmp(r,role) && !strcmp(p,pass)) {
            u->id=id;
            strcpy(u->name,name);
            strcpy(u->role,role);
            fclose(f);
            return 1;
        }
    }
    if (f) fclose(f);
    return 0;
}
