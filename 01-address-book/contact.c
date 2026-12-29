#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "contact.h"
#include "file.h"

void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
     loadContactsFromFile(addressBook);
}

void listContacts(AddressBook *addressBook)
 {
    printf("---------------------------------------------------------\n");
    printf("\t\t%s\n","CONTACTS LIST");
    printf("---------------------------------------------------------\n");

    if (addressBook->contactCount == 0) {
        printf("No contacts found.\n");
        return;
    }
    for (int i = 0; i < addressBook->contactCount; i++) {
        printf("%d. %s - %s - %s\n", i+1,
            addressBook->contacts[i].name,
            addressBook->contacts[i].phone,
            addressBook->contacts[i].email);
    }
}



/*void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}*/

void createContact(AddressBook *addressBook)
 {
    printf("---------------------------------------------------------\n");
    printf("\t\t%s\n","CREATE CONTACT");
    printf("---------------------------------------------------------\n");

    if (addressBook->contactCount >= MAX_CONTACTS) {
        printf("Address book is full!\n");
        return;
    }

    do {
        printf("Enter name: ");
        scanf(" %49[^\n]", addressBook->contacts[addressBook->contactCount].name);
        if (!validateName(addressBook->contacts[addressBook->contactCount].name))
            printf("Invalid name! Only letters and spaces allowed.\n");
    } while (!validateName(addressBook->contacts[addressBook->contactCount].name));

    do {
        printf("Enter phone (10 digits): ");
        scanf("%19s", addressBook->contacts[addressBook->contactCount].phone);
        if (!validatePhone(addressBook->contacts[addressBook->contactCount].phone))
            printf("Invalid phone! Must be exactly 10 digits.\n");
    } while (!validatePhone(addressBook->contacts[addressBook->contactCount].phone));

    do {
        printf("Enter email: ");
        scanf("%49s", addressBook->contacts[addressBook->contactCount].email);
        if (!validateEmail(addressBook->contacts[addressBook->contactCount].email))
            printf("Invalid email! Must contain @ and a dot after it.\n");
    } while (!validateEmail(addressBook->contacts[addressBook->contactCount].email));
      if (isDuplicate(addressBook, addressBook->contacts[addressBook->contactCount].phone,
                              addressBook->contacts[addressBook->contactCount].email))
        {
    printf("Error: A contact with this phone or email already exists!\n");
    return;   // exit without incrementing contactCount
}
    addressBook->contactCount++;
    printf("Contact added successfully!\n");
}



void searchContact(AddressBook *addressBook) 
{
    printf("---------------------------------------------------------\n");
    printf("\t\t%s\n","CONTACTS SEARCH");
    printf("---------------------------------------------------------\n");

    int choice;
    char query[50];
    int found = 0;

     printf("Search by:\n1. Name\n2. Phone\n3. Email\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    printf("Enter search value: ");
    scanf(" %49[^\n]", query);

    for (int i = 0; i < addressBook->contactCount; i++) {
        int match = 0;
        if (choice == 1 && strcmp(addressBook->contacts[i].name, query) == 0) match = 1;
        else if (choice == 2 && strcmp(addressBook->contacts[i].phone, query) == 0) match = 1;
        else if (choice == 3 && strcmp(addressBook->contacts[i].email, query) == 0) match = 1;

        if (match) {
            printf("Name: %s\n", addressBook->contacts[i].name);
            printf("Phone: %s\n", addressBook->contacts[i].phone);
            printf("Email: %s\n", addressBook->contacts[i].email);
            found = 1;
        }
    }

    if (!found)
        printf("Contact not found!\n");
}
    

void editContact(AddressBook *addressBook)
{
    printf("---------------------------------------------------------\n");
    printf("\t\t%s\n","CONTACTS EDIT");
    printf("---------------------------------------------------------\n");

    char searchName[50];
    int index = -1;

    printf("Enter name to edit: ");
    scanf(" %49[^\n]", searchName);

    for (int i = 0; i < addressBook->contactCount; i++) {
        if (strcmp(addressBook->contacts[i].name, searchName) == 0) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        printf("Contact not found!\n");
        return;
    }

    do {
        printf("Enter new name: ");
        scanf(" %49[^\n]", addressBook->contacts[index].name);
        if (!validateName(addressBook->contacts[index].name))
            printf("Invalid name! Only letters and spaces allowed.\n");
    } while (!validateName(addressBook->contacts[index].name));

    do {
        printf("Enter new phone: ");
        scanf("%19s", addressBook->contacts[index].phone);
        if (!validatePhone(addressBook->contacts[index].phone))
            printf("Invalid phone! Must be exactly 10 digits.\n");
    } while (!validatePhone(addressBook->contacts[index].phone));

    do {
        printf("Enter new email: ");
        scanf("%49s", addressBook->contacts[index].email);
        if (!validateEmail(addressBook->contacts[index].email))
            printf("Invalid email! Must be a valid @gmail.com address.\n");
    } while (!validateEmail(addressBook->contacts[index].email));

    printf("Contact updated successfully!\n");

    
}

void deleteContact(AddressBook *addressBook)
{
    printf("---------------------------------------------------------\n");
    printf("\t\t%s\n","CONTACTS DELETE");
    printf("---------------------------------------------------------\n");

    int choice;
    char Query[50];
    int matchIndices[MAX_CONTACTS];
    int matchCount = 0;

    printf("Delete by:\n1. Name\n2. Phone\n3. Email\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    printf("Enter search value: ");
    scanf(" %49[^\n]", Query);

    for (int i = 0; i < addressBook->contactCount; i++) {
        int match = 0;
        if (choice == 1 && strcmp(addressBook->contacts[i].name, Query) == 0) match = 1;
        else if (choice == 2 && strcmp(addressBook->contacts[i].phone, Query) == 0) match = 1;
        else if (choice == 3 && strcmp(addressBook->contacts[i].email, Query) == 0) match = 1;

        if (match) {
            matchIndices[matchCount] = i;
            matchCount++;
        }
    }

    if (matchCount == 0) {
        printf("Contact not found!\n");
        return;
    }

    int index;

    if (matchCount == 1) {
        index = matchIndices[0];
    } else {
        printf("Multiple contacts found:\n");
        for (int j = 0; j < matchCount; j++) {
            int idx = matchIndices[j];
            printf("%d. %s - %s - %s\n", j + 1,
                addressBook->contacts[idx].name,
                addressBook->contacts[idx].phone,
                addressBook->contacts[idx].email);
        }

        int pick;
        printf("Enter the number of the contact you want to delete: ");
        scanf("%d", &pick);

        if (pick < 1 || pick > matchCount) {
            printf("Invalid selection. Delete cancelled.\n");
            return;
        }

        index = matchIndices[pick - 1];
    }

    printf("Found: %s - %s - %s\n",
        addressBook->contacts[index].name,
        addressBook->contacts[index].phone,
        addressBook->contacts[index].email);

    printf("Are you sure you want to delete this contact? (y/n): ");
    char confirm;
    scanf(" %c", &confirm);

    if (confirm != 'y' && confirm != 'Y') {
        printf("Delete cancelled.\n");
        return;
    }

    for (int i = index; i < addressBook->contactCount - 1; i++) {
        addressBook->contacts[i] = addressBook->contacts[i + 1];
    }

    addressBook->contactCount--;
    printf("Contact deleted successfully!\n");
}

int validatePhone(const char *phone) {
    if (strlen(phone) != 10)
        return 0;

    for (int i = 0; i < 10; i++) {
        if (!isdigit(phone[i]))
            return 0;
    }
    return 1;
}

int validateName(const char *name) {
    if (strlen(name) == 0)
        return 0;

    for (int i = 0; name[i] != '\0'; i++) {
        if (!isalpha(name[i]) && name[i] != ' ')
            return 0;
    }
    return 1;
}

int validateEmail(const char *email) {
    const char *suffix = "@gmail.com";
    int emailLen = strlen(email);
    int suffixLen = strlen(suffix);

    if (emailLen <= suffixLen)
        return 0;

    if (strcmp(email + (emailLen - suffixLen), suffix) != 0)
        return 0;

    return 1;
}

int isDuplicate(AddressBook *addressBook, const char *phone, const char *email) {
    for (int i = 0; i < addressBook->contactCount; i++) {
        if (strcmp(addressBook->contacts[i].phone, phone) == 0 ||
            strcmp(addressBook->contacts[i].email, email) == 0) {
            return 1;
        }
    }
    return 0;
}
