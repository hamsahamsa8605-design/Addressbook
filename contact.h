#ifndef CONTACT_H
#define CONTACT_H

// Structures for the Fields
typedef struct Contact_data
{
    char Name[32];
    char Mobile_number[11];
    char Mail_ID[35];

} Contacts;

// Structures foe the Contact deatils
typedef struct AddressBook_Data
{
    // Array of structures for the Fields sturucture
    Contacts contact_details[100];
    // To keep the track no of contact count
    int contact_count;
} AddressBook;

typedef enum Status_info
{
    Failure,
    Success,
} Status;

// Function declarations 

Status create_contact(AddressBook *);
Status search_contacts(AddressBook *);
Status edit_contact(AddressBook *);
Status delete_contact(AddressBook *);
void list_contacts(AddressBook *);
void save_contacts(AddressBook *);
void load_contacts(AddressBook *);
// Function declarations 

//Validation functions 

int validate_name(char *name);
int validate_mobile(char *mobile);
int validate_email(char *email);
//duplicate validation
int check_duplicate_mobile(AddressBook *addressbook, char *mobile);
int check_duplicate_email(AddressBook *addressbook, char *email);

#endif
// CONTACT_H
// CONTACT_H