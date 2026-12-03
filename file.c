#include <stdio.h>
#include "contact.h"
#include "file.h"


// Save normal contacts
void saveContactsToFile(AddressBook *addressBook)
{
    FILE *fp;
    // Open contacts file for writing
    fp = fopen("contacts.csv", "w");
    if(fp == NULL)
    {
        printf("File not opened\n");
        return;
    }
    fprintf(fp, "Name,Phone,Email\n");

    for(int i = 0; i < addressBook->contactCount; i++)
    {
        fprintf(fp, "%s,%s,%s\n",
                addressBook->contacts[i].name,
                addressBook->contacts[i].phone,
                addressBook->contacts[i].email);
    }
    fclose(fp);
}

// Load normal contacts
void loadContactsFromFile(AddressBook *addressBook)
{
    FILE *fp;
    fp = fopen("contacts.csv", "r");

    if(fp == NULL)
    {
        return;
    }
    // Skip header
    fscanf(fp, "%*[^\n]\n");

    while(addressBook->contactCount < MAX_CONTACTS &&
          fscanf(fp, " %[^,],%[^,],%[^\n]\n",
                 addressBook->contacts[addressBook->contactCount].name,
                 addressBook->contacts[addressBook->contactCount].phone,
                 addressBook->contacts[addressBook->contactCount].email) == 3)
    {
        addressBook->contactCount++;
    }
    fclose(fp);
}

// Save recently modified contacts
void saveModifiedToFile(AddressBook *addressBook)
{
    FILE *fp;
    fp = fopen("modified.csv", "w");
    if(fp == NULL)
    {
        printf("Modified file not opened\n");
        return;
    }
    fprintf(fp, "Name,Phone,Email,ModifiedOrder,ModifiedAction\n");

    // Save modified[] array
    for(int i = 0; i < modifiedCount; i++)
    {
        fprintf(fp, "%s,%s,%s,%d,%s\n",
                modified[i].name,
                modified[i].phone,
                modified[i].email,
                modified[i].modifiedOrder,
                modified[i].modifiedAction);
    }

    fclose(fp);
}

// Load recently modified contacts
void loadModifiedFromFile()
{
    FILE *fp;
    fp = fopen("modified.csv", "r");
    if(fp == NULL)
    {
        return;
    }
    modifiedCount = 0;
    modificationNumber = 0;
    // Skip header
    fscanf(fp, "%*[^\n]\n");
    while(modifiedCount < MAX_MODIFIED &&
          fscanf(fp, " %[^,],%[^,],%[^,],%d,%[^\n]\n",
                 modified[modifiedCount].name,
                 modified[modifiedCount].phone,
                 modified[modifiedCount].email,
                 &modified[modifiedCount].modifiedOrder,
                 modified[modifiedCount].modifiedAction) == 5)
    {
        if(modified[modifiedCount].modifiedOrder > modificationNumber)
        {
            modificationNumber =
                modified[modifiedCount].modifiedOrder;
        }
        modifiedCount++;
    }
    fclose(fp);
}
// Save deleted contacts
void saveTrashToFile()
{
    FILE *fp;
    fp = fopen("trash.csv", "w");
    if(fp == NULL)
    {
        printf("Trash file not opened\n");
        return;
    }
    fprintf(fp, "Name,Phone,Email\n");
    for(int i = 0; i < trashCount; i++)
    {
        fprintf(fp, "%s,%s,%s\n",
                trash[i].name,
                trash[i].phone,
                trash[i].email);
    }
    fclose(fp);
}
// Load deleted contacts
void loadTrashFromFile()
{
    FILE *fp;
    fp = fopen("trash.csv", "r");
    if(fp == NULL)
    {
        return;
    }
    trashCount = 0;
    // Skip header
    fscanf(fp, "%*[^\n]\n");
    while(trashCount < MAX_TRASH &&
          fscanf(fp, " %[^,],%[^,],%[^\n]\n",
                 trash[trashCount].name,
                 trash[trashCount].phone,
                 trash[trashCount].email) == 3)
    {
        trashCount++;
    }
    fclose(fp);
}