
#include "header.h"

void initialize_hash_table(hash arr[])
{
    for (int i = 0; i < SIZE; i++)
    {
        arr[i].index = i;
        arr[i].link = NULL;
    }
}


Status create_database(file *file_head, hash arr[])
{
    char word[100];
    while (file_head != NULL)
    {
        FILE *fp = fopen(file_head->file_name, "r");
        if (fp == NULL)
        {
            printf("Unable to open %s\n", file_head->file_name);
            return FAILURE;
        }

        printf("\nReading file: %s", file_head->file_name);
        while (fscanf(fp, "%s", word) == 1)
        {
            int index = get_index(word);
            if (index == -1)
                continue;

            main_node *temp = arr[index].link;
            // Search existing main node
            while (temp != NULL)
            {
                if (strcmp(temp->word, word) == 0)
                    break;

                temp = temp->link;
            }

            // Insert new main node if not found
            if (temp == NULL)
            {
                if (insert_main_node(&arr[index].link, word) == FAILURE)
                {
                    fclose(fp);
                    return FAILURE;
                }

                temp = arr[index].link;
                while (temp->link != NULL)
                    temp = temp->link;
            }

            // Insert or update subnode
            if (insert_sub_node(temp, file_head->file_name) == FAILURE)
            {
                fclose(fp);
                return FAILURE;
            }
        }

        fclose(fp);
        file_head = file_head->link;
    }
    return SUCCESS;
}

int get_index(char *word)
{
    char ch = tolower(word[0]);
    if (ch >= 'a' && ch <= 'z')
        return ch - 'a';

    return -1;
}

Status insert_main_node(main_node **head, char *word)
{
    main_node *new = malloc(sizeof(main_node));
    if (new == NULL)
        return FAILURE;

    new->word = malloc(strlen(word) + 1);
    if (new->word == NULL)
    {
        free(new);
        return FAILURE;
    }

    strcpy(new->word, word);
    new->file_count = 0;
    new->sub_link = NULL;
    new->link = NULL;
    if (*head == NULL)
    {
        *head = new;
        return SUCCESS;
    }

    main_node *temp = *head;
    while (temp->link != NULL)
        temp = temp->link;
    temp->link = new;

    return SUCCESS;
}


Status insert_sub_node(main_node *main, char *file_name)
{
    sub_node *temp = main->sub_link;
    // Check whether filename already exists
    while (temp != NULL)
    {
        if (strcmp(temp->file_name, file_name) == 0)
        {
            temp->word_count++;
            return SUCCESS;
        }
        temp = temp->link;
    }

    // Create new subnode
    sub_node *new = malloc(sizeof(sub_node));
    if (new == NULL)
        return FAILURE;
    
    new->file_name = malloc(strlen(file_name) + 1);
    if (new->file_name == NULL)
    {
        free(new);
        return FAILURE;
    }
    strcpy(new->file_name, file_name);
    new->word_count = 1;
    new->link = NULL;

    // Insert subnode
    if (main->sub_link == NULL)
    {
        main->sub_link = new;
    }
    else
    {
        temp = main->sub_link;
        while (temp->link != NULL)
            temp = temp->link;
        temp->link = new;
    }
    // Increment file count
    main->file_count++;
    return SUCCESS;
}