#include "header.h"

void display_database(hash arr[])
{
    printf("\n");
    printf("-----------------------------------------------------------------\n");
    printf("%-10s %-15s %-12s %-15s %-12s\n","Index", "Word", "File Count", "Filename", "Word Count");
    printf("-----------------------------------------------------------------\n");

    for (int i = 0; i < SIZE; i++)
    {
        main_node *temp = arr[i].link;
        while (temp != NULL)
        {
            sub_node *sub = temp->sub_link;
            int flag = 0;
            while (sub != NULL)
            {
                if (flag == 0)
                {
                    printf("%-10d %-15s %-12d %-15s %-12d\n",i, temp->word, temp->file_count,sub->file_name, sub->word_count);
                    flag = 1;
                }
                else
                {
                    printf("%-10s %-15s %-12s %-15s %-12d\n","", "", "", sub->file_name,sub->word_count);
                }
                sub = sub->link;
            }
            temp = temp->link;
        }
    }
    printf("-----------------------------------------------------------------\n");
}