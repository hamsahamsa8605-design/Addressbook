#include<stdio.h>
#include"contact.h"
#include<string.h>

#define RED   "\033[0;31m"
#define GREEN "\033[0;32m"
#define YELLOW "\033[0;33m"
#define BLUE  "\033[0;34m"
#define ORANGE "\033[38;2;255;165;0m"
#define LIGHT_BROWN "\033[38;2;181;101;29m"
#define RESET "\033[0m"

// Function Definitions
Status create_contact(AddressBook *addressbook)
{
    char name[50],mobile[11],email[50];
    //read inputs and declare
    while(1)
    {
        while (1)
        {   
            //prompt user to enter name
            printf("Enter Name: ");
            scanf(" %[^\n]",name);
            //validate the name formate
            if (validate_name(name)==Success)
              break;
        }
        while (1)
        {
            //prompt user to enter mobile
            printf("Enter mobile: ");
            scanf("%s",mobile);
            if (validate_mobile(mobile)!=Success)//calling of function validate_mobile
            continue;
            //check for duplicate mobile number
            if (check_duplicate_mobile(addressbook,mobile)==Success)
            {
                printf(RED"Mobile number already exists!\n"RESET);
                continue;
            }
            break;
        }   
        while(1)
        {
            //read name from user
            printf("Enter the email: ");
            scanf(" %s",email);
            //validate the email formate
            //if invalid the ask to enter again
            if(validate_email(email)!=Success)
            continue;
        //check if duplicate email present in the addressbook
        //if present the print the msg already exists;
            if(check_duplicate_email(addressbook,email)==Success)
            {
                printf(RED"email already exists\n"RESET);
                continue;
            }
            break;
        }
//copy name to the addressbook according to the count
    strcpy(addressbook->contact_details[addressbook->contact_count].Name,name);
    strcpy(addressbook->contact_details[addressbook->contact_count].Mobile_number,mobile);
    strcpy(addressbook->contact_details[addressbook->contact_count].Mail_ID,email);

    //count contact
    addressbook->contact_count++;
    printf(GREEN"contact successfully added\n"RESET);
    //after adding contact ask one more time to add contact 
    //if yes then add if no then go back main menu
    printf(LIGHT_BROWN"Do you want to add another contact? (y/n): "RESET);

    char choice;
    scanf(" %c",&choice);
    //prompt user to enter choice
    //if no go back to menu
        if (choice == 'n' || choice == 'N')
        {
            return Success;  
        }
        //if yes add contact
        else if(choice=='y'||choice=='Y');
    }
}

Status search_contacts(AddressBook *addressbook)
{
    char name[50],mobile[11],email[50];
    int option;
    while(1)
    {
        printf(YELLOW"Search Contact menu : \n"RESET);
        //Providing menu 
        printf("1.Search by Name \n2.Search by Mobile number\n3.Search by Mail ID\n4.Exit\n");
    printf(ORANGE"Enter the option: "RESET);
    scanf("%d",&option);
    int index[100];
    int count=0;
    switch(option)
        {
            case 1:
            while (1)
                {
                    //prompt user to enter the name
                    printf("Enter name: ");
                    scanf(" %[^\n]", name);
                    //validate name formate
                    if (!validate_name(name))
                    {
                        //printf(RED"Invalid name! Only alphabets allowed\n"RESET);
                    }
                    else
                    {
                        break;
                    }
                }
            for(int i=0;i<addressbook->contact_count;i++)
            {
                //compare entered name with exsiting cotact in addressbook
                if(strcmp(addressbook->contact_details[i].Name,name)==0)
                {
                    index[count++]=i;
                }
            }
            break;
            case 2:
            while (1)
                {
                    //prompt user to enter mobile number
                    printf("Enter mobile number: ");
                    scanf("%s", mobile);
                    if (!validate_mobile(mobile))
                    {
                        //printf(RED"Invalid mobile! Enter 10 digits\n"RESET);
                    }
                    else
                    {
                        break;
                    }
                }
            for(int i=0;i<addressbook->contact_count;i++)
            {
                //compare mobile number
                if(strcmp(addressbook->contact_details[i].Mobile_number,mobile)==0)
                {
                    index[count++]=i;
                }
            }
            break;
            case 3:
            while (1)
                {
                    printf("Enter email id: ");
                    scanf("%s", email);

                    if (!validate_email(email))
                    {
                       // printf(RED"Invalid email format\n"RESET);
                    }
                    else
                    {
                        break;
                    }
                }
            for(int i=0;i<addressbook->contact_count;i++)
            {
                //compare email id
                if(strcmp(addressbook->contact_details[i].Mail_ID,email)==0)
                {
                    index[count++]=i;
                }
            }
            break;
            case 4:
               return Success;
            default:
                printf(RED"Invalid option\n"RESET);
                continue;
        }
        if (count==0)
        {
            printf(RED"Contact not found\n"RESET);
        }
        else if(count==1)
        {
          int idx=index[0];
          printf("+-----------------------------------+\n");
          printf(GREEN"|          Contact found            |\n"RESET);
          printf("+-----------------------------------+\n");
          printf("|Name  : %-27s|\n",addressbook->contact_details[idx].Name);
          printf("|Mobile: %-27s|\n",addressbook->contact_details[idx].Mobile_number);
          printf("|Email : %-27s|\n",addressbook->contact_details[idx].Mail_ID);
          printf("+-----------------------------------+\n");
        }
        else
        {
            printf(GREEN"\nMultiple contacts found:\n"RESET);
            for(int j=0;j<count;j++)
            {
                //print multiple contacts
                int idx=index[j];
                printf("%d. %s | %s | %s\n",
                    j+1,
                    addressbook->contact_details[idx].Name,
                    addressbook->contact_details[idx].Mobile_number,
                    addressbook->contact_details[idx].Mail_ID);
            }
        }
    }
}
    
Status edit_contact(AddressBook *addressbook)
{
    int option;
    char name[50],mobile[11],email[50];
    while(1)
    {
        printf(YELLOW"Edit Contact menu : \n"RESET);
        printf("1.Name \n2.Mobile number\n3.Mail ID\n4.Exit\n"); // Providing menu 

    int index[100];
    int count=0;
    int found=-1;
    printf(ORANGE"Enter the option: "RESET);
    scanf("%d",&option);
        switch(option)
        {
            case 1:
             while (1)
                {
                    //prompt user to enter name
                    printf("Enter name: ");
                    scanf(" %[^\n]", name);
                    if (!validate_name(name))//validate name
                    {
                       // printf(RED"Invalid name! Only alphabets allowed\n"RESET);
                    }
                    else
                    {
                        break;
                    }
                }
            for(int i=0;i<addressbook->contact_count;i++)
            {
                //compare name
                if(strcmp(addressbook->contact_details[i].Name,name)==0)
                {
                    index[count++]=i;
                }
            }
            break;
            case 2:
             while (1)
                {
                    //prompt user to enter the mobile number
                    printf("Enter mobile number: ");
                    scanf("%s", mobile);
                    if (!validate_mobile(mobile))//validate mobile number
                    {
                       // printf(RED"Invalid mobile! Enter 10 digits\n"RESET);
                    }
                    else
                    {
                        break;
                    }
                }
            for(int i=0;i<addressbook->contact_count;i++)
            {
                //compare mobile number
                if(strcmp(addressbook->contact_details[i].Mobile_number,mobile)==0)
                {
                    index[count++]=i;
                }
            }
            break;
            case 3:
              while (1)
              {
                //prompt user to enter email id
                printf("Enter email id: ");
                scanf("%s", email);
                    if (!validate_email(email))//validate email id
                    {
                       // printf(RED"Invalid email format\n"RESET);
                    }
                    else
                    {
                        break;
                    }
                }

            for(int i=0;i<addressbook->contact_count;i++)
            {
                //compare mail id
                if(strcmp(addressbook->contact_details[i].Mail_ID,email)==0)
                {
                    index[count++]=i;
                }
            }
            break;
            case 4:
              return Success;
            default:
            printf(RED"Invalid option\n"RESET);
            continue;
        }
        if (count==0)
        {
          printf(RED"Contact not found\n"RESET);
            continue;
        }
        else if(count==1)
        {
            found=index[0];
        }
        else
        {
            //printing matching contacts
            printf(GREEN"Matching contacts:\n"RESET);
            for(int i=0;i<count;i++)
            {
                int idx=index[i];
                printf("%s | %s | %s\n",
                   addressbook->contact_details[idx].Name,
                   addressbook->contact_details[idx].Mobile_number,
                   addressbook->contact_details[idx].Mail_ID);
            }
            while(1)
            {
                int choice;
                int matched=0;
                //if matched contacts are present then ask to choose
                printf("\n1.Enter mobile number\n");
                printf("2.Enter email id\n");
                printf(YELLOW"Enter choice(1/2): "RESET);
                scanf("%d",&choice);
                if(choice==1)
                {
                    //read mobile number
                    printf("Enter mobile number: ");
                    scanf("%s",mobile);
                    for(int i=0;i<count;i++)
                    {
                        int idx = index[i];
                        //compare mobile is present or not
                        if(strcmp(addressbook->contact_details[idx].Mobile_number, mobile) == 0)
                        {
                            found = idx;
                            matched = 1;
                            break;
                        }
                    }
                }
                else if(choice == 2)
                {
                    //read email id
                    printf("Enter email ID: ");
                    scanf("%s",email);

                    for(int i=0;i<count;i++)
                    {
                        int idx=index[i];
                        //comapare email is is present or not
                        if(strcmp(addressbook->contact_details[idx].Mail_ID, email) == 0)
                        {
                            found = idx;
                            matched = 1;
                            break;
                        }
                    }
                }
                else
                {
                    printf(RED"Invalid choice\n"RESET);
                    continue;
                }  
                if(matched)
                {
                    break;
                }
                else
                {
                    printf(RED"No contact found.Try again\n"RESET);
                }
            }
        }
        //prrinting found contact
        printf("+-----------------------------------+\n");
        printf(GREEN"|             Contact found         |\n"RESET);
        printf("+-----------------------------------+\n");
        printf("|NAME          : %-19s|\n",addressbook->contact_details[found].Name);
        printf("|MOBILE NUMBER : %-19s|\n",addressbook->contact_details[found].Mobile_number);
        printf("|MAIL ID       : %-19s|\n",addressbook->contact_details[found].Mail_ID);
        printf("+-----------------------------------+\n");
        int choice;
        printf(YELLOW"ENTER CHOICE TO EDIT\n"RESET);
        printf("1.Name\n2.Mobile\n3.Email\n4.All\n");
        printf(ORANGE"Enter choice: "RESET);
        scanf("%d",&choice);
            switch(choice)
            {
                case 1:
                {
                    while(1)
                    { 
                        //prompt user to enter new value
                        char new_value[50];
                        printf("Enter new name: ");
                        scanf(" %[^\n]",new_value);
                        if(!(validate_name(new_value)))
                        {
                        // printf(RED"Invalid name\nEnter name again\n"RESET);
                        continue;
                        }
                        //replace new value
                        strcpy(addressbook->contact_details[found].Name,new_value);
                        printf(GREEN"Contact updated Successfully!\n"RESET);
                        break;
                    }
                    break;
                }
                case 2:
                {
                    //prompt user to enter new mobile number
                    char new_mobile[11];
                    while (1)
                    {
                        printf("Enter new mobile number: ");
                        scanf("%s",new_mobile);
                        if (!validate_mobile(new_mobile))
                        {
                            //printf(RED"Invalid mobile number, Enter again\n"RESET);
                            continue;
                        }
                        else if (check_duplicate_mobile(addressbook, new_mobile))
                        {
                            printf(RED"Mobile already exists, Enter again\n"RESET);
                            continue;
                        }
                        //replace new mobile number
                        strcpy(addressbook->contact_details[found].Mobile_number,new_mobile);
                        printf(GREEN"Contact updated Successfully!\n"RESET);
                        break;
                    }
                    break;
                }
                case 3:
                {
                    char new_email[50];
                    while (1)
                    {
                        //prompt user to enter new email
                        printf("Enter new email: ");
                        scanf("%s",new_email);
                        if (!validate_email(new_email))
                        {
                           // printf(RED"Invalid email, Enter again\n"RESET);
                        }
                        else if (check_duplicate_email(addressbook, new_email))
                        {
                            printf(RED"Email already exists, Enter again\n"RESET);
                        }
                        //replace new email id
                        strcpy(addressbook->contact_details[found].Mail_ID,new_email);
                        printf(GREEN"Contact updated Successfully!\n"RESET);
                        break;  
                    }
                    break;
                }
                case 4:
                {
                    //editing all the fields
                    char new_name[50], new_mobile[11], new_email[50];
                    printf("Re-enter full details: \n");
                    while (1)
                    {
                        printf("Enter new name: ");
                        scanf(" %[^\n]", new_name);
                        if (!validate_name(new_name))
                            continue;
                        break;
                    }
                    while (1)
                    {
                        printf("Enter mobile: ");
                        scanf("%s", new_mobile);

                        if (!validate_mobile(new_mobile))
                            continue;
                        else if(check_duplicate_mobile(addressbook,new_mobile))
                        {
                            printf(RED"Mobile already exits,Enter again\n"RESET);
                            continue;
                        }
                        break;
                    }
                    while (1)
                    {
                        printf("Enter email: ");
                        scanf("%s", new_email);

                        if (!validate_email(new_email))
                            break;
                        else if(check_duplicate_email(addressbook,new_email))
                        {
                            printf(RED "Email already exists, Enter again\n" RESET);
                            continue;
                        }
                        break;
                    }
                    //update the value
                    strcpy(addressbook->contact_details[found].Name, new_name);
                    strcpy(addressbook->contact_details[found].Mobile_number, new_mobile);
                    strcpy(addressbook->contact_details[found].Mail_ID, new_email);
                    printf(GREEN"Contact successfully updated\n"RESET);
                    break;
                }
                default:
                printf(RED"Invalid choice\n"RESET);
            }
    }
}
Status delete_contact(AddressBook *addressbook)
{
    char name[50],mobile[11],email[50];
    char input[50];
    int option;
  //  int found=-1;
    
    while(1)
    {
        int index[100];
        int count=0;
        int found=-1;
        printf(YELLOW"Delete Contact menu:\n"RESET);
        //providing menu
        printf("1.Name \n2.Mobile number\n3.Mail ID\n4.Exit\n"); 
        printf(ORANGE"Enter the option: "RESET);
        scanf("%d",&option);
        switch(option)
        {
            case 1:
             while (1)
                {
                    //prompt user to enter the name
                    printf("Enter name: ");
                    scanf(" %[^\n]", name);
                    if (!validate_name(name))//validate name
                    {
                       // printf(RED"Invalid name! Only alphabets allowed\n"RESET);
                    }
                    else
                    {
                        break;
                    }
                }
            for(int i=0;i<addressbook->contact_count;i++)
            {
                //compare name 
                if(strcmp(addressbook->contact_details[i].Name,name)==0)
                {
                    index[count++]=i;
                }
            }
            break;
            case 2:
             while (1)
                {
                    //prompt user to enter mobile number
                    printf("Enter mobile number: ");
                    scanf("%s", mobile);
                    if (!validate_mobile(mobile))//valiadate mobile number
                    {
                       // printf(RED"Invalid mobile! Enter 10 digits\n"RESET);
                    }
                    else
                    {
                        break;
                    }
                }
            for(int i=0;i<addressbook->contact_count;i++)
            {
                //compare mobile number
                if(strcmp(addressbook->contact_details[i].Mobile_number,mobile)==0)
                {
                    // found=i;
                    // break;
                    index[count++]=i;
                }
            }
            break;
            case 3:
              while (1)
              {
                //prompt user to enter email id
                printf("Enter email id: ");
                scanf("%s", email);
                    if (!validate_email(email))//valiadate email id
                    {
                       // printf(RED"Invalid email format\n"RESET);
                    }
                    else
                    {
                        break;
                    }
                }

            for(int i=0;i<addressbook->contact_count;i++)
            {
                //compare email id
                if(strcmp(addressbook->contact_details[i].Mail_ID,email)==0)
                {
                    // found=i;
                    // break;
                    index[count++]=i;
                }
            }
            break;
            case 4:
              return Success;
            default:
            printf(RED"Invalid option\n"RESET);
            continue;
        }
        if (count==0)
        {
          printf(RED"Contact not found\n"RESET);
            continue;
        }
        else if(count==1)
        {
            found=index[0];
        }
        else
        {
            //printing matching contacts
            printf(GREEN"Matching Contacts:\n"RESET);
           for (int i=0;i<count;i++)
           {
            int idx=index[i];
            printf("%d. %s | %s | %s\n", i+1,
                addressbook->contact_details[idx].Name,
                addressbook->contact_details[idx].Mobile_number,
                addressbook->contact_details[idx].Mail_ID);
           }
           while(1)
                {
                    int choice;
                    int matched=0;
                    //prompt user to choose mobile number or email
                    printf("\n1.Enter mobile number\n");
                    printf("2.Enter email id\n");
                    printf(YELLOW"Enter choice(1/2): "RESET);
                    scanf("%d",&choice);
                    if(choice==1)
                    {
                        //prompt user to enter mobile number
                        printf("Enter mobile number: ");
                        scanf("%s",mobile);
                        for(int i=0;i<count;i++)
                        {
                            int idx = index[i];
                            //compare mobile number
                            if(strcmp(addressbook->contact_details[idx].Mobile_number, mobile) == 0)
                            {
                                //if found store index value in found
                                found=idx;
                                matched=1;
                                break;
                            }
                        }
                    }
                    else if(choice==2)
                    {
                        //prompt user to enter email id
                        printf("Enter email ID: ");
                        scanf("%s",email);

                        for(int i=0;i<count;i++)
                        {
                            int idx = index[i];
                            //compare email id
                            if(strcmp(addressbook->contact_details[idx].Mail_ID, email) == 0)
                            {
                                //if found store index value in found
                                found=idx;
                                matched=1;
                                break;
                            }
                        }
                    }
                    else
                    {
                        printf(RED"Invalid choice\n"RESET);
                        continue;
                    }  
                    if(matched)
                    {
                        break;
                    }
                    else
                    {
                        //if not matched the print contact not found
                        printf(RED"no contact found.Try again\n"RESET);
                    }
                }
            }
            //printing contact if found

         printf("+-----------------------------------+\n");
         printf(GREEN"|             Contact found         |\n"RESET);
         printf("+-----------------------------------+\n");
         printf("|NAME          : %-19s|\n",addressbook->contact_details[found].Name);
         printf("|MOBILE NUMBER : %-19s|\n",addressbook->contact_details[found].Mobile_number);
         printf("|MAIL ID       : %-19s|\n",addressbook->contact_details[found].Mail_ID);
         printf("+-----------------------------------+\n");
        //deleting
        char choice;
        //asking user to delete contact
        printf(LIGHT_BROWN"Are you sure,Do you want to delete this contact(n/y)??: "RESET);
        scanf(" %c",&choice);
        if(choice=='y'||choice=='Y')
        {
            //if deleted store contact in previous index
            for(int i=found;i<addressbook->contact_count-1;i++)
            {
                addressbook->contact_details[i]=addressbook->contact_details[i+1];
            }
            addressbook->contact_count--;
            printf(GREEN"Contact deleted succcesfully\n"RESET);
        }
        else
        {
            printf(GREEN"Contact not deleted\n"RESET);
        }
    }
}

void list_contacts(AddressBook *addressbook)
{
    if(addressbook->contact_count==0)
    {
        printf(RED"no contact found"RESET);
        return;
    }//printing all the contacts 
    printf(GREEN "\n            CONTACT LIST        \n" RESET);
    for(int i=0;i<addressbook->contact_count;i++)
    {
        printf("+-----------------------------------+\n");
        printf("|NAME          : %-19s|\n",addressbook->contact_details[i].Name);
        printf("|MOBILE_NUMBER : %-19s|\n",addressbook->contact_details[i].Mobile_number);
        printf("|MAIL_ID       : %-19s|\n",addressbook->contact_details[i].Mail_ID);
        printf("+-----------------------------------+\n");
        printf("\n");
    }
}
void save_contacts(AddressBook *addressbook)
{
    FILE *fp=fopen("contacts.txt", "w");

    if(fp==NULL)
    {
        printf("Error opening file\n");
        return;
    }

    //Save contact count 
    fprintf(fp, "#%d\n", addressbook->contact_count);

    //Save contacts 
    for(int i=0;i<addressbook->contact_count;i++)
    {
        fprintf(fp, "%s,%s,%s\n",
            addressbook->contact_details[i].Name,
            addressbook->contact_details[i].Mobile_number,
            addressbook->contact_details[i].Mail_ID);
    }

    fclose(fp);
}
void load_contacts(AddressBook *addressbook)
{
    FILE *fp=fopen("contacts.txt", "r");

    if(fp==NULL)
    {
        addressbook->contact_count = 0;
        return;
    }

    //Read contact count 
    fscanf(fp, "#%d\n", &addressbook->contact_count);

    // Read contacts 
    for(int i=0;i<addressbook->contact_count;i++)
    {
        fscanf(fp, " %50[^,],%11[^,],%50[^\n]\n",
            addressbook->contact_details[i].Name,
            addressbook->contact_details[i].Mobile_number,
            addressbook->contact_details[i].Mail_ID);
    }

    fclose(fp);
}