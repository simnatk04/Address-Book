#include <stdio.h>
#include <string.h>
#include "validate.h"
#include "contact.h"


int validate_name(char *name)
{
    int flag;
    while(*name)
    {
        flag = 1;

        if((*name>='A' && *name<='Z') || (*name>='a' && *name<='z') || *name==' ')
        name++;

        else
        return 0;
    }
    return 1;
}


int validate_phone(char phone[], AddressBook *addressBook, int edit)
{
    int count=0;
    char *ptr = phone;

    if(*ptr == '+')
    ptr++;

    while(*ptr)
    {
        if(*ptr >= '0' && *ptr <= '9')
        {
            count++;
            ptr++;
        }
        else
        {
            return 0;
        }
    }

    if(count!=12)
    return 0;

    char *new_phone = phone;

    if(phone[0] == '+')
    new_phone = phone + 1;

    for(int i = 0; i < addressBook->contactCount; i++)
    {
       char *stored_phone = addressBook->contacts[i].phone;

       if(edit == i)
       continue;

       if(stored_phone[0] == '+')
       stored_phone = stored_phone + 1;

       if(strcmp(new_phone, stored_phone) == 0)
       return -1;
    }

    return 1;
}

int validate_email(char email[], AddressBook *addressBook, int edit)
{
    int count = 0, at_count = 0, dot_count = 0;
    char *ptr = email;

    char *at_position = NULL;
    char *dot_position = NULL;

    if(*ptr == '@' || *ptr == '.')
    return 0;

    while(*ptr)
    {
        if((*ptr>='a' && *ptr<='z') || (*ptr >= '0' && *ptr <= '9') || *ptr=='@' || *ptr=='.')
        {
            if(*ptr == '@')
            {
                at_position = ptr;
                at_count++;
                if(at_count > 1)
                return 0;
            }

            if(*ptr == '.')
            {
                dot_position = ptr;
                dot_count++;
                if(dot_count > 1)
                return 0;
            }

            count++;
            ptr++;
        }
        else
        return 0;
    }
    
    if(count < 8 || at_count == 0 || dot_count == 0)
    return 0;

    if(at_position > dot_position || dot_position == at_position + 1 || '.' == email[count - 1])
    return 0;

   for(int i = 0; i < addressBook->contactCount; i++)
   {
      if(edit == i)
      continue;
    
      if(strcmp(email, addressBook->contacts[i].email) == 0)
      return -1;
   }

    return 1;

}