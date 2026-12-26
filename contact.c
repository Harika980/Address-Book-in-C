#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "contact.h"
//load files
void loadContacts(AddressBook *addressBook)
{
	FILE *fptr = fopen("database.csv","r");
	if(fptr == NULL)
	{
		printf(RED "Error could not open\n" RESET);
		return;
	}
	int i = addressBook->contactCount;
	while(fscanf(fptr, "%[^,],%[^,],%[^\n]\n",
				addressBook->contacts[i].name,
				addressBook->contacts[i].phone,
				addressBook->contacts[i].email)!=EOF)
	{
		i++;
		addressBook->contactCount++;
	}
	fclose(fptr);
}
//save files
void saveContacts(AddressBook *addressBook)
{
	FILE *fptr = fopen("database.csv","w");
	if(fptr == NULL)
	{
		printf(RED "Error couldnt open\n" RESET);
		return;
	}
	for(int i = 0; i < addressBook->contactCount; i++)
	{
		fprintf(fptr,"%s,%s,%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
	}
	fclose(fptr);
}
//step 1 - display menu
//step 2 - choose choice 1.sort by name 2.sort by mobile num 3.sort by mail_id
//step 3 -if choice is - 1 sort the name using bubble sort (alphabetic order)
//step 4 sort 4 - if choice is - 2 sort the mobile num using ascending order
//step 5 sort 5 - if choice -3 sort the mail_id using bubble sorting (alphabetic order)
//step 6 - display all after sorting

void listContacts(AddressBook *addressBook, int sortChoice)
{
	int i, j;
	Contact temp;

	for(i = 0; i < addressBook->contactCount - 1; i++)
	{
		for(j = 0; j < addressBook->contactCount - i - 1; j++)
		{
			if(sortChoice == 1)
			{
				if(strcmp(addressBook->contacts[j].name,addressBook->contacts[j + 1].name) > 0)//comparing
				{
					temp = addressBook->contacts[j];
					addressBook->contacts[j] = addressBook->contacts[j + 1];
					addressBook->contacts[j + 1] = temp;//swapping
				}
			}

			else if(sortChoice == 2)
			{
				if(strcmp(addressBook->contacts[j].phone,addressBook->contacts[j + 1].phone) > 0)
				{
					temp = addressBook->contacts[j];
					addressBook->contacts[j] = addressBook->contacts[j + 1];
					addressBook->contacts[j + 1] = temp;
				}
			}

			else if(sortChoice == 3)
			{
				if(strcmp(addressBook->contacts[j].email,addressBook->contacts[j + 1].email) > 0)
				{
					temp = addressBook->contacts[j];
					addressBook->contacts[j] = addressBook->contacts[j + 1];
					addressBook->contacts[j + 1] = temp;
				}
			}
		}
	}

	printf("\nAddress Book Contacts:\n");

	for(i = 0; i < addressBook->contactCount; i++)
	{
		printf("\nContact %d\n", i + 1);
		printf("Name: %s\n", addressBook->contacts[i].name);
		printf("Mobile: %s\n", addressBook->contacts[i].phone);
		printf("Email: %s\n", addressBook->contacts[i].email);
	}
}
int validate_name(char user_name[])
{
	int i;
	int count = 0;

	for(i = 0; user_name[i] != '\0'; i++)
	{
		if(isalpha(user_name[i]))//check alphabet or not
		{
			count++;
		}
		else if(user_name[i] != ' ')
		{
			return 0;
		}
	}
	if(count > 0)
	{
		return 1;
	}

	return 0;
}
int validate_mobile(char mobile_num[])
{
	int i;
	if(mobile_num[0] < '6' || mobile_num[0] > '9')//checking starting num between 6 to 9
	{
		return 0;
	}

	if(strlen(mobile_num) != 10)//len should be 10
	{
		return 0;
	}

	if(mobile_num[0] == '0')//first num should not be zero
	{
		return 0;
	}

	for(i = 0; mobile_num[i] != '\0'; i++)
	{
		if(!isdigit(mobile_num[i]))
		{
			return 0;
		}
	}
	return 1;

}
int validate_mail_id(char mail_id[])
{
	int i = 0, count = 0, special_char = 0;

	while(mail_id[i])
	{
		if(islower(mail_id[i]) || isdigit(mail_id[i]))//lowercase or digit
		{
			count++;
		}

		if(mail_id[i] == '@')
		{
			special_char++;

			if(special_char  > 1 || i == 0)
			{
				return 0;
			}
		}

		if(isupper(mail_id[i]) || mail_id[i] == ' ')
		{
			return 0;
		}

		i++;
	}

	if(count > 0 && special_char == 1 && strstr(mail_id, ".com"))
	{
		return 1;
	}
	else
	{
		return 0;
	}
}

void createContact(AddressBook *AddressBook)
{
	/* Define the logic to create a Contacts */

	//step - 1
	//read name

	//step 2 
	//validate it 
	//if valid - then store in structure and go to mobile
	//if not valid go to step 1 and read again(step 1)


	//step 3
	//read mobile

	//step - 4 validate the mobile num
	//if valid - then store in structure and go to mail id
	//if not valid go to mobile and read again (step 3)

	//step - 5
	//read email_id

	//step 6 - validate the mail

	//if valid - then store in struct and go to step 7
	//if not go to step 5

	//step 7 - increment contact count , print success msg
	int flag;
	int count = 0;

	if(AddressBook->contactCount == MAX_CONTACTS)
	{
		printf("Addressbook is filled\n");
		return;
	}
	else
	{
		char user_name[50];
		printf("enter the name: " );
		scanf(" %[^\n]", user_name);

		do
		{
			flag = 0;

			if(validate_name(user_name))
			{
				strcpy(AddressBook->contacts[AddressBook->contactCount].name, user_name);
				break;
			}
			else
			{
				printf("Enter the valid name: ");
				scanf(" %[^\n]", user_name);
				flag = 1;
			}

		}while(flag == 1);

		char mobile_num[11];
		printf("Enter the mobile number: ");
		scanf(" %[^\n]", mobile_num);

		do
		{
			flag = 0;
			int duplicate = 0;

			if(validate_mobile(mobile_num))
			{
				for(int i = 0; i < AddressBook->contactCount; i++)
				{
					if(strcmp(AddressBook->contacts[i].phone, mobile_num) == 0)//comparing if mobile_num existed or not
					{
						duplicate = 1;
						break;
					}
				}

				if(duplicate == 1)
				{
					printf(RED "Given mobile num already exist\n" RESET);
					printf("Enter mobile number again: ");
					scanf(" %[^\n]", mobile_num);
					flag = 1;
				}
				else
				{
					strcpy(AddressBook->contacts[AddressBook->contactCount].phone, mobile_num);//copying if mobile_num not existed
					break;
				}
			}
			else
			{
				printf("Enter a valid moile number: ");
				scanf(" %[^\n]", mobile_num);
				flag = 1;
			}

		}while(flag == 1);

		char mail_id[50];
		printf("Enter your mail_id: ");
		scanf(" %[^\n]", mail_id);

		do
		{
			flag = 0;

			if(validate_mail_id(mail_id))
			{
				int duplicate = 0;

				for(int i = 0; i < AddressBook->contactCount; i++)
				{
					if(strcmp(AddressBook->contacts[i].email, mail_id) == 0)
					{
						duplicate = 1;
						break;
					}
				}

				if(duplicate == 1)
				{
					printf(RED "Email already exist\n" RESET);
					printf("Enter email again: ");
					scanf(" %[^\n]", mail_id);
					flag = 1;
				}
				else
				{
					strcpy(AddressBook->contacts[AddressBook->contactCount].email, mail_id);
					break;
				}
			}
			else
			{
				printf("Enter correct email: ");
				scanf(" %[^\n]", mail_id);
				flag = 1;
			}

		}while(flag == 1);
	}

	AddressBook->contactCount++;
	printf(GREEN "Contact created successfully\n" RESET);
}
// Define the logic for search //
//step 1 - display menu select choice 
//1 - search by name
//2 - search by mobile
//3 - search by mail_id	 step 				

int searchContact(AddressBook *addressBook)
{
	int option;
	int i;
	int flag = 0;
	int index = -1;
	int ch;

	char search_name[50];
	char search_mobile_num[11];
	char search_mail_id[50];

	printf("\n1. Search by name\n");
	printf("2. Search by mobile\n");
	printf("3. Search by mail_id\n");
	printf("4. Exit\n");

	printf("Enter the choice: ");

	if(scanf("%d", &option) != 1)
	{
		while((ch = getchar()) != '\n' && ch != EOF);

		printf(RED "Invalid choice!\n" RESET);
		return -1;
	}


	while((ch = getchar()) != '\n' && ch != EOF);

	switch(option)
	{
		case 1:

			printf("Search using name: ");
			scanf(" %[^\n]", search_name);

			for(i = 0; i < addressBook->contactCount; i++)
			{
				if(strncasecmp(addressBook->contacts[i].name,search_name, strlen(search_name)) == 0)
				{
					printf(GREEN "\nContact found!\n" RESET);

					printf("Name: %s\n", addressBook->contacts[i].name);
					printf("Mobile: %s\n", addressBook->contacts[i].phone);
					printf("Email: %s\n", addressBook->contacts[i].email);

					flag = 1;

					if(index == -1)
					{
						index = i;
					}
				}
			}
			break;

		case 2:

			printf("Search using mobile: ");
			scanf(" %[^\n]", search_mobile_num);

			for(i = 0; i < addressBook->contactCount; i++)
			{
				if(strstr(addressBook->contacts[i].phone, search_mobile_num) != NULL)
				{
					printf("\nContact found!\n");

					printf("Name: %s\n", addressBook->contacts[i].name);
					printf("Mobile: %s\n", addressBook->contacts[i].phone);
					printf("Email: %s\n", addressBook->contacts[i].email);

					flag = 1;

					if(index == -1)
					{
						index = i;
					}
				}
			}
			break;

		case 3:

			printf("Search using mail_id: ");
			scanf(" %[^\n]", search_mail_id);

			for(i = 0; i < addressBook->contactCount; i++)
			{
				if(strstr(addressBook->contacts[i].email,search_mail_id) != NULL)
				{
					printf(GREEN "\nContact found!\n" RESET);

					printf("Name: %s\n", addressBook->contacts[i].name);
					printf("Mobile: %s\n", addressBook->contacts[i].phone);
					printf("Email: %s\n", addressBook->contacts[i].email);

					flag = 1;

					if(index == -1)
					{
						index = i;
					}
				}
			}
			break;

		case 4:
			return -1;

		default:
			printf(RED "Invalid choice!\n" RESET);
			return -1;
	}

	if(flag == 0)
	{
		printf(RED "Contact not found\n" RESET);
		return -1;
	}

	return index;
}

/* Define the logic for Editcontact */
//step 1 - 
//Step 2- function call to search contact
//step 3 - entire choice - 1
//read name  validated it 
//if valid - update the name in the structure
//if not - if not ask for repeat
//if  repeat - go to step 3
//else - go to step 4
//update edited name


void editContact(AddressBook *addressBook)
{
	int choice, edit_choice, repeat;
	int i, count = 0, selected, index = -1;
	int same_count = 0;
	int ch;

	char search[50];
	char new_name[50];
	char new_mobile[11];
	char new_mail_id[50];

	printf("\nSearch Contact\n");
	printf("1. Search by name\n");
	printf("2. Search by mobile number\n");
	printf("3. Search by email\n");
	printf("4. Exit\n");

	printf("Enter your choice: ");

	if(scanf("%d", &choice) != 1)
	{
		while((ch = getchar()) != '\n' && ch != EOF);
		printf(RED "Invalid choice!\n" RESET);
		return;
	}

	while((ch = getchar()) != '\n' && ch != EOF);

	if(choice == 4)
		return;

	if(choice < 1 || choice > 3)
	{
		printf(RED "Invalid choice!\n" RESET);
		return;
	}

	switch(choice)
	{
		case 1:
			printf("Search using name: ");
			break;

		case 2:
			printf("Search using mobile number: ");
			break;

		case 3:
			printf("Search using mail_id: ");
			break;
	}

	scanf(" %[^\n]", search);

	for(i = 0; i < addressBook->contactCount; i++)
	{
		int same = 0;

		switch(choice)
		{
			case 1:
				if(strlen(search) > 0 && strncasecmp(addressBook->contacts[i].name, search, strlen(search)) == 0)
				{
					same = 1;
				}
				break;

			case 2:
				if(strstr(addressBook->contacts[i].phone, search) != NULL)
				{
					same = 1;
				}
				break;

			case 3:
				if(strstr(addressBook->contacts[i].email, search) != NULL)
				{
					same = 1;
				}
				break;
		}

		if(same)
		{
			count++;

			printf(GREEN "\nContact %d found!\n" RESET, count);
			printf("Name: %s\n", addressBook->contacts[i].name);
			printf("Mobile: %s\n", addressBook->contacts[i].phone);
			printf("Email: %s\n", addressBook->contacts[i].email);
		}
	}

	if(count == 0)
	{
		printf(RED "\nContact not found!\n" RESET);
		return;
	}

	printf("\nEnter contact number to edit (1 to %d): ", count);

	if(scanf("%d", &selected) != 1)
	{
		while((ch = getchar()) != '\n' && ch != EOF);
		printf(RED "Invalid selection!\n" RESET);
		return;
	}

	while((ch = getchar()) != '\n' && ch != EOF);

	if(selected < 1 || selected > count)
	{
		printf(RED "Invalid selection!\n" RESET);
		return;
	}

	for(i = 0; i < addressBook->contactCount; i++)
	{
		int same = 0;

		switch(choice)
		{
			case 1:
				if(strncasecmp(addressBook->contacts[i].name, search, strlen(search)) == 0)
					same = 1;
				break;

			case 2:
				if(strstr(addressBook->contacts[i].phone, search) != NULL)
					same = 1;
				break;

			case 3:
				if(strstr(addressBook->contacts[i].email, search) != NULL)
					same = 1;
				break;
		}

		if(same)
		{
			same_count++;

			if(same_count == selected)
			{
				index = i;
				break;
			}
		}
	}

	if(index == -1)
	{
		printf(RED "Contact not found!\n" RESET);
		return;
	}
	printf("\nSelected Contact:\n");

	printf("Name: %s\n", addressBook->contacts[index].name);
	printf("Mobile: %s\n", addressBook->contacts[index].phone);
	printf("Email: %s\n", addressBook->contacts[index].email);

	printf("\nUpdate Menu\n");
	printf("1. Update name\n");
	printf("2. Update mobile number\n");
	printf("3. Update email\n");
	printf("4. Exit\n");

	printf("Enter your choice: ");

	if(scanf("%d", &edit_choice) != 1)
	{
		while((ch = getchar()) != '\n' && ch != EOF);
		printf(RED "Invalid choice!\n"RESET);
		return;
	}

	while((ch = getchar()) != '\n' && ch != EOF);

	switch(edit_choice)
	{
		case 1:

			do
			{
				printf("Enter new name: ");
				scanf(" %49[^\n]", new_name);

				if(validate_name(new_name))
				{
					strcpy(addressBook->contacts[index].name, new_name);
					printf(GREEN "Name updated successfully!\n"RESET);
					break;
				}
				else
				{
					printf("Invalid name!\n");
					printf("1. Re-enter\n");
					printf("2. Exit\n");

					if(scanf("%d", &repeat) != 1)
					{
						while((ch = getchar()) != '\n' && ch != EOF);
						printf(RED "Invalid choice!\n"RESET);
						return;
					}

					while((ch = getchar()) != '\n' && ch != EOF);

					if(repeat != 1 && repeat != 2)
					{
						printf(RED "Invalid choice!\n"RESET);
						return;
					}
				}

			} while(repeat == 1);

			break;

		case 2:

			do
			{
				printf("Enter new mobile number: ");
				scanf(" %[^\n]", new_mobile);

				if(validate_mobile(new_mobile))
				{
					strcpy(addressBook->contacts[index].phone, new_mobile);
					printf(GREEN "Mobile updated successfully!\n" RESET);
					break;
				}
				else
				{
					printf("Invalid mobile number!\n");
					printf("1. Re-enter\n");
					printf("2. Exit\n");

					if(scanf("%d", &repeat) != 1)
					{
						while((ch = getchar()) != '\n' && ch != EOF);
						printf(RED "Invalid choice!\n"RESET);
						return;
					}

					while((ch = getchar()) != '\n' && ch != EOF);

					if(repeat != 1 && repeat != 2)
					{
						printf(RED "Invalid choice!\n" RESET);
						return;
					}
				}

			} while(repeat == 1);

			break;

		case 3:

			do
			{
				printf("Enter new email: ");
				scanf(" %[^\n]", new_mail_id);

				if(validate_mail_id(new_mail_id))
				{
					strcpy(addressBook->contacts[index].email, new_mail_id);
					printf(GREEN "Email updated successfully!\n" RESET);
					break;
				}
				else
				{
					printf("Invalid email!\n");
					printf("1. Re-enter\n");
					printf("2. Exit\n");

					if(scanf("%d", &repeat) != 1)
					{
						while((ch = getchar()) != '\n' && ch != EOF);
						printf(RED "Invalid choice!\n"RESET);
						return;
					}

					while((ch = getchar()) != '\n' && ch != EOF);

					if(repeat != 1 && repeat != 2)
					{
						printf(RED "Invalid choice!\n" RESET);
						return;
					}
				}

			} while(repeat == 1);

			break;

		case 4:
			return;

		default:
			printf(RED "Invalid choice!\n" RESET);
			return;
	}

	// Step 10: Display updated contact

	printf(GREEN "\nUpdated Contact Details:\n"RESET);

	printf("Name: %s\n", addressBook->contacts[index].name);
	printf("Mobile: %s\n", addressBook->contacts[index].phone);
	printf("Email: %s\n", addressBook->contacts[index].email);
}
//Define the logic for deletecontact 
//step 1 - call the function search contact 
//if it present return search contact
//if not ask for repeat 
//if repeat - go to step 1
void deleteContact(AddressBook *addressBook)
{
	int index = -1, i;
	int option, count = 0;
	int selected, match_count = 0;
	int confirm;
	int ch;

	char search[50];

	printf("\nSearch Contact\n");
	printf("1. Search by name\n");
	printf("2. Search by mobile\n");
	printf("3. Search by mail_id\n");
	printf("4. Exit\n");

	printf("Enter the choice: ");

	if(scanf("%d", &option) != 1)
	{
		while((ch = getchar()) != '\n' && ch != EOF);
		printf(RED "Invalid choice!\n" RESET);
		return;
	}

	while((ch = getchar()) != '\n' && ch != EOF);

	if(option == 4)
		return;

	if(option < 1 || option > 3)
	{
		printf(RED "Invalid choice!\n" RESET);
		return;
	}
	switch(option)
	{
		case 1:
			printf("Search using name: ");
			break;

		case 2:
			printf("Search using mobile number: ");
			break;

		case 3:
			printf("Search using mail_id: ");
			break;
	}

	scanf(" %[^\n]", search);

	for(i = 0; i < addressBook->contactCount; i++)
	{
		int flag = 0;

		switch(option)
		{
			case 1:
				if(strncasecmp(addressBook->contacts[i].name,
							search, strlen(search)) == 0)
					flag = 1;
				break;

			case 2:
				if(strstr(addressBook->contacts[i].phone, search) != NULL)
					flag = 1;
				break;

			case 3:
				if(strstr(addressBook->contacts[i].email, search) != NULL)
					flag = 1;
				break;
		}

		if(flag == 1)
		{
			count++;

			printf("\nContact %d:\n", count);
			printf("Name: %s\n", addressBook->contacts[i].name);
			printf("Mobile: %s\n", addressBook->contacts[i].phone);
			printf("Email: %s\n", addressBook->contacts[i].email);
		}
	}

	if(count == 0)
	{
		printf(RED "Contact not found!\n" RESET);
		return;
	}

	printf("\nEnter serial number to delete: ");

	if(scanf("%d", &selected) != 1)
	{
		while((ch = getchar()) != '\n' && ch != EOF);
		printf(RED "Invalid serial number!\n" RESET);
		return;
	}

	while((ch = getchar()) != '\n' && ch != EOF);

	if(selected < 1 || selected > count)
	{
		printf(RED "Invalid serial number!\n" RESET);
		return;
	}

	for(i = 0; i < addressBook->contactCount; i++)
	{
		int flag = 0;

		switch(option)
		{
			case 1:
				if(strncasecmp(addressBook->contacts[i].name,
							search, strlen(search)) == 0)
					flag = 1;
				break;

			case 2:
				if(strstr(addressBook->contacts[i].phone, search) != NULL)
					flag = 1;
				break;

			case 3:
				if(strstr(addressBook->contacts[i].email, search) != NULL)
					flag = 1;
				break;
		}

		if(flag == 1)
		{
			match_count++;

			if(match_count == selected)
			{
				index = i;
				break;
			}
		}
	}

	if(index == -1)
	{
		printf(RED "Contact not found!\n" RESET);
		return;
	}
	printf("\nContact to be deleted:\n");
	printf("Name: %s\n", addressBook->contacts[index].name);
	printf("Mobile: %s\n", addressBook->contacts[index].phone);
	printf("Email: %s\n", addressBook->contacts[index].email);

	printf("\nAre you sure you want to delete?\n");
	printf("1. Yes\n");
	printf("2. No\n");
	printf("Enter your choice: ");

	if(scanf("%d", &confirm) != 1)
	{
		while((ch = getchar()) != '\n' && ch != EOF);
		printf(RED "Invalid choice!\n"RESET);
		return;
	}

	while((ch = getchar()) != '\n' && ch != EOF);

	if(confirm == 2)
	{
		printf("Deletion cancelled!\n");
		return;
	}

	if(confirm != 1)
	{
		printf(RED "Invalid choice!\n" RESET);
		return;
	}

	for(i = index; i < addressBook->contactCount - 1; i++)
	{
		addressBook->contacts[i] = addressBook->contacts[i + 1];
	}

	addressBook->contactCount--;

	printf(GREEN "\nContact deleted successfully.\n"RESET);
	printf("Count = %d\n", addressBook->contactCount);
}



