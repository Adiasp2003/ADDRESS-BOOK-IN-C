#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"
#include "validation.h"

void listContacts(AddressBook *addressBook, int sortCriteria)
{
    // Sort contacts based on the chosen criteria
    for (int i = 0; i < addressBook->contactCount; i++) // check saved contact using contactCount
    {
        printf("%d.%s %s %s\n", i + 1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
    }
}

void initialize(AddressBook *addressBook)
{
    addressBook->contactCount = 0; // Count no. of contact to zero
    // populateAddressBook(addressBook);

    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook)
{
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS);              // Exit the program
}

void createContact(AddressBook *addressBook)
{
    /*Define a logic to create a contacts*/
    Contact c;
    int valid;
    int result;

    // Name Validation
    do
    {
        printf("Enter Name: ");
        scanf(" %[^\n]", c.name); // read the name from user
        valid = is_valid_name(c.name);
        if (!valid) // check for validity
        {
            printf("Invalid name. Try again.\n");
        }
    } while (!valid);

    // Phone Validation
    do
    {
        printf("Enter Phone Number: ");
        scanf("%s", c.phone); // read phone number from user
        valid = is_valid_phone(c.phone);
        result = 0;
        for (int i = 0; i < addressBook->contactCount; i++)
        {
            if (strcmp(addressBook->contacts[i].phone, c.phone) == 0) // to check unique phone number
            {
                result = 1;
                break;
            }
        }
        if (!valid) // check for validity
        {
            printf("Invalid phone. Try again.\n");
        }
        if (result == 1) //
        {
            printf("Number found. Enter non existing number.\n");
            valid = 0;
        }
    } while (!valid);

    // Email Validation
    do
    {
        printf("Enter Email: ");
        scanf("%s", c.email); // read email
        valid = is_valid_email(c.email);
        result = 0;
        for (int i = 0; i < addressBook->contactCount; i++)
        {
            if (strcmp(addressBook->contacts[i].email, c.email) == 0) // to check uniqueness
            {
                result = 1;
                break;
            }
        }
        if (!valid)
        {
            printf("Invalid email. Try again.\n");
        }
        if (result == 1)
        {
            printf("Email found. Enter non existing email.\n");
            valid = 0;
        }
    } while (!valid);

    addressBook->contacts[addressBook->contactCount++] = c; // to store the created contact to the variable
    printf("SUCCESS :) CONTACT SAVED!\n");
}

void searchContact(AddressBook *addressBook)
{
    /* Define the logic for search */
    int num;
    Contact c; // variable c
    int valid;
    do
    {
        printf("1. Name\n");
        printf("2. Phone\n");
        printf("3. Email\n");
        printf("4. Exit\n");
        printf("Enter the option: \n"); // check by either the 4 options
        scanf("%d", &num);              // read the option
        switch (num)
        {
        case 1:
        {start_loop:
            do
            {
                printf("Enter the name to be searched\n");
                scanf(" %[^\n]", c.name);      // read the name to be searched
                valid = is_valid_name(c.name); // valid name function
                int found = 0;
                if (!valid) // if not valid
                {
                    printf("Enter valid name\n");
                }
                for (int i = 0; i < addressBook->contactCount; i++) // run loop for contact count times
                {
                    if (strcmp(addressBook->contacts[i].name, c.name) == 0) // compare name entered by user to name found
                    {
                        found = 1;                                                                                                                     // if found
                        printf("%d.%s %s %s\n", i + 1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email); // prints the list of same compared names if found
                    }
                }
                if (!found) // if not found
                {
                    printf("Name not found, Try again\n");
                    goto start_loop; // if not found go to do 
                }
            } while (!valid);
            int index;
            printf("Enter the index of the searched list\n");
            scanf("%d", &index);                                // read the index of the found names list
            if (index < 1 || index > addressBook->contactCount) // check for index entered by user
            {
                printf("Invalid Index.\n");
                break;
            }

            printf("%d. %s %s %s\n", index, addressBook->contacts[index - 1].name, addressBook->contacts[index - 1].phone, addressBook->contacts[index - 1].email); // prints based on index entered
            printf("Searched name found Success\n");
            break; // break after success
        }

        case 2:
        {
            do
            {
                printf("Enter the Phone Number to be searched\n");
                scanf(" %[^\n]", c.phone);       // read the phone number to be searched
                valid = is_valid_phone(c.phone); // check valid phone number
                int found = 0;
                if (!valid) // if not valid
                {
                    printf("Enter valid Phone Number\n");
                }
                for (int i = 0; i < addressBook->contactCount; i++) // run for contact count times
                {
                    if (strcmp(addressBook->contacts[i].phone, c.phone) == 0) // compare phone number with existing, if found
                    {
                        found = 1;                                                                                                                     // if found
                        printf("%d.%s %s %s\n", i + 1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email); // prints if found
                        break;
                    }
                }
                if (!found) // if not found
                {
                    printf("Phone not found, Try again\n");
                    continue; // continues to menu
                }
            } while (!valid); // if not valid moves to do
            break;
        }
        case 3:
        {
            do
            {
                printf("Enter the Email to be searched\n");
                scanf(" %[^\n]", c.email);       // read email
                valid = is_valid_email(c.email); // check the validity
                int found = 0;
                if (!valid)
                {
                    printf("Enter valid email\n");
                }
                for (int i = 0; i < addressBook->contactCount; i++)
                {
                    if (strcmp(addressBook->contacts[i].email, c.email) == 0) // compare email with existing, if found
                    {
                        found = 1;                                                                                                                     // if found
                        printf("%d.%s %s %s\n", i + 1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email); // prints searched email contacts
                        break;
                    }
                }
                if (!found) // if not found
                {
                    printf("Email not found, Try again\n");
                    continue;
                }
            } while (!valid); // if email not valid
            break;
        }
        case 4:
            printf("Exiting\n");
            break; // breaks if entered 4

        default:
            printf("Invalid Input\n");
            break;
        }

    } while (num != 4);
}

void editContact(AddressBook *addressBook)
{
    /* Define the logic for Editcontact */
    Contact c;  // variable c of structure Contact
    int valid;  // variable for validity
    int num;    // for switch cases
    int unique; // to find similar items
    do
    {
        printf("Enter the portion to be edited\n"); // inside do so that it reprints it as a menu bar
        printf("1. Name\n");
        printf("2. Phone\n");
        printf("3. Email\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &num); // read the choice entered by the user

        switch (num)
        {
        case 1:
        {
            printf("Enter Name: ");
            scanf(" %[^\n]", c.name);
            int found = 0;                                      // to find items present
            for (int i = 0; i < addressBook->contactCount; i++) // run loop until contactCount for reprinting
            {
                if (strcmp(addressBook->contacts[i].name, c.name) == 0) // to compare the entered name and name present in structure
                {
                    found = 1;
                    printf("%d.%s %s %s\n", i + 1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email); // reprinting list
                }
            }
            if (!found) // if 1(!0)
            {
                printf("Name not found. Please Try again\n");
                break;
            }

            int index;
            printf("Enter the index of the names found: ");
            scanf("%d", &index); // read the index

            if (index < 1 || index > addressBook->contactCount) // check for index entered by user
            {
                printf("Invalid Index.\n");
                break;
            }
            do
            {
                printf("Enter New Name: ");
                scanf(" %[^\n]", c.name); // read the new name
                valid = is_valid_name(c.name);
                if (!valid) // check for validity
                {
                    printf("Invalid name. Try again.\n");
                }
                else
                {
                    strcpy(addressBook->contacts[index - 1].name, c.name); // overwrite the new name
                    printf("New Name Updated!!!!!!\n");
                    printf("\n");
                    break; // breaks after new name updated
                }
            } while (!valid);
            break;
        }

        case 2:
        {
            printf("Enter Phone number: ");
            scanf(" %[^\n]", c.phone); // Read the phone number to be edited
            int found = 0;
            for (int i = 0; i < addressBook->contactCount; i++) // loop until contactCount
            {
                if (strcmp(addressBook->contacts[i].phone, c.phone) == 0) // compare enter phonenumber to existing
                {
                    found = 1;
                    printf("%d.%s %s %s\n", i + 1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
                }
            }
            if (!found)
            {
                printf("Phone not found. Please Try again\n");
                break;
            }

            int index;
            printf("Enter the index of the phone found: ");
            scanf("%d", &index); // read the index to be edited

            if (index < 1 || index > addressBook->contactCount)
            {
                printf("Invalid Index.\n");
                break;
            }
            do
            {
                int unique; // take a unique variable to find uniqueness
                printf("Enter New Phone Number: ");
                scanf(" %[^\n]", c.phone); // read the new phone number
                valid = is_valid_phone(c.phone);
                if (!valid) // check for validity
                {
                    printf("Invalid Phone Number. Try again.\n");
                    unique = 0;
                    continue;
                }
                if (strcmp(addressBook->contacts[index - 1].phone, c.phone) == 0) // compare with the existing number
                {
                    unique = 0; // if found, unique to 0 to check uniqueness
                    printf("Enter a different phone\n");
                    continue;
                }
                else
                {
                    unique = 1;
                    strcpy(addressBook->contacts[index - 1].phone, c.phone); // else overwrite the new phone number
                    printf("New Phone Number Updated!!!!!\n");
                    printf("\n");
                    break;
                }
            } while (!valid || !unique); // check for validity
            break;
        }

        case 3:
        {
            printf("Enter Email: ");
            scanf(" %[^\n]", c.email); // read the email
            int found = 0;
            for (int i = 0; i < addressBook->contactCount; i++) // run loop until contactCount
            {
                if (strcmp(addressBook->contacts[i].email, c.email) == 0) // compare entered email to existing one
                {
                    found = 1;
                    printf("%d.%s %s %s\n", i + 1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
                }
            }
            if (!found)
            {
                printf("Email not found. Please Try again\n");
                break;
            }

            int index;
            printf("Enter the index of the email found: ");
            scanf("%d", &index); // read index position to be edited

            if (index < 1 || index > addressBook->contactCount)
            {
                printf("Invalid Index.\n");
                break;
            }
            do
            {
                int unique;
                printf("Enter New Email: ");
                scanf(" %[^\n]", c.email); // read new email to be edited
                valid = is_valid_email(c.email);
                if (!valid)
                {
                    printf("Invalid email. Try again.\n");
                    unique = 0;
                    continue;
                }
                if (strcmp(addressBook->contacts[index - 1].email, c.email) == 0) // if same email entered and found
                {
                    unique = 0; // 0 to find uniqueness
                    printf("Enter a different email\n");
                    continue;
                }
                else
                {
                    unique = 1;
                    strcpy(addressBook->contacts[index - 1].email, c.email); // else overwrite the new email entered
                    printf("New Email Updated!!!!!\n");
                    printf("\n");
                    break;
                }
            } while (!valid || !unique);
            break;
        }
        case 4:
            printf("Saving and Exiting\n");
            break;

        default:
            printf("Invalid choice. Try again.\n");
            break;
        }
    } while (num != 4);
}

void deleteContact(AddressBook *addressBook)
{
    /* Define the logic for deletecontact */
    int num;
    Contact c;
    int valid;
    int i;
    do
    {
        printf("1.Name\n");
        printf("2.Phone Number\n");
        printf("3.Email\n");
        printf("4.Exit\n");
        printf("Enter the choice\n");
        scanf("%d", &num);

        switch (num)
        {
        case 1:
        {start_loop:
            do
            {
                printf("Enter the name to be deleted\n");
                scanf(" %[^\n]", c.name); // read name
                valid = is_valid_name(c.name);
                int found = 0;
                if (!valid)
                {
                    printf("Enter valid name\n");
                }
                for (int i = 0; i < addressBook->contactCount; i++) // run a loop for contact count times
                {
                    if (strcmp(addressBook->contacts[i].name, c.name) == 0) // compares for name entered to existing
                    {
                        found = 1; // if found
                        printf("%d.%s %s %s\n", i + 1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
                    }
                }
                if (!found)
                {
                    printf("Name not found, Try again\n");
                    goto start_loop;
                }
            } while (!valid);
            int index;
            printf("Enter the index of the searched list\n");
            scanf("%d", &index);

            // index = i;
            for (i = index; i < addressBook->contactCount; i++) // make i = index
            {
                addressBook->contacts[i] = addressBook->contacts[i + 1]; // to overwrite after deletion
            }
            addressBook->contactCount--; // reduce contact count after deletion

            for (i = 0; i < addressBook->contactCount; i++) // run a loop for contact count times to print the overwritten contacts
            {
                printf("%d.%s %s %s\n", i + 1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
            }
            break;
        }

        case 2:
        {
            do
            {
                printf("Enter the Phone Number to be deleted\n");
                scanf(" %[^\n]", c.phone);       // read the phone number to be deleted
                valid = is_valid_phone(c.phone); // check for validity
                int found = 0;
                if (!valid)
                {
                    printf("Enter valid Phone Number\n");
                }
                for (int i = 0; i < addressBook->contactCount; i++) // run a loop for contact count times
                {
                    if (strcmp(addressBook->contacts[i].phone, c.phone) == 0) // compare phone number entered to existing
                    {
                        found = 1;                                                                                                                     // if found
                        printf("%d.%s %s %s\n", i + 1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email); // print after found
                        break;
                    }
                }
                if (!found)
                {
                    printf("Phone not found, Try again\n");
                    continue;
                }
            } while (!valid);
            int index;
            printf("Enter the index of the searched list\n");
            scanf("%d", &index);
            // index = i;
            for (i = index; i < addressBook->contactCount; i++) // index = i and run a loop for contact count times
            {
                addressBook->contacts[i] = addressBook->contacts[i + 1]; // to overwrite after deletion
            }
            addressBook->contactCount--; // reduce contact count after deletion

            for (i = 0; i < addressBook->contactCount; i++) // run loop for contact count times to print the list after deletion
            {
                printf("%d.%s %s %s\n", i + 1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
            }
            break;
        }
        case 3:
        {
            do
            {
                printf("Enter the Email to be deleted\n");
                scanf(" %[^\n]", c.email);       // read the email to be deleted
                valid = is_valid_email(c.email); // checks for validity
                int found = 0;
                if (!valid)
                {
                    printf("Enter valid email\n");
                }
                for (int i = 0; i < addressBook->contactCount; i++) // run for contact count times
                {
                    if (strcmp(addressBook->contacts[i].email, c.email) == 0) // compare email entered to existing
                    {
                        found = 1; // if found
                        printf("%d.%s %s %s\n", i + 1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
                        break;
                    }
                }
                if (!found)
                {
                    printf("Email not found, Try again\n");
                    continue;
                }
            } while (!valid);
            int index;
            printf("Enter the index of the searched list\n");
            scanf("%d", &index);
            // index = i;
            for (i = index; i < addressBook->contactCount; i++) // index = i and run a loop for contact count times
            {
                addressBook->contacts[i] = addressBook->contacts[i + 1]; // to overwrite after deletion
            }
            addressBook->contactCount--; // reduce contact count after deletion

            for (i = 0; i < addressBook->contactCount; i++) // run loop for contact count times to print the list after deletion
            {
                printf("%d.%s %s %s\n", i + 1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
            }
            break;
        }
        case 4:
            printf("Exiting\n");
            break;

        default:
            printf("Invalid Input\n");
            break;
        }

    } while (num != 4);
}
