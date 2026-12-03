#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"
#include <ctype.h>
#include <unistd.h>

// Store deleted contacts
Contact trash[MAX_TRASH];
int trashCount = 0;

// Store recently modified contacts
Contact modified[MAX_MODIFIED];
int modifiedCount = 0;

// Keep track of modification order
int modificationNumber = 0;

void listContacts(AddressBook *addressBook, int sortCriteria)
{
    int choice;

    while(1)
    {
        printf("\n--- Sort Contacts By ---\n");
        printf("1. Name\n");
        printf("2. Phone\n");
        printf("3. Email\n");
        printf("4. No Sorting\n");
        printf("Enter your choice: ");

        choice = getInteger();

        if(choice >= 1 && choice <= 4)
        {
            break;
        }

        printf("Invalid choice!\n");
    }

    if(choice == 4)
    {
        showProgress("Loading Contacts...");

        printf("\n--- Contact List ---\n");
        printf("No\tName\t\tPhone\t\tEmail\n");
        printf("-----------------------------------------------\n");

        for(int i = 0; i < addressBook->contactCount; i++)
        {
            printf("%-4d %-20s %-15s %-30s\n",i + 1,
                    addressBook->contacts[i].name,
                    addressBook->contacts[i].phone,
                    addressBook->contacts[i].email);
        }
    }
    else
    {
        AddressBook temp;

        temp.contactCount = addressBook->contactCount;

        // Make a copy so original order is not changed
        for(int i = 0; i < addressBook->contactCount; i++)
        {
            temp.contacts[i] = addressBook->contacts[i];
        }

        if(choice == 1)
        {
            sortByName(&temp);
        }
        else if(choice == 2)
        {
            sortByPhone(&temp);
        }
        else if(choice == 3)
        {
            sortByEmail(&temp);
        }

        showProgress("Loading Contacts...");

        printf("\n--- Contact List ---\n");
        printf("No\tName\t\tPhone\t\tEmail\n");
        printf("-----------------------------------------------\n");

        for(int i = 0; i < temp.contactCount; i++)
        {
            printf("%d.\t%s\t%s\t%s\n",
                   i + 1,
                   temp.contacts[i].name,
                   temp.contacts[i].phone,
                   temp.contacts[i].email);
        }
    }

    printf("\nPress Enter to continue...");
    getchar();

    showProgress("Returning to Main Menu...");
}

void initialize(AddressBook *addressBook)
{
    // Start with no contacts
    addressBook->contactCount = 0;

    // Load contacts from files
    loadContactsFromFile(addressBook);
    loadModifiedFromFile();
    loadTrashFromFile();
}

void saveAndExit(AddressBook *addressBook)
{
    saveContactsToFile(addressBook);
    saveModifiedToFile(addressBook);
    saveTrashToFile();

    exit(EXIT_SUCCESS);
}

/* Add or update contact in recently modified list */
void updateModified(Contact *contact)
{
    // Check whether contact already exists
    for(int i = 0; i < modifiedCount; i++)
    {
        if(strcmp(modified[i].phone, contact->phone) == 0)
        {
            modified[i] = *contact;
            return;
        }
    }

    // Add new contact
    if(modifiedCount < MAX_MODIFIED)
    {
        modified[modifiedCount] = *contact;
        modifiedCount++;
    }
}

void createContact(AddressBook *addressBook)
{
    char name_create[20];
    char phone_create[16];
    char email_create[50];
    int choice;

    // Check whether address book is full
    if(addressBook->contactCount >= MAX_CONTACTS)
    {
        printf("\nAddress Book is full.\n");
        return;
    }

    while(1)
    {
        printf("\n====================================\n");
        printf("          CREATE CONTACT\n");
        printf("====================================\n");

        // Get contact name
        if(getName(name_create) == 0)
        {
            showProgress("Returning to Main Menu...");
            return;
        }

        // Get contact phone number
        if(getPhone(addressBook, phone_create, -1) == 0)
        {
            showProgress("Returning to Main Menu...");
            return;
        }

        // Get contact email
        if(getEmail(addressBook, email_create, -1) == 0)
        {
            showProgress("Returning to Main Menu...");
            return;
        }

        while(1)
        {
            // Show entered details
            printf("\n====================================\n");
            printf("          CONTACT DETAILS\n");
            printf("====================================\n");

            printf("Name  : %s\n", name_create);
            printf("Phone : %s\n", phone_create);
            printf("Email : %s\n", email_create);

            printf("\n------------------------------------\n");
            printf("1. Create Contact\n");
            printf("2. Change Details\n");
            printf("3. Cancel\n");
            printf("------------------------------------\n");
            printf("Enter your choice : ");

            choice = getInteger();

            if(choice < 1 || choice > 3)
            {
                printf("Invalid choice!\n");
                continue;
            }

            break;
        }

        if(choice == 1)
        {
            int index = addressBook->contactCount;

            // Save contact details
            strcpy(addressBook->contacts[index].name, name_create);
            strcpy(addressBook->contacts[index].phone, phone_create);
            strcpy(addressBook->contacts[index].email, email_create);

            // Mark address book as modified
            isModified = 1;

            // Update modification details
            modificationNumber++;

            addressBook->contacts[index].modifiedOrder =
                modificationNumber;

            strcpy(addressBook->contacts[index].modifiedAction,
                   "Created");

            // Increase contact count
            addressBook->contactCount++;

            // Add contact to recently modified list
            updateModified(&addressBook->contacts[index]);

            showProgress("Creating Contact...");

            printf("\nContact created successfully.\n");

            return;
        }
        else if(choice == 2)
        {
            // Change details before creating
            changeDetails(addressBook,
                          name_create,
                          phone_create,
                          email_create);
        }
        else if(choice == 3)
        {
            printf("\nContact creation cancelled.\n");
            return;
        }
    }
}
// Search contacts based on name, phone or email
int searchContact(AddressBook *addressBook)
{
    char search[50];
    int choice;
    int result[MAX_CONTACTS];
    int count;
    int selected;

    while(1)
    {
        printf("\n====================================\n");
        printf("          SEARCH CONTACT\n");
        printf("====================================\n");

        printf("1. Search by Name\n");
        printf("2. Search by Phone Number\n");
        printf("3. Search by Email\n");
        printf("4. Back\n");

        printf("------------------------------------\n");
        printf("Enter your choice : ");

        choice = getInteger();

        if(choice < 1 || choice > 4)
        {
            printf("Invalid choice!\n");
            continue;
        }

        if(choice == 4)
        {
            showProgress("Returning to Main Menu...");
            return -1;
        }

        printf("Enter search value : ");
        scanf(" %[^\n]", search);

        while(getchar() != '\n');

        // Finding matching contacts
        count = findContacts(addressBook, search, choice, result);

        if(count == 0)
        {
            printf("\nContact Not Found.\n");

            while(1)
            {
                printf("\n1. Try Again\n");
                printf("2. Back\n");
                printf("Enter your choice : ");

                selected = getInteger();

                if(selected == 1)
                {
                    break;
                }
                else if(selected == 2)
                {
                    showProgress("Returning to Main Menu...");
                    return -1;
                }
                else
                {
                    printf("Invalid choice!\n");
                }
            }

            continue;
        }

        while(1)
        {
            // Display matching contacts
            printf("\n========== CONTACTS FOUND ==========\n");

            for(int i = 0; i < count; i++)
            {
                printf("\n%d.\n", i + 1);

                printf("Name  : %s\n",
                       addressBook->contacts[result[i]].name);

                printf("Phone : %s\n",
                       addressBook->contacts[result[i]].phone);

                printf("Email : %s\n",
                       addressBook->contacts[result[i]].email);
            }

            printf("\n%d. Back\n", count + 1);

            printf("\nEnter which contact you want : ");

            selected = getInteger();

            if(selected == count + 1)
            {
                return -1;
            }

            if(selected < 1 || selected > count)
            {
                printf("Invalid selection!\n");
                continue;
            }

            while(1)
            {
                printf("\nIs this your contact?\n");
                printf("1. Yes\n");
                printf("2. Back\n");
                printf("Enter your choice : ");

                choice = getInteger();

                if(choice < 1 || choice > 2)
                {
                    printf("Invalid choice!\n");
                    continue;
                }

                break;
            }

            if(choice == 1)
            {
                // Return selected contact index
                return result[selected - 1];
            }

            if(choice == 2)
            {
                return -1;
            }
        }
    }
}


void editContact(AddressBook *addressBook)
{
    int index;
    int choice;
    int another;

    char name_edit[20];
    char phone_edit[16];
    char email_edit[50];

    // Search and select contact
    index = searchContact(addressBook);

    if(index == -1)
    {
        return;
    }

    while(1)
    {
        // Display selected contact
        printf("\n========== SELECTED CONTACT ==========\n");

        printf("Name  : %s\n",
               addressBook->contacts[index].name);

        printf("Phone : %s\n",
               addressBook->contacts[index].phone);

        printf("Email : %s\n",
               addressBook->contacts[index].email);

        while(1)
        {
            printf("\n========== EDIT CONTACT ==========\n");
            printf("1. Name\n");
            printf("2. Phone\n");
            printf("3. Email\n");
            printf("4. All\n");
            printf("5. Cancel\n");

            printf("Enter your choice : ");

            choice = getInteger();

            if(choice < 1 || choice > 5)
            {
                printf("Invalid choice!\n");
                continue;
            }

            break;
        }

        switch(choice)
        {
            case 1:

                // Get new name
                if(getName(name_edit) == 0)
                {
                    return;
                }

                // Update name
                strcpy(addressBook->contacts[index].name,
                       name_edit);

                // Update modified details
                modificationNumber++;

                addressBook->contacts[index].modifiedOrder =
                    modificationNumber;

                strcpy(addressBook->contacts[index].modifiedAction,
                       "Edited Name");

                // Update recently modified list
                updateModified(&addressBook->contacts[index]);

                printf("\nName updated successfully.\n");

                isModified = 1;

                break;


            case 2:

                // Get new phone number
                if(getPhone(addressBook,
                            phone_edit,
                            index) == 0)
                {
                    return;
                }

                // Update phone number
                strcpy(addressBook->contacts[index].phone,
                       phone_edit);

                // Update modified details
                modificationNumber++;

                addressBook->contacts[index].modifiedOrder =
                    modificationNumber;

                strcpy(addressBook->contacts[index].modifiedAction,
                       "Edited Phone");

                // Update recently modified list
                updateModified(&addressBook->contacts[index]);

                printf("\nPhone updated successfully.\n");

                isModified = 1;

                break;


            case 3:

                // Get new email
                if(getEmail(addressBook,
                            email_edit,
                            index) == 0)
                {
                    return;
                }

                // Update email
                strcpy(addressBook->contacts[index].email,
                       email_edit);

                // Update modified details
                modificationNumber++;

                addressBook->contacts[index].modifiedOrder =
                    modificationNumber;

                strcpy(addressBook->contacts[index].modifiedAction,
                       "Edited Email");

                // Update recently modified list
                updateModified(&addressBook->contacts[index]);

                isModified = 1;

                printf("\nEmail updated successfully.\n");

                break;


            case 4:

                // Get all new details
                if(getName(name_edit) == 0)
                {
                    return;
                }

                if(getPhone(addressBook,
                            phone_edit,
                            index) == 0)
                {
                    return;
                }

                if(getEmail(addressBook,
                            email_edit,
                            index) == 0)
                {
                    return;
                }

                // Update all details
                strcpy(addressBook->contacts[index].name,
                       name_edit);

                strcpy(addressBook->contacts[index].phone,
                       phone_edit);

                strcpy(addressBook->contacts[index].email,
                       email_edit);

                // Update modified details
                modificationNumber++;

                addressBook->contacts[index].modifiedOrder =
                    modificationNumber;

                strcpy(addressBook->contacts[index].modifiedAction,
                       "Edited All");

                // Update recently modified list
                updateModified(&addressBook->contacts[index]);

                isModified = 1;

                printf("\nAll details updated successfully.\n");

                break;


            case 5:

                // Cancel editing
                printf("\nEdit cancelled.\n");

                return;
        }

        // Ask whether user wants to edit another detail
        if(choice >= 1 && choice <= 4)
        {
            while(1)
            {
                printf("\nDo you want to edit another detail?\n");
                printf("1. Yes\n");
                printf("2. No\n");
                printf("Enter your choice : ");

                another = getInteger();

                if(another < 1 || another > 2)
                {
                    printf("Invalid choice!\n");
                    continue;
                }

                break;
            }

            if(another == 2)
            {
                return;
            }
        }
    }
}

void deleteContact(AddressBook *addressBook)
{
    int index;
    int choice;
    int another;

    while(1)
    {
        index = searchContact(addressBook);

        if(index == -1)
        {
            return;
        }

        printf("\n========== SELECTED CONTACT ==========\n");

        printf("Name  : %s\n",
               addressBook->contacts[index].name);

        printf("Phone : %s\n",
               addressBook->contacts[index].phone);

        printf("Email : %s\n",
               addressBook->contacts[index].email);

        while(1)
        {
            printf("\nAre you sure you want to delete?\n");
            printf("1. Yes\n");
            printf("2. No\n");
            printf("Enter your choice : ");

            choice = getInteger();

            if(choice < 1 || choice > 2)
            {
                printf("Invalid choice!\n");
                continue;
            }

            break;
        }

        if(choice == 2)
        {
            return;
        }

        // Check whether trash is full
        if(trashCount >= MAX_TRASH)
        {
            printf("\nTrash is full. Contact cannot be deleted.\n");
            return;
        }

        // Move contact to trash
        trash[trashCount] = addressBook->contacts[index];

        trashCount++;

        // Shift contacts after deletion
        for(int i = index;
            i < addressBook->contactCount - 1;
            i++)
        {
            addressBook->contacts[i] =
                addressBook->contacts[i + 1];
        }

        // Decrease contact count
        addressBook->contactCount--;

        isModified = 1;

        showProgress("Deleting Contact...");

        printf("\nContact deleted successfully.\n");

        if(addressBook->contactCount == 0)
        {
            printf("\nNo contacts available.\n");
            return;
        }

        while(1)
        {
            printf("\nDo you want to delete another contact?\n");
            printf("1. Yes\n");
            printf("2. No\n");
            printf("Enter your choice : ");

            another = getInteger();

            if(another < 1 || another > 2)
            {
                printf("Invalid choice!\n");
                continue;
            }

            break;
        }

        if(another == 2)
        {
            return;
        }
    }
}

void showProgress(const char message[])
{
    for(int i = 0; i <= 100; i++)
    {
        printf("%s %d%%\r", message, i);

        fflush(stdout);

        usleep(8000);
    }

    printf("                                      \r");

    fflush(stdout);
}
// Sort contacts by name
void sortByName(AddressBook *addressBook)
{
    for(int i = 0;
        i < addressBook->contactCount - 1;
        i++)
    {
        for(int j = 0;
            j < addressBook->contactCount - i - 1;
            j++)
        {
            if(strcmp(addressBook->contacts[j].name,
                      addressBook->contacts[j + 1].name) > 0)
            {
                Contact temp;

                temp = addressBook->contacts[j];

                addressBook->contacts[j] =
                    addressBook->contacts[j + 1];

                addressBook->contacts[j + 1] =
                    temp;
            }
        }
    }
}
// Sort contacts by phone number
void sortByPhone(AddressBook *addressBook)
{
    for(int i = 0;
        i < addressBook->contactCount - 1;
        i++)
    {
        for(int j = 0;
            j < addressBook->contactCount - i - 1;
            j++)
        {
            if(strcmp(addressBook->contacts[j].phone,
                      addressBook->contacts[j + 1].phone) > 0)
            {
                Contact temp;

                temp = addressBook->contacts[j];

                addressBook->contacts[j] =
                    addressBook->contacts[j + 1];

                addressBook->contacts[j + 1] =
                    temp;
            }
        }
    }
}
// Sort contacts by email
void sortByEmail(AddressBook *addressBook)
{
    for(int i = 0;
        i < addressBook->contactCount - 1;
        i++)
    {
        for(int j = 0;
            j < addressBook->contactCount - i - 1;
            j++)
        {
            if(strcmp(addressBook->contacts[j].email,
                      addressBook->contacts[j + 1].email) > 0)
            {
                Contact temp;

                temp = addressBook->contacts[j];

                addressBook->contacts[j] =
                    addressBook->contacts[j + 1];

                addressBook->contacts[j + 1] =
                    temp;
            }
        }
    }
}
//get name form user
int getName(char name[])
{
    int choice;

    while(1)
    {
        printf("Enter Name : ");

        scanf(" %[^\n]", name);

        getchar();

        showProgress("Validating Name....");

        if(validateName(name))
        {
            return 1;
        }

        while(1)
        {
            printf("\nInvalid name.\n");
            printf("1. Try Again\n");
            printf("2. Back\n");
            printf("Enter your choice : ");

            choice = getInteger();

            if(choice < 1 || choice > 2)
            {
                printf("Invalid choice!\n");
                continue;
            }

            break;
        }

        if(choice == 2)
        {
            return 0;
        }
    }
}
//get phone form user
int getPhone(AddressBook *addressBook,
             char phone[],
             int index)
{
    int choice;

    while(1)
    {
        printf("Enter Phone Number : ");

        scanf(" %[^\n]", phone);

        getchar();

        showProgress("Validating Phone....");

        if(validatePhone(phone))
        {
            if(phoneExists(addressBook, phone, index))
            {
                printf("\nPhone number already exists.\n");
            }
            else
            {
                return 1;
            }
        }
        else
        {
            printf("\nInvalid number.\n");
        }

        while(1)
        {
            printf("\n1. Try Again\n");
            printf("2. Back\n");
            printf("Enter your choice : ");

            choice = getInteger();

            if(choice < 1 || choice > 2)
            {
                printf("Invalid choice!\n");
                continue;
            }

            break;
        }

        if(choice == 2)
        {
            return 0;
        }
    }
}
//get email form user
int getEmail(AddressBook *addressBook,
             char email[],
             int index)
{
    int choice;

    while(1)
    {
        printf("Enter Mail id : ");

        scanf(" %[^\n]", email);

        getchar();

        showProgress("Validating Email....");

        if(validateEmail(email))
        {
            if(emailExists(addressBook, email, index))
            {
                printf("\nEmail already exists.\n");
            }
            else
            {
                return 1;
            }
        }
        else
        {
            printf("\nInvalid Mail.\n");
        }

        while(1)
        {
            printf("\n1. Try Again\n");
            printf("2. Back\n");
            printf("Enter your choice : ");

            choice = getInteger();

            if(choice < 1 || choice > 2)
            {
                printf("Invalid choice!\n");
                continue;
            }

            break;
        }

        if(choice == 2)
        {
            return 0;
        }
    }
}
// Validate contact name
int validateName(char name[])
{
    int i;

    if(name[0] == '\0')
    {
        return 0;
    }

    for(i = 0; name[i] != '\0'; i++)
    {
        // Only alphabet and space allowed
        if(!isalpha(name[i]) && name[i] != ' ')
        {
            return 0;
        }

        // Two spaces together not allowed
        if(name[i] == ' ' && name[i + 1] == ' ')
        {
            return 0;
        }
    }

    return 1;
}
// Validate contact phone number
int validatePhone(char phone[])
{
    int count = 0;

    for(int i = 0; phone[i] != '\0'; i++)
    {
        count++;

        // + is allowed only at first position
        if(phone[i] == '+' && i == 0)
        {
            continue;
        }

        if(phone[i] < '0' || phone[i] > '9')
        {
            return 0;
        }
    }

    // Normal 10 digit number
    if(count == 10)
    {
        if(phone[0] < '6' || phone[0] > '9')
        {
            return 0;
        }
    }

    // +91 followed by 10 digits
    else if(count == 13)
    {
        if(phone[0] != '+' ||
           phone[1] != '9' ||
           phone[2] != '1')
        {
            return 0;
        }

        if(phone[3] < '6' || phone[3] > '9')
        {
            return 0;
        }
    }
    else
    {
        return 0;
    }

    return 1;
}
// Validate contact email
int validateEmail(char email[])
{
    int i;
    int len = strlen(email);

    int at = 0;
    int dot = 0;

    int at_pos = -1;
    int dot_pos = -1;

    if(len < 6 || len > 30)
    {
        return 0;
    }

    for(i = 0; email[i] != '\0'; i++)
    {
        if(!isalpha(email[i]) &&
           !isdigit(email[i]) &&
           email[i] != '@' &&
           email[i] != '.')
        {
            return 0;
        }

        if(email[i] == '@')
        {
            at++;
            at_pos = i;
        }

        if(email[i] == '.')
        {
            dot++;
            dot_pos = i;
        }
    }

    // Only one @ and one dot allowed
    if(at != 1 || dot != 1)
    {
        return 0;
    }

    // @ cannot be first
    if(at_pos == 0)
    {
        return 0;
    }

    // Dot must come after @
    if(dot_pos < at_pos)
    {
        return 0;
    }

    // Dot cannot come immediately after @
    if(dot_pos == at_pos + 1)
    {
        return 0;
    }

    // Dot cannot be last
    if(dot_pos == len - 1)
    {
        return 0;
    }

    // Convert email to lowercase
    for(i = 0; email[i] != '\0'; i++)
    {
        email[i] = tolower(email[i]);
    }

    return 1;
}
// Check whether phone number already exists
int phoneExists(AddressBook *addressBook,
                char phone[],
                int index)
{
    for(int i = 0;
        i < addressBook->contactCount;
        i++)
    {
        // Skip current contact during edit
        if(i == index)
        {
            continue;
        }

        if(strcmp(phone,
                  addressBook->contacts[i].phone) == 0)
        {
            return 1;
        }
    }

    return 0;
}
// Check whether email already exists
int emailExists(AddressBook *addressBook,
                char email[],
                int index)
{
    for(int i = 0;
        i < addressBook->contactCount;
        i++)
    {
        // Skip current contact during edit
        if(i == index)
        {
            continue;
        }

        if(strcmp(email,
                  addressBook->contacts[i].email) == 0)
        {
            return 1;
        }
    }

    return 0;
}

void changeDetails(AddressBook *addressBook,
                   char name[],
                   char phone[],
                   char email[])
{
    int choice;

    while(1)
    {
        printf("\n--- Change Details ---\n");
        printf("1. Name\n");
        printf("2. Phone\n");
        printf("3. Email\n");
        printf("4. All\n");
        printf("5. Back\n");

        printf("Enter your choice : ");

        choice = getInteger();

        if(choice < 1 || choice > 5)
        {
            printf("Invalid choice!\n");
            continue;
        }

        switch(choice)
        {
            case 1:

                if(getName(name) == 1)
                {
                    printf("\nName changed successfully.\n");
                }

                return;


            case 2:

                if(getPhone(addressBook,
                            phone,
                            -1) == 1)
                {
                    printf("\nPhone changed successfully.\n");
                }

                return;


            case 3:

                if(getEmail(addressBook,
                            email,
                            -1) == 1)
                {
                    printf("\nEmail changed successfully.\n");
                }

                return;


            case 4:

                if(getName(name) == 0)
                {
                    return;
                }

                if(getPhone(addressBook,
                            phone,
                            -1) == 0)
                {
                    return;
                }

                if(getEmail(addressBook,
                            email,
                            -1) == 0)
                {
                    return;
                }

                printf("\nAll details changed successfully.\n");

                return;


            case 5:

                return;
        }
    }
}
// Find all matching contacts
int findContacts(AddressBook *addressBook,char search[],int choice,int result[])
{
    char searchLower[50];
    char nameLower[20];
    char emailLower[50];

    strcpy(searchLower, search);

    // Convert search value to lowercase
    for(int i = 0;
        searchLower[i] != '\0';
        i++)
    {
        searchLower[i] = tolower(searchLower[i]);
    }

    int count = 0;

    if(choice == 1)
    {
        if(strlen(search) < 3)
        {
            printf("\nEnter minimum 3 characters for name search.\n");
            return 0;
        }
    }
    else if(choice == 2)
    {
        if(strlen(search) < 6)
        {
            printf("\nEnter minimum 6 digits for phone search.\n");
            return 0;
        }

        for(int j = 0;
            search[j] != '\0';
            j++)
        {
            if(search[j] < '0' ||
               search[j] > '9')
            {
                printf("\nEnter only digits for phone search.\n");
                return 0;
            }
        }
    }
    else if(choice == 3)
    {
        if(strlen(search) < 5)
        {
            printf("\nEnter minimum 5 characters for email search.\n");
            return 0;
        }
    }

    for(int i = 0;
        i < addressBook->contactCount;
        i++)
    {
        // Convert contact name and email to lowercase
        strcpy(nameLower,
               addressBook->contacts[i].name);

        strcpy(emailLower,
               addressBook->contacts[i].email);

        for(int j = 0;
            nameLower[j] != '\0';
            j++)
        {
            nameLower[j] = tolower(nameLower[j]);
        }

        for(int j = 0;
            emailLower[j] != '\0';
            j++)
        {
            emailLower[j] = tolower(emailLower[j]);
        }

        if(choice == 1)
        {
            if(strstr(nameLower,
                      searchLower) != NULL)
            {
                result[count] = i;
                count++;
            }
        }
        else if(choice == 2)
        {
            if(strstr(addressBook->contacts[i].phone,
                      search) != NULL)
            {
                result[count] = i;
                count++;
            }
        }
        else if(choice == 3)
        {
            if(strstr(emailLower,
                      searchLower) != NULL)
            {
                result[count] = i;
                count++;
            }
        }
    }

    return count;
}

int getInteger()
{
    int choice;

    while(1)
    {
        if(scanf("%d", &choice) == 1)
        {
            while(getchar() != '\n');

            return choice;
        }

        printf("Invalid input. Please enter a number: ");

        // Remove wrong input
        while(getchar() != '\n');
    }
}


void trashMenu(AddressBook *addressBook)
{
    int choice;

    while(1)
    {
        printf("\n========== TRASH ==========\n");
        printf("1. View Deleted Contacts\n");
        printf("2. Restore Contact\n");
        printf("3. Permanently Delete\n");
        printf("4. Empty Trash\n");
        printf("5. Back\n");

        printf("Enter your choice : ");

        choice = getInteger();

        switch(choice)
        {
            case 1:
                viewTrash();
                break;

            case 2:
                restoreContact(addressBook);
                break;

            case 3:
                permanentlyDelete();
                break;

            case 4:
                emptyTrash();
                break;

            case 5:
                return;

            default:
                printf("Invalid choice!\n");
        }
    }
}


void viewTrash()
{
    if(trashCount == 0)
    {
        printf("\nTrash is empty.\n");
        return;
    }

    printf("\nDeleted Contacts\n");

    for(int i = 0;
        i < trashCount;
        i++)
    {
        printf("\n%d. %-15s %-15s %-25s",
               i + 1,
               trash[i].name,
               trash[i].phone,
               trash[i].email);
    }

    printf("\n");
}


void restoreContact(AddressBook *addressBook)
{
    int choice;

    if(trashCount == 0)
    {
        printf("\nTrash is empty.\n");
        return;
    }

    printf("\nDeleted Contacts\n");

    for(int i = 0;
        i < trashCount;
        i++)
    {
        printf("%d. %-15s %-15s %-25s\n",
               i + 1,
               trash[i].name,
               trash[i].phone,
               trash[i].email);
    }

    printf("%d. Back\n", trashCount + 1);

    printf("Enter contact to restore : ");

    choice = getInteger();

    if(choice == trashCount + 1)
    {
        return;
    }

    if(choice < 1 || choice > trashCount)
    {
        printf("Invalid choice!\n");
        return;
    }

    // Check whether address book is full
    if(addressBook->contactCount >= MAX_CONTACTS)
    {
        printf("\nAddress Book is full.\n");
        return;
    }

    // Restore contact to address book
    addressBook->contacts[addressBook->contactCount] =
        trash[choice - 1];

    addressBook->contactCount++;

    // Remove contact from trash
    for(int i = choice - 1;
        i < trashCount - 1;
        i++)
    {
        trash[i] = trash[i + 1];
    }

    trashCount--;

    isModified = 1;

    printf("\nContact restored successfully.\n");
}


void permanentlyDelete()
{
    int choice;

    if(trashCount == 0)
    {
        printf("\nTrash is empty.\n");
        return;
    }

    printf("\nDeleted Contacts\n");

    for(int i = 0;
        i < trashCount;
        i++)
    {
        printf("%d. %-15s %-15s %-25s\n",
               i + 1,
               trash[i].name,
               trash[i].phone,
               trash[i].email);
    }

    printf("%d. Back\n", trashCount + 1);

    printf("Enter contact to permanently delete : ");

    choice = getInteger();

    if(choice == trashCount + 1)
    {
        return;
    }

    if(choice < 1 || choice > trashCount)
    {
        printf("Invalid choice!\n");
        return;
    }

    // Shift contacts after deletion
    for(int i = choice - 1;
        i < trashCount - 1;
        i++)
    {
        trash[i] = trash[i + 1];
    }

    // Decrease trash count
    trashCount--;

    isModified = 1;

    printf("\nContact permanently deleted.\n");
}


void emptyTrash()
{
    int choice;

    if(trashCount == 0)
    {
        printf("\nTrash is already empty.\n");
        return;
    }

    printf("\nAre you sure you want to empty the trash?\n");
    printf("1. Yes\n");
    printf("2. No\n");
    printf("Enter your choice : ");

    choice = getInteger();

    if(choice == 1)
    {
        trashCount = 0;

        isModified = 1;

        printf("\nTrash emptied successfully.\n");
    }
    else if(choice == 2)
    {
        printf("\nCancelled.\n");
    }
    else
    {
        printf("\nInvalid choice!\n");
    }
}

void recentlyModified(AddressBook *addressBook)
{
    Contact temp;

    if(modifiedCount == 0)
    {
        printf("\nNo recently modified contacts.\n");
        return;
    }

    // Sort modified contacts by latest modification
    for(int i = 0;
        i < modifiedCount - 1;
        i++)
    {
        for(int j = 0;
            j < modifiedCount - i - 1;
            j++)
        {
            if(modified[j].modifiedOrder <
               modified[j + 1].modifiedOrder)
            {
                temp = modified[j];

                modified[j] = modified[j + 1];

                modified[j + 1] = temp;
            }
        }
    }

    printf("\n========== RECENTLY MODIFIED CONTACTS ==========\n");

    for(int i = 0;
        i < modifiedCount;
        i++)
    {
        printf("\n%d. %-15s %-15s %-25s %s",
               i + 1,
               modified[i].name,
               modified[i].phone,
               modified[i].email,
               modified[i].modifiedAction);
    }

    printf("\n");
}