#include "header.h"

Status delete_file(file **head, char *file_name)
{
    file *temp = *head;
    file *prev = NULL;
    while (temp != NULL)
    {
        if (strcmp(temp->file_name, file_name) == 0)
        {
            // Delete first node
            if (prev == NULL)
            {
                *head = temp->link;
            }
            else
            {
                prev->link = temp->link;
            }

            printf("INFO: %s already present in backup\n",
                   temp->file_name);

            free(temp);
            return SUCCESS;
        }
        prev = temp;
        temp = temp->link;
    }
    return FAILURE;
}

Status update_database(hash arr[], file **head, char *backup)
{
    FILE *fp = fopen(backup, "a+");
    if (fp == NULL)
    {
        printf("ERROR: Unable to open backup file\n");
        return FAILURE;
    }

    rewind(fp);
    char line[3000];
    while (fgets(line, sizeof(line), fp) != NULL)
    {
        char *token = strtok(line, "#;\n");
        if (token == NULL)
            continue;

        // Get hash index
        int index = atoi(token);
        if (index < 0 || index >= SIZE)
        {
            fclose(fp);
            return FAILURE;
        }
        // Get word
        char *word = strtok(NULL, "#;\n");
        // Get file count
        token = strtok(NULL, "#;\n");
        if (word == NULL || token == NULL)
        {
            fclose(fp);
            return FAILURE;
        }
        int file_count = atoi(token);
        // Create main node
        if (insert_main_node(&arr[index].link, word) == FAILURE)
        {
            fclose(fp);
            return FAILURE;
        }

        main_node *temp = arr[index].link;
        // Reach newly inserted main node
        while (temp->link != NULL)
            temp = temp->link;

        for (int i = 0; i < file_count; i++)
        {
            // Get filename
            char *file_name = strtok(NULL, "#;\n");
            // Get word count
            token = strtok(NULL, "#;\n");
            if (file_name == NULL || token == NULL)
            {
                fclose(fp);
                return FAILURE;
            }

            int word_count = atoi(token);
            // Insert subnode
            if (insert_sub_node(temp, file_name) == FAILURE)
            {
                fclose(fp);
                return FAILURE;
            }
            sub_node *sub = temp->sub_link;
            while (sub->link != NULL)
                sub = sub->link;
            // Restore original word count
            sub->word_count = word_count;
            // Delete filename from validated file list
            delete_file(head, file_name);
        }
    }

    fclose(fp);
    printf("Backup processing completed successfully\n");
    return SUCCESS;
}
