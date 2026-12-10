#ifndef VALIDATE_H
#define VALIDATE_H

#include "contact.h"

int validate_name(char name[]);
int validate_phone(char phone[], AddressBook *addressBook, int edit);
int validate_email(char email[], AddressBook *addressBook, int edit);

#endif