#include <stdio.h>
#include <string.h>
#include "account.h"

int registerAccount(struct Account *list, int *count, int maxSize) {
    if (*count >= maxSize) {
        printf("Account list is full.\n");
        return 0;
    }

    struct Account newAcc;
    int length;
    int unique = 0;

    
    while (!unique) {
        do {
            printf("Username: ");
            scanf("%s", newAcc.username);
            length = strlen(newAcc.username);

            if (length > 20)
                printf("Username too long! Please enter up to 20 characters.\n");
        } while (length > 20);

        
        unique = 1;
        for (int i = 0; i < *count; i++) {
            if (strcmp(list[i].username, newAcc.username) == 0) {
                printf("Username already taken! Try another.\n");
                unique = 0;
                break;
            }
        }
    }

   
    do {
        printf("Password: ");
        scanf("%s", newAcc.password);
        length = strlen(newAcc.password);
        if (length > 20)
            printf("Password too long! Maximum 20 characters allowed.\n");
    } while (length > 20);

    
    do {
        printf("Full Name: ");
        scanf(" %[^\n]", newAcc.fullName);
        length = strlen(newAcc.fullName);
        if (length > 40)
            printf("Full name too long! Maximum 40 characters allowed.\n");
    } while (length > 40);

    
    do {
        printf("Enter age: ");
        scanf("%d", &newAcc.age);
        if (newAcc.age < 18)
            printf("You must be 18 or older to register.\n");
    } while (newAcc.age < 18);

    newAcc.bookingCount = 0;

 
    list[*count] = newAcc;
    (*count)++;

  //  printf("Account registered successfully!\n");
    return 1;
}


int login(struct Account *list, int total, char *username, char *password) {
    for (int i = 0; i < total; i++) {
        if (strcmp(list[i].username, username) == 0 && strcmp(list[i].password, password) == 0) {
            return i;  
        }
    }
    return -1; 
}
