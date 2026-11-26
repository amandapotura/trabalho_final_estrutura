#ifndef USUARIOS_H
#define USUARIOS_H

struct user
{
    char name[100];
    char email[100];
    int emp;
};
typedef struct user User;

struct listUser
{
    User info;
    struct listUser *next;
};
typedef struct listUser ListUser;

void initListUser(ListUser **);
void insertUser(ListUser **, User);
void consultUserEmail(ListUser *, char []);
void consultUserName(ListUser *, char []);
void updateUser(ListUser *, char []);
void removeUser(ListUser **, char []);
void freeListUser(ListUser **);
void mostActiveUser(ListUser *);

#endif