#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "validate.h"
#include "search.h"


void listContacts(AddressBook *addressBook, int sortCriteria) 
{
    for(int i = 0; i < addressBook->contactCount-1; i++)
    {
        Contact temp;
        for(int j = 0; j < addressBook->contactCount-i-1; j++)
        {
            if(strcasecmp(addressBook->contacts[j].name,addressBook->contacts[j+1].name)> 0)
            {

                temp=addressBook->contacts[j];
                addressBook->contacts[j]=addressBook->contacts[j+1];
                addressBook->contacts[j+1]=temp;
        }
        }
        
    }

    printf("\n");
    
    for(int i = 0; i < addressBook->contactCount; i++)
    {
        printf("%-20s %-20s %-20s\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
    }

    
}

void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
   // populateAddressBook(addressBook);
    
    loadContactsFromFile(addressBook);
}


void saveAndExit(AddressBook *addressBook) {
    printf("\nSaving and exiting from addressbook.\n");
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}


void createContact(AddressBook *addressBook)
{
    int ret;

    label1 : printf("\nEnter name : ");
    scanf(" %[^\n]", addressBook->contacts[addressBook->contactCount].name);
    ret = validate_name(addressBook->contacts[addressBook->contactCount].name);
    if(ret)
    printf("Name added successfully.\n");
    else
    {
        printf("Invalid name. Please try again.\n");
        goto label1;
        return;
    }


    label2 : printf("\nEnter mobile number : ");
    scanf(" %[^\n]", addressBook->contacts[addressBook->contactCount].phone);
    ret = validate_phone(addressBook->contacts[addressBook->contactCount].phone, addressBook, -1);
    if(ret == -1)
    {
        printf("Phone number already exist!\nPlease emter a different mobile number again.\n");
        goto label2;
    }
    
    else if(ret == 1)
    {
        printf("Phone number added successfully.\n");
    }
    else
    {
        printf("Invalid phone number. Please try again.\n");
        goto label2;
        return;
    }


    label3 : printf("\nEnter email id : ");
    scanf(" %[^\n]", addressBook->contacts[addressBook->contactCount].email);
    ret = validate_email(addressBook->contacts[addressBook->contactCount].email, addressBook, -1);
    if(ret == -1)
    {
        printf("Email id already exists!\nPlease enter a different email id again.\n");
        goto label3;
    }
    else if(ret)
    printf("Email id added successfully.\n");
    else
    {
        printf("Invalid email id. Please try again.\n");
        goto label3;
        return;
    }

    printf("\nContact created successfully.\n");
    addressBook->contactCount++;
}

void searchContact(AddressBook *addressBook) 
{
    Contact search_arr[50];
    int index[100];

    int ret = search_contact(search_arr, addressBook, index);

    if(ret)
    {
        for(int i = 0; i < ret; i++)
        {
            printf("%s %s %s\n", search_arr[i].name, search_arr[i].phone, search_arr[i].email);
        }
    }
    else
    {
        printf("Contact not found.\n");
    }
    
}

void editContact(AddressBook *addressBook)
{
	/* Define the logic for Editcontact */
    Contact search_arr[50];
    int index[100];
    int select;
    int ret;

    printf("\nSearch contact to be edited.\n");
    ret = search_contact(search_arr, addressBook, index);

    if(ret)
    {
        printf("\n");
        for(int i = 0; i < ret; i++)
        {
            printf("%d %s %s %s\n", i + 1, search_arr[i].name, search_arr[i].phone, search_arr[i].email);
        }
    }
    else
    {
        printf("\nContact not found.\n");
        return;
    }

    label : printf("\nSelect the contact to edit : ");
    scanf("%d", &select);

    if(select < 1 || select > ret)
    {
        printf("\nInvalid selection. Please try again.\n");
        goto label;
    }

    int edit = index[select - 1];

    int choice;

    label0 : printf("\nChoose what is to be edited : \n");
    printf("1. Name\n");
    printf("2. Phone no.\n");
    printf("3. Email\n");
    scanf("%d", &choice);

    if(choice < 1 || choice > 3)
    {
        printf("\nInvalid selection. Please try again.\n");
        goto label0;
    }
   

    if(choice == 1)
    {
        label1 : printf("\nEnter new name : ");
        scanf(" %[^\n]", addressBook->contacts[edit].name);

        ret = validate_name(addressBook->contacts[edit].name);

        if(ret)
        {
            printf("Name updated successfully.\n");
            return;
        }
        else
        {
            printf("Invalid name. Please try again.\n");
            goto label1;
        }
    }

    if(choice == 2)
    {
        char new_phone[50];
        label2 : printf("\nEnter new mobile number : ");
        scanf(" %[^\n]", new_phone);

        ret = validate_phone(new_phone, addressBook, edit);

        if(ret == -1)
        {
            printf("Phone number already exist!\nPlease enter a different mobile number.\n");
            goto label2;
        }
        else if(ret == 1)
        {
            strcpy(addressBook->contacts[edit].phone, new_phone);
            printf("Phone number updated successfully.\n");
            return;
        }
        else
        {
            printf("Invalid phone number. Please try again.\n");
            goto label2;
        }
    }

    if(choice == 3)
    {
        char new_email[50];
        label3 : printf("\nEnter new email id : ");
        scanf(" %[^\n]", new_email);

        ret = validate_email(new_email, addressBook, edit);

        if(ret == -1)
        {
           printf("Email id already exists!\nPlease enter a different email id.\n");
           goto label3;
        } 
        else if(ret == 1)
        {
          strcpy(addressBook->contacts[edit].email, new_email);
          printf("Email id updated successfully.\n");
          return;
        }
        else
        {
           printf("Invalid email id. Please try again.\n");
           goto label3;
        }
}

    
}

void deleteContact(AddressBook *addressBook)
{
	/* Define the logic for deletecontact */
    Contact search_arr[50];
    int index[100];
    int select;
    int del;

    printf("\nSearch the contact to be deleted.\n");
    int ret = search_contact(search_arr, addressBook, index);

    if(ret)
    {
        for(int i = 0; i < ret; i++)
        {
            printf("%d %s %s %s\n", i + 1, search_arr[i].name, search_arr[i].phone, search_arr[i].email);
        }

        label : printf("\nSelect the contact to delete : ");
        scanf("%d", &select);
        if(select < 1 || select > ret)
        {
            printf("\nInvalid selection. Please select again.\n");
            goto label;
        }

        del = index[select - 1];

        for(int i = del; i < addressBook->contactCount-1; i++)
        {
           addressBook->contacts[i] = addressBook->contacts[i+1];
        }
        addressBook->contactCount--;
        printf("\nContact deleted successfully.\n");
    }
    else
    {
        printf("\nContact not found.\n");
    }
}
