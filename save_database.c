#include "header.h"

Status save_database(hash arr[], char *backup)
{
    FILE *fp = fopen(backup, "w");
    if (fp == NULL)
    {
        printf("ERROR: Unable to open backup file\n");
        return FAILURE;
    }

    for (int i = 0; i < SIZE; i++)
    {
        main_node *temp = arr[i].link;
        while (temp != NULL)
        {
            fprintf(fp,"#%d;%s;%d",i,temp->word,temp->file_count); //outer loop for main node traversal
            sub_node *sub = temp->sub_link;
            while (sub != NULL)
            {
                fprintf(fp, ";%s;%d",sub->file_name, sub->word_count); //inner loop for sub node traversal
                sub = sub->link;
            }
            fprintf(fp, "#\n");
            temp = temp->link;
        }
    }
    fclose(fp);
    printf("Database saved successfully\n");
    return SUCCESS;
}