#include <stdio.h>
#include <string.h>
#include "contact.h"
#include "file.h"

#define FILENAME "contacts.csv"

void saveContactsToFile(AddressBook *addressBook) {
  FILE *fp = fopen(FILENAME, "w");
    if (fp == NULL) {
        printf("Error: could not open file for saving.\n");
        return;
    }

    for (int i = 0; i < addressBook->contactCount; i++) {
        fprintf(fp, "%s,%s,%s\n",
            addressBook->contacts[i].name,
            addressBook->contacts[i].phone,
            addressBook->contacts[i].email);
    }

    fclose(fp);
    printf("Contacts saved to file successfully!\n");
}

void loadContactsFromFile(AddressBook *addressBook) {
     FILE *fp = fopen(FILENAME, "r");
    if (fp == NULL) {
        return;
    }

    addressBook->contactCount = 0;

    while (addressBook->contactCount < MAX_CONTACTS &&
           fscanf(fp, "%49[^,],%19[^,],%49[^\n]\n",
                  addressBook->contacts[addressBook->contactCount].name,
                  addressBook->contacts[addressBook->contactCount].phone,
                  addressBook->contacts[addressBook->contactCount].email) == 3) {
        addressBook->contactCount++;
    }

    fclose(fp);
}
