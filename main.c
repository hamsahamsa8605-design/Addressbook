/*
Name:Hamsa K
Description:An Address Book Management System is a simple C program used to store and manage contact details like name, phone number, and email ID.
It provides a user-friendly menu to perform different operations. Users can add new contacts and store them efficiently.
The program allows searching contacts by name, number, or email. It also supports editing existing contact details.
Users can delete contacts when they are no longer needed. All contact data is stored in a file for permanent storage. 
The system reads data from the file when the program starts. It includes basic validation to ensure correct input formats.
Overall, it helps in organizing and managing contacts in an easy and efficient way.
Date:07/04/2026
*/

#include <stdio.h>
#include "contact.h"
/* Structure declaration */
#define RED   "\033[0;31m"
#define GREEN "\033[0;32m"
#define YELLOW "\033[0;33m"
#define BLUE  "\033[0;34m"
#define ORANGE "\033[38;2;255;165;0m"
#define RESET "\033[0m"

int main()
{
    /* Variable and structre defintion */
    int option;
    AddressBook addressbook;
    addressbook.contact_count = 0;
    load_contacts(&addressbook);

    while (1)
    {
        printf("\nAddress book menu\n"); /* Give a prompt message for a user */
        printf("1.Add contact\n2.search contact\n3.Edit contact\n4.Delete contact\n5.Display contact\n6.Save contact\n7.Exit\n");
        printf(BLUE"Enter the option : "RESET);
        scanf("%d", &option);

        switch (option) /* Based on choosed option */
        {
        case 1:
        {
            create_contact(&addressbook);
            break;
        }

        case 2:
        {
            // printf(YELLOW"Search Contact menu : \n"RESET);
            // printf("1.Search by Name \n2.Search by Mobile number\n3.Search by Mail ID\n4.Exit\n"); /* Providing menu */
            search_contacts(&addressbook);
            break;
        }
        case 3:
            // printf(YELLOW"Edit Contact menu : \n"RESET);
            // printf("1.Name \n2.Mobile number\n3.Mail ID\n4.Exit\n"); /* Providing menu */

            edit_contact(&addressbook);
            break;

        case 4:
        {
            //printf(YELLOW"Delete Contact menu:\n"RESET);
            //printf("1.Name \n2.Mobile number\n3.Mail ID\n4.Exit\n"); /* Providing menu */

            delete_contact(&addressbook);
            break;
        }
        case 5:
        {
           // printf("\nList Contacts:");
            list_contacts(&addressbook);
            break;
        }

        case 6:
            printf("Saving contacts\n");
            save_contacts(&addressbook);
            break;

        case 7:
            save_contacts(&addressbook);
            printf("INFO : Save and Exit...\n");
            return 0;

        default:
            printf("Invalid option \n");
            break;
        }
    }
    return 0;
}
