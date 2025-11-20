/*
Name : Aditya K
Id : 25021_260
Project Name : Aditya K
Description :The Address Book project is a simple application designed to store, manage,
and retrieve contact information. It allows users to add new contacts with details such
as name, phone number, email, and address, as well as view, search, edit, and delete
existing contacts. The project typically uses file handling (like CSV or text files)
or databases to store contact information for persistence.
Date : 05/09/2025 - 17/09/2025
*/
#include <stdio.h>
#include "contact.h"
#include "validation.h"

int main()
{
    int choice;
    int sortChoice;
    AddressBook addressBook;
    initialize(&addressBook); // Initialize the address book
    // addressBook.contactCount = 0;

    do
    {
        printf("\nAddress Book Menu:\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
        printf("6. Save contacts\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            createContact(&addressBook);
            break;
        case 2:
            searchContact(&addressBook);
            break;
        case 3:
            editContact(&addressBook);
            break;
        case 4:
            deleteContact(&addressBook);
            break;
        case 5:
            listContacts(&addressBook, sortChoice);
            break;
        case 6:
            printf("Saving and Exiting...\n");
            saveContactsToFile(&addressBook);
            break;
        case 7:
            printf("THANK YOU. SEE YOU LATER\n");
            break;
        default:
            printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 7);

    return 0;
}
