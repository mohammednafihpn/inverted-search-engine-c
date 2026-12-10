#include "main.h"

int search_database(HashHead *HT_arr, char *word)
{
    int index = get_index(word);

    if(HT_arr[index].link == NULL)
    {
        printf(RED "Info: Word '%s' not found in database.\n" RESET, word);
        return FAILURE;
    }

    MainNode *main_temp = HT_arr[index].link;

    while(main_temp != NULL)
    {
        if(strcmp(main_temp->word, word) == 0)
        {
            printf(GREEN "Word " YELLOW "%s" GREEN " is present in " YELLOW "%d" GREEN " file(s)\n" RESET,main_temp->word, main_temp->file_count);
            SubNode *sub_temp = main_temp->sub_link;

            while(sub_temp != NULL)
            {
                printf(GREEN "In file " CYAN "%s " YELLOW "%d" GREEN " time(s)\n" RESET, sub_temp->filename, sub_temp->word_count);
                sub_temp = sub_temp->link;
            }
            return SUCCESS;
        }

        main_temp = main_temp->main_link;
    }

    printf(RED "Info: Word '%s' not found in database.\n" RESET, word);
    return FAILURE;
}