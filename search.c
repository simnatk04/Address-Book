#include <stdio.h>
#include <string.h>
#include "contact.h"
#include "search.h"

int search_contact(Contact search_arr[], AddressBook *addressBook, int index[])
{
    int search;

    label : printf("\nChoose search method : \n");
    printf("1. Search by name\n");
    printf("2. Search by phone no.\n");
    printf("3. Search by email\n\n");

    scanf("%d", &search);
    if(search < 1 || search > 3)
    {
        printf("\nInvalid choice. Please try again.\n");
        goto label;
    }

    char searchval[50];
    int flag = 0;
    int k = 0;

    if(search == 1)
    {
        printf("\nEnter name to search : ");
        scanf(" %[^\n]", searchval);
        printf("\n");

        for(int i = 0; i < addressBook->contactCount; i++)
        {
            if(strcasestr(addressBook->contacts[i].name, searchval) != NULL)
            {
                search_arr[k] = addressBook->contacts[i];
                index[k] = i;

                flag = 1;
                k++;
            }
        }

        if(flag)
            return k;
        else
            return 0;
    }

    if(search == 2)
    {
        printf("\nEnter phone number to search : ");
        scanf(" %[^\n]", searchval);
        printf("\n");

        for(int i = 0; i < addressBook->contactCount; i++)
        {
            if(strcasestr(addressBook->contacts[i].phone, searchval) != NULL)
            {
                search_arr[k] = addressBook->contacts[i];
                index[k] = i;

                flag = 1;
                k++;
            }
        }

        if(flag)
            return k;
        else
            return 0;
    }

    if(search == 3)
    {
        printf("\nEnter email to search : ");
        scanf(" %[^\n]", searchval);
        printf("\n");

        for(int i = 0; i < addressBook->contactCount; i++)
        {
            if(strcasestr(addressBook->contacts[i].email, searchval) != NULL)
            {
                search_arr[k] = addressBook->contacts[i];
                index[k] = i;

                flag = 1;
                k++;
            }
        }

        if(flag)
            return k;
        else
            return 0;
    }

    return 0;
}

  