#include <stdio.h>
#include "file.h"
#include "contact.h"

void saveContactsToFile(AddressBook *addressBook)
{
    FILE *fp;
    fp = fopen("contact.csv", "w"); // open the file with write mode

    if (fp == NULL) // check if fp pointing to null
    {
        printf("Error opening file\n");
        return;
    }
    else
    {
        fprintf(fp, "%d\n", addressBook->contactCount);     // To store the contact count in the file
        for (int i = 0; i < addressBook->contactCount; i++) // run a loop based on contact count
        {
            fprintf(fp, "%d,%s,%s,%s\n", i + 1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email); // fprintf to store the contacts from stucture to file
        }
    }
    fclose(fp); // close the file after open
}
void loadContactsFromFile(AddressBook *addressBook)
{
    FILE *fp;
    fp = fopen("contact.csv", "r"); // open the file with write mode

    if (fp == NULL) // check if fp pointing to null
    {
        printf("Error opening file\n");
        return;
    }
    int j;
    fscanf(fp, "%d\n", &addressBook->contactCount);     // to load the contact count by reading
    for (int i = 0; i < addressBook->contactCount; i++) // run a loop for contact Count times
    {
        fscanf(fp, "%d,%[^,],%[^,],%[^\n]", &j, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email); // fscanf from structure
    }
    printf("Contact loaded SUCCESS\n"); // Success message
    fclose(fp);                         // close the file
}
