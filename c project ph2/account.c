#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "account.h"

/*  Caesar shift used for new accounts only */
void encryptPassword(char *password) {
    int i = 0;
    while (password[i] != '\0') {
        password[i] = password[i] + 3;
        i++;
    }
}

void decryptPassword(char *password) {
    int i = 0;
    while (password[i] != '\0') {
        password[i] = password[i] - 3;
        i++;
    }
}

/* Load accounts.txt */
Account* loadAccounts(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) return NULL;

    Account *head = NULL;
    Account *tail = NULL;

    int id, age, isAdmin;
    char username[20], password[20];

    while (fscanf(fp, "%d %s %d %s %d",
                  &id, username, &age, password, &isAdmin) == 5) {

        Account *newAcc = malloc(sizeof(Account));
        if (!newAcc) break;

        newAcc->accountID = id;
        strcpy(newAcc->username, username);
        newAcc->age = age;

        
        strcpy(newAcc->password, password);

        newAcc->isAdmin = isAdmin;
        newAcc->next = NULL;

        if (head == NULL) {
            head = newAcc;
            tail = newAcc;
        } else {
            tail->next = newAcc;
            tail = newAcc;
        }
    }

    fclose(fp);
    return head;
}

/* Save accounts back to file */
void saveAccounts(Account *head, const char *filename) {
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) return;

    Account *cur = head;

    while (cur != NULL) {
        fprintf(fp, "%d %s %d %s %d\n",
                cur->accountID,
                cur->username,
                cur->age,
                cur->password,
                cur->isAdmin);

        cur = cur->next;
    }

    fclose(fp);
}

/* Register a new account. encrypt the password before saving */
Account* registerAccount(Account *head, char *username, int age, char *password) {

    if (age < 18) {
        printf("Registration failed! You must be 18 or older.\n");
        return head;
    }

    Account *check = head;
    while (check != NULL) {
        if (strcmp(check->username, username) == 0) {
            printf("Registration failed! Username already exists.\n");
            return head;
        }
        check = check->next;
    }

    Account *newAcc = malloc(sizeof(Account));
    if (!newAcc) {
        printf("Registration failed! Memory error.\n");
        return head;
    }

    newAcc->accountID = 1;
    Account *cur = head;
    while (cur != NULL) {
        if (cur->accountID >= newAcc->accountID)
            newAcc->accountID = cur->accountID + 1;
        cur = cur->next;
    }

    strcpy(newAcc->username, username);
    newAcc->age = age;

    /* Encrypt new accounts' passwords */
    strcpy(newAcc->password, password);
    encryptPassword(newAcc->password);

    newAcc->isAdmin = 0;
    newAcc->next = NULL;

    if (head == NULL) {
        head = newAcc;
    } else {
        cur = head;
        while (cur->next != NULL)
            cur = cur->next;
        cur->next = newAcc;
    }

    printf("Registration successful!\n");
    return head;
}

/* login. */
Account* login(Account *head, char *username, char *password) {
    Account *cur = head;
    while (cur != NULL) {
        if (strcmp(cur->username, username) == 0) {
            // Encrypt the input password and compare with stored encrypted password
            char encryptedInput[20];
            strcpy(encryptedInput, password);
            encryptPassword(encryptedInput);
            
            if (strcmp(cur->password, encryptedInput) == 0)
                return cur;
            else
                return NULL;
        }
        cur = cur->next;
    }
    return NULL;
}

void freeAccounts(Account *head) {
    Account *cur = head;
    while (cur != NULL) {
        Account *next = cur->next;
        free(cur);
        cur = next;
    }
}
