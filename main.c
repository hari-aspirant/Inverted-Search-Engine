/*

Name of Author: HARI HARA GANESH A
Project Name: Inverted search
Date of SUbmission : 09/12/2026
Project Requirement: Data Structures

*/
#include "header.h"
int main(int argc, char *argv[])
{
    file *head = NULL;
    hash arr[SIZE];
    char word[100];
    char backup[100];
    int choice;

    // File validation condition
    if (validate_files(argc, argv, &head) == FAILURE)
        return FAILURE;

    // Get backup filename
    printf("Enter the backup file name: ");

    if (scanf("%s", backup) != 1)
        return FAILURE;

    // Validate backup extension
    if (validate_extension(backup) == FAILURE)
        return FAILURE;

    // Initialize hash table
    initialize_hash_table(arr);

    // Update database from backup
    if (update_database(arr, &head, backup) == FAILURE)
    {
        printf("ERROR: Backup update failed\n");
        return FAILURE;
    }

    printf("\nRemaining Files:\n");
    display_list(head);

    // Create database
    if (create_database(head, arr) == FAILURE)
    {
        printf("Database creation failed\n");
        return FAILURE;
    }

    printf("\nDatabase created successfully\n");

    // Save updated database
    if (save_database(arr, backup) == FAILURE)
        return FAILURE;

    // Menu
    while (1)
    {
        printf("\n--------------------------------\n");
        printf("       INVERTED SEARCH MENU\n");
        printf("--------------------------------\n");
        printf("1. Display Database\n");
        printf("2. Search Word\n");
        printf("3. Exit\n");
        printf("--------------------------------\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1)
            return FAILURE;

        switch (choice)
        {
            case 1:
                display_database(arr);
                break;

            case 2:
                printf("Enter the word to search: ");
                scanf("%s", word);
                search_word(arr, word);
                break;

            case 3:
                printf("Exiting...\n");
                return SUCCESS;

            default:
                printf("Invalid choice\n");
        }
    }

    return SUCCESS;
}
