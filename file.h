#ifndef FILE_H
#define FILE_H

#include "contact.h"

void saveContactsToFile(AddressBook *addressBook);
void loadContactsFromFile(AddressBook *addressBook);

void saveModifiedToFile(AddressBook *addressBook);
void loadModifiedFromFile();

void saveTrashToFile();
void loadTrashFromFile();

#endif
