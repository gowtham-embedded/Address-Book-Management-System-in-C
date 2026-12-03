#ifndef CONTACT_H
#define CONTACT_H
// Maximum number of contacts
#define MAX_CONTACTS 100
// Maximum number of modified contacts
#define MAX_MODIFIED 100
// Maximum number of deleted contacts
#define MAX_TRASH 100

// Used to track whether any changes are made in the address book
extern int isModified;

// Store contact details
typedef struct {
    char name[20];
    char phone[16];
    char email[50];
    // Store modification order
    int modifiedOrder;
    // Store modification type
    char modifiedAction[20];
} Contact;
// Store all contacts
typedef struct {
    Contact contacts[100];
    int contactCount;
} AddressBook;

// Global variables used by Trash
extern Contact trash[MAX_TRASH];
extern int trashCount;

// Global variables used by Recently Modified
extern Contact modified[MAX_MODIFIED];
extern int modifiedCount;
extern int modificationNumber;

void createContact(AddressBook *addressBook);
int searchContact(AddressBook *addressBook);
void editContact(AddressBook *addressBook);
void deleteContact(AddressBook *addressBook);
void listContacts(AddressBook *addressBook, int sortCriteria);
void initialize(AddressBook *addressBook);
void saveContactsToFile(AddressBook *AddressBook);

// Display loading
void showProgress(const char message[]);
// Get an integer input from the user
int getInteger();

// Sort contacts by name,phone,email
void sortByName(AddressBook *addressBook);
void sortByPhone(AddressBook *addressBook);
void sortByEmail(AddressBook *addressBook);

// Get and validate contact name,phone,email
int getName(char name[]);
int getPhone(AddressBook *addressBook, char phone[], int index);
int getEmail(AddressBook *addressBook, char email[], int index);
int validateName(char name[]);
int validatePhone(char phone[]);
int validateEmail(char email[]);

// Check whether phone number and email already exists
int phoneExists(AddressBook *addressBook,char phone[],int index);
int emailExists(AddressBook *addressBook,char email[],int index);

// Confirm contact details before creating
int confirmContact(char name[],char phone[],char email[]);

// Change contact details
void changeDetails(AddressBook *addressBook, char name[], char phone[], char email[]);

// Find contacts based on name, phone or email
int findContacts(AddressBook *addressBook, char search[], int choice, int result[]);
void recentlyModified(AddressBook *addressBook);
void trashMenu(AddressBook *addressBook);
void viewTrash();
void restoreContact(AddressBook *addressBook);
void permanentlyDelete();
void emptyTrash();

void saveModifiedToFile(AddressBook *addressBook);
void loadModifiedFromFile();
void saveTrashToFile();
void loadTrashFromFile();

#endif
