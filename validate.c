
#include "header.h"

Status validate_extension(char *file_name)
{
    char *ext = strrchr(file_name, '.');
    if (ext == NULL || strcmp(ext, ".txt") != 0)
    {
        printf("ERROR: Invalid file extension: %s\n", file_name);
        return FAILURE;
    }
    return SUCCESS;
}


Status validate_file(char *file_name)
{
    FILE *fp = fopen(file_name, "r");
    if (fp == NULL)
    {
        printf("ERROR: File %s does not exist\n", file_name);
        return FAILURE;
    }
    fseek(fp, 0, SEEK_END);
    int size = ftell(fp);
    fclose(fp);
    if (size == 0)
    {
        printf("ERROR: File %s is empty\n", file_name);
        return FAILURE;
    }
    return SUCCESS;
}


Status validate_duplicate(char *file_name, file *head)
{
    while (head != NULL)
    {
        if (strcmp(head->file_name, file_name) == 0)
        {
            printf("ERROR: Duplicate file: %s\n", file_name);
            return FAILURE;
        }
        head = head->link;
    }
    return SUCCESS;
}

int is_backup_file(char *file_name) // check wheathe it is a backup file or not
{
    FILE *fp = fopen(file_name, "r");

    if (fp == NULL)
        return 0;

    int ch;
    char first = '\0';
    char last = '\0';

    while ((ch = fgetc(fp)) != EOF)
    {
        if (ch != '\n' && ch != ' ' && ch != '\t')
        {
            if (first == '\0')
                first = ch;

            last = ch;
        }
    }

    fclose(fp);

    if (first == '#' && last == '#')
        return 1;

    return 0;
}

Status insert_file(file **head, char *file_name)
{
    file *new = malloc(sizeof(file));
    if (new == NULL)
        return FAILURE;

    new->file_name = file_name;
    new->link = NULL;
    if (*head == NULL)
    {
        *head = new;
        return SUCCESS;
    }
    file *temp = *head;
    while (temp->link != NULL)
        temp = temp->link;

    temp->link = new;
    return SUCCESS;
}

Status validate_files(int argc, char *argv[], file **head)
{
    if (argc < 2)
    {
        printf("ERROR: No input files provided\n");
        return FAILURE;
    }

    for (int i = 1; i < argc; i++)
    {
        if (validate_extension(argv[i]) == FAILURE)
            return FAILURE;

        if (validate_file(argv[i]) == FAILURE)
            return FAILURE;

        if (is_backup_file(argv[i]))
        {
            printf("ERROR: You have entered the backup file name.\n");
            printf("Please enter the correct input file name.\n");
            return FAILURE;
        }

        if (validate_duplicate(argv[i], *head) == FAILURE)
            return FAILURE;

        if (insert_file(head, argv[i]) == FAILURE)
        {
            printf("ERROR: Memory allocation failed\n");
            return FAILURE;
        }
    }

    return SUCCESS;
}
void display_list(file *head)
{
    if (head == NULL)
    {
        printf("List is empty\n");
        return;
    }
    printf("Validated Files:\n");
    while (head != NULL)
    {
        printf("%s\n", head->file_name);
        head = head->link;
    }
}