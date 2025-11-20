#include <string.h>
#include <ctype.h>
#include "validation.h"

int is_valid_name(const char name[])
{
    int len = strlen(name);
    for (int i = 0; i < len; i++)
        if ((!(name[i] >= 'a' && name[i] <= 'z')) && (!(name[i] >= 'A' && name[i] <= 'Z')) && name[i] != ' ')//check for uppercase,lowercase and space
            return 0; // False
    return 1;//True
}

int is_valid_phone(const char phone[])
{
    int len = strlen(phone);
    if (len != 10 || phone[0]=='0')// check for 10 numbers and also checks if the 1st index number is not 0
        return 0;// False
    for (int i = 0; i < len; i++)
        if (!isdigit(phone[i]))// if not digit
            return 0;//False
    return 1;//True
}

int is_valid_email(const char email[])
{
    char emailCopy[100]; // local buffer// temporary memory to store copy of emai;
    int len = strlen(email); //finds length of string 
    strncpy(emailCopy, email, sizeof(emailCopy)); // copies email into emailcopy
    emailCopy[sizeof(emailCopy) - 1] = '\0'; // ensures copied string is always terminated with '\0',preventing undefined behviour
    for (int i = 0; i < len; i++)
        if (isupper(emailCopy[i])) // checks for any upper case
            return 0;

    // splitting name and domain name using token '@'
    char *namePart = strtok(emailCopy, "@");// finds first '@' in emailcopy, replaces it with '\0' and returns a pointer to before '@'
    char *domainPart = strtok(NULL, "@");// returns the part after the first '@'
    if (!namePart || !domainPart)
        return 0;
    
    // To validate the domain name ending with .com
    int domainlen = strlen(domainPart);// length of domain
    if (domainlen < 4 || strcmp(domainPart + domainlen - 4, ".com") != 0)// checking domainlen < 4,it cannot be < 4 as .com has 4 characters
        return 0;      //strcmp compares to check .com from index 5 to NULL as .com starts from 5
                       //"domainPart + (domainlen - 4)" -> points to start of the array(domainPart + 0) i.e g in gmail.com
    return 1;          // then jumps to domainPart + 5 -> to compare
}