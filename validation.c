#include"contact.h" 
#include<stdio.h>
#include<string.h>
#include<ctype.h>  // for isalpha, isdigit, isalnum
#include<stdlib.h>
#define RED   "\033[0;31m"
#define GREEN "\033[0;32m"
#define RESET "\033[0m"
int validate_name(char *name)
{
    for(int i=0;name[i]!='\0';i++)
    {
        //checking the name if it consist only letters and space
        if(!isalpha(name[i])&&name[i]!=' ')
        {
            printf(RED "Invalid: Name can contain only alphabets and spaces.\n" RESET);
            return Failure;
        }
    }
    return Success;
}
int validate_mobile(char *mobile)
{
    int len=strlen(mobile);
    for(int i=0;i<len;i++)
    {
        //checking mobile number if it concist only digits
        if(!isdigit(mobile[i]))
        {
          printf(RED "Invalid: Mobile must contain only digits.\n" RESET);
          return Failure;
        }
    }
    //checking whether the mobile number starts with 6,7,8,9
    if(mobile[0]<'6'||mobile[0]>'9')
    {
     printf(RED "Invalid: Mobile must start with 6, 7, 8, or 9.\n" RESET);
     return Failure;
    }
    //checking mobile number has only 10 digits
    if(len!=10)
    {
     printf(RED "Invalid: Mobile must be exactly 10 digits.\n" RESET);
     return Failure;
    }
    return Success;
}
int check_duplicate_mobile(AddressBook *addressbook, char *mobile)
 {
    //checking whether the number exists
     for(int i=0;i<addressbook->contact_count;i++)
     {
         if(strcmp(addressbook->contact_details[i].Mobile_number,mobile)==0)
             return Success;
     }
     return Failure;
 }
int validate_email(char *email) 
{
    int at=0,at_pos=-1;
    int len=strlen(email);
    for(int i=0;email[i]!='\0';i++) 
    {
        char c=email[i];
        // Uppercase check
        if(isupper(c))
        {
            printf(RED "Invalid: Uppercase letters are not allowed.\n" RESET);
            return Failure;
        }
        // Allowed characters check
        if(!(islower(c)||isdigit(c)||c=='_'||c=='-'||c=='.'||c=='@'))
        {
            printf(RED "Invalid: Special character '%c' is not allowed.\n" RESET, c);
            return Failure;
        }
        // Count @
        if(c=='@')
        {
            at++;
            at_pos=i;
        }
    }
    // Check @ existence
    if(at==0)
    {
        printf(RED "Invalid: Email must contain '@'.\n" RESET);
        return Failure;
    }
    if(at>1)
    {
        printf(RED "Invalid: Only one '@' is allowed.\n" RESET);
        return Failure;
    }
    // Check position before @
    if(at_pos<1)
    {
        printf(RED "Invalid: Email should contain characters before '@'.\n" RESET);
        return Failure;
    }
    // Now check .com
    if(len<5||strcmp(email+len-4,".com")!=0)
    {
        printf(RED "Invalid: Email must end with '.com'.\n" RESET);
        return Failure;
    }
    // Domain must exist between @ and .com
    if(at_pos+1>=len-4)
    {
        printf(RED "Invalid: Domain name missing between '@' and '.com'.\n" RESET);
        return Failure;
    }

    // Domain must contain only letters
    for(int i=at_pos+1;i<len-4;i++)
    {
        if(!isalpha(email[i]))
        {
            printf(RED "Invalid: Domain must contain only letters.\n" RESET);
            return Failure;
        }
    }

    return Success;
}
 int check_duplicate_email(AddressBook *addressbook, char *email)
 {
     for (int i=0;i<addressbook->contact_count; i++)
     {
         if (strcmp(addressbook->contact_details[i].Mail_ID, email) == 0)
             return Success;
     }
     return Failure;
 }
