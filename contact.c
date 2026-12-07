
#include <stdio.h>
#include <string.h>

// Local rebase demonstration

#define MAX 100

struct Contact {
    char name[50];
    char phone[15];
};

struct Contact contacts[MAX];
int count = 0;

void saveContacts() {
    FILE *fp = fopen("contacts.txt", "w");

    if (fp == NULL) {
        printf("Error saving contacts!\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(fp, "%s\n%s\n",
                contacts[i].name,
                contacts[i].phone);
    }

    fclose(fp);
}

void loadContacts() {
    FILE *fp = fopen("contacts.txt", "r");

    if (fp == NULL)
        return;

    count = 0;

    while (count < MAX &&
           fscanf(fp, " %49[^\n]", contacts[count].name) == 1) {

        if (fscanf(fp, "%14s", contacts[count].phone) != 1)
            break;

        count++;
    }

    fclose(fp);
}


void addContact() {
    if (count >= MAX) {
        printf("Contact list is full!\n");
        return;
    }

    printf("Enter name: ");
    scanf(" %49[^\n]", contacts[count].name);

    printf("Enter phone number: ");
    scanf("%14s", contacts[count].phone);

    count++;
    saveContacts();
    printf("Contact added successfully!\n");
    printf("New contact saved in the contact list.\n");
}

void displayContacts() {
    if (count == 0) {
        printf("No contacts available.\n");
        return;
    }

    printf("\n--- CONTACT LIST ---\n");

    for (int i = 0; i < count; i++) {
        printf("Name: %s\n", contacts[i].name);
        printf("Phone: %s\n\n", contacts[i].phone);
    }
}

void searchContact() {
    char name[50];
    int found = 0;

    printf("Enter name to search: ");
    scanf(" %49[^\n]", name);

    for (int i = 0; i < count; i++) {
        if (strcmp(contacts[i].name, name) == 0) {
            printf("Contact found!\n");
            printf("Name: %s\n", contacts[i].name);
            printf("Phone: %s\n", contacts[i].phone);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("Contact not found.\n");
}

void updateContact() {
    char name[50];
    int found = 0;

    printf("Enter name to update: ");
    scanf(" %49[^\n]", name);

    for (int i = 0; i < count; i++) {
        if (strcmp(contacts[i].name, name) == 0) {
            printf("Enter new phone number: ");
            scanf("%14s", contacts[i].phone);

            saveContacts();
            printf("Phone number updated successfully!\n");
            found = 1;
            break;
        }
    }

    if (!found)
        printf("Contact not found.\n");
}

int main() {
    int choice;
     loadContacts();

    do {
        printf("\n===== CONTACT MANAGEMENT SYSTEM =====\n");
        printf("1. Add Contact\n");
        printf("2. Display Contacts\n");
        printf("3. Search Contact\n");
        printf("4. Update Phone Number\n");
        printf("5. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addContact(); break;
            case 2: displayContacts(); break;
            case 3: searchContact(); break;
            case 4: updateContact(); break;
            case 5: printf("Exiting...\n"); break;
            default: printf("Invalid choice!\n");
        }

    } while (choice != 5);

    return 0;
}
