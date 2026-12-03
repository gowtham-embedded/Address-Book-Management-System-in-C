#include <stdio.h>
#include "contact.h"
#include "file.h"
// Track whether there are unsaved changes
int isModified;

int main() {
    int choice;
    AddressBook addressBook;
    initialize(&addressBook); // Initialize the address book

    // Show total contacts
    printf("\nTotal Contacts : %d / %d\n",addressBook.contactCount, MAX_CONTACTS);
    do {
         // Display main menu
        printf("\nAddress Book Menu:\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
        printf("6. Recently Modified Contacts\n");
        printf("7. Trash\n");
    	printf("8. Save & Exit\n");
        printf("9. Exit\n");
        printf("Enter your choice: ");
        // Get choice from user
        choice = getInteger();
         // Check whether the choice is valid
         if(choice < 1 || choice > 9)
        {
            printf("Invalid choice!\n");
            continue;
        }
        
        switch (choice) {
            case 1:
                // Create a new contact
                showProgress("Opening Create Contact...");
                createContact(&addressBook);
                break;
            case 2:
                // Search for a contact
                showProgress("Opening Search Contact...");
                searchContact(&addressBook);
                break;
            case 3:
                // Edit an existing contact
                showProgress("Opening Edit Contact...");
                editContact(&addressBook);
                break;
            case 4:
                // Delete a contact
                showProgress("Opening Delete Contact...");
                deleteContact(&addressBook);
                break;
            case 5:
                // Display all contacts
                showProgress("Opening Contact List...");          
                listContacts(&addressBook, 1);
                break;
            case 6:
                // Display recently modified contacts
                recentlyModified(&addressBook);
                break;
            case 7:
                // Open Trash menu
                trashMenu(&addressBook);
                break;
            case 8:
                // Save all data before exiting
                saveContactsToFile(&addressBook);
                saveModifiedToFile(&addressBook);
                saveTrashToFile();
                showProgress("Saving and Exiting...");
                printf("\nContacts saved and Address Book exited successfully.\n");
                break;
            case 9:
            {
                int select;

                // Check whether there are unsaved changes
                if(isModified == 1)
                {
                    printf("\nYou have unsaved changes.\n");
                    printf("Are you sure you want to exit without saving?\n");
                    printf("1. Yes\n");
                    printf("2. No\n");
                    printf("Enter your choice : ");

                    while(1)
                    {
                        select = getInteger();

                        if(select == 1)
                        {
                            showProgress("Exiting Address Book...");
                            printf("\nAddress Book exited successfully.\n");
                            break;
                        }
                        else if(select == 2)
                        {
                            printf("\nExit cancelled.\n");
                            choice = 0;
                            break;
                        }
                        else
                        {
                            printf("Invalid choice!\n");
                            printf("Enter your choice : ");
                            continue;
                        }
                    }
                }
                else
                {
                    // No unsaved changes, so exit directly
                    showProgress("Exiting Address Book...");
                    printf("\nAddress Book exited successfully.\n");
                }

                break;
            }
            default:
                printf("Invalid choice. Please try again.\n");
            }
        } while(choice != 8 && choice != 9);
           return 0;
}
