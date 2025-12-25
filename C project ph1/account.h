#ifndef _ACCOUNT_H
#define _ACCOUNT_H

 struct Account{
    char username[21];
    char password[21];
    char fullName[41];
    int age;
    int bookingCount;
} ;

// Function prototypes
int registerAccount(struct Account *list, int *count, int maxSize);
int login(struct Account *list, int total, char *username, char *password);

#endif