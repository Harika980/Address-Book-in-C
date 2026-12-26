#ifndef CONTACT_H
#define CONTACT_H
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define RESET   "\033[0m" 
#define MAX_CONTACTS 100

typedef struct {
    char name[50];
    char phone[11];
    char email[50];
} Contact;

typedef struct {
    Contact contacts[MAX_CONTACTS];
    int contactCount;
} AddressBook;

void createContact(AddressBook *addressBook);
int searchContact(AddressBook *addressBook);
void editContact(AddressBook *addressBook);
void deleteContact(AddressBook *addressBook);
void listContacts(AddressBook *addressBook, int sortCriteria);
void loadContacts(AddressBook *AddresBook);
void saveContacts(AddressBook *addressBook);

#endif
