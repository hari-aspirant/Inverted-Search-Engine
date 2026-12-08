
#include "header.h"

Status search_word(hash arr[], char *word)
{
    int index = get_index(word);
    if (index == -1)
    {
        printf("Word not found\n");
        return FAILURE;
    }
    main_node *temp = arr[index].link;
    while (temp != NULL)
    {
        if (strcmp(temp->word, word) == 0)
        {
            printf("\n");
            printf("------------------------------------------------------------------------\n");
            printf("%-10s %-15s %-12s %-15s %-12s\n","Index", "Word", "File Count","Filename","Word Count");
            printf("------------------------------------------------------------------------\n");
            sub_node *sub = temp->sub_link;
            int flag = 0;
            while (sub != NULL)
            {
                if (flag == 0)
                {
                    printf("%-10d %-15s %-12d %-15s %-12d\n",index, temp->word, temp->file_count,sub->file_name, sub->word_count);
                    flag = 1;
                }
                else
                {
                    printf("%-10s %-15s %-12s %-15s %-12d\n","", "", "", sub->file_name,sub->word_count);
                }
                sub = sub->link;
            }

            printf("------------------------------------------------------------------------\n");
            return SUCCESS;
        }
        temp = temp->link;
    }
    printf("Word not found\n");
    return FAILURE;
}
