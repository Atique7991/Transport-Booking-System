#ifndef USERS_H
#define USERS_H

#define USER_FILE "./data/users.txt"

typedef struct {
    int id;
    char name[64];
    char role[16];
    char password[64];
} User;

int register_user(const char*, const char*, const char*, User*);
int login_user(const char*, const char*, const char*, User*);

#endif
