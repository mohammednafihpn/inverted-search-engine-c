#include "main.h"

void display_database(HashHead *HT_arr)
{
    printf("\n" CYAN "==========================================================================================" RESET "\n");
    
    for(int i =0;i<27;i++)
    {
        if(HT_arr[i].link == NULL)
        {
            continue;   // Skip empty hash index
        }

        MainNode *main_temp = HT_arr[i].link;
        // Flag to print index bracket only for first word in index
        int print_index_flag = 1;
        
        while(main_temp != NULL)
        {
            // Print Index tag [i] on first word, space out for subsequent words
            if (print_index_flag)
            {
                printf(YELLOW "[%-2d]" RESET " %-15s " YELLOW "%d" RESET " file(s)", i, main_temp->word, main_temp->file_count);
                print_index_flag = 0;
            }
            else
            {
                printf("     %-15s " YELLOW "%d" RESET " file(s)", main_temp->word, main_temp->file_count);
            }

            // Print sub-nodes inline across same row
            SubNode *sub_temp = main_temp->sub_link;
            
            while(sub_temp != NULL)
            {
                printf("  " CYAN "%s" RESET " : " YELLOW "%d" RESET " time(s)", sub_temp->filename, sub_temp->word_count);

                sub_temp = sub_temp->link;
            }

            printf("\n");
            main_temp = main_temp->main_link;
        }   

    }
    printf(CYAN "==========================================================================================" RESET "\n");
}  