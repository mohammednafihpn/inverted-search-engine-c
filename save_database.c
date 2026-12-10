#include "main.h"

int save_database(HashHead *HT_arr)
{
    char outfilename[30];
    int choice;
    FILE *fp = NULL;

    while(1)
    {
        printf("Enter filename to save database (e.g. database.txt): ");
        scanf(" %[^\n]",outfilename);

        // 1. Extension Validation (.txt)
        char *ext = strrchr(outfilename, '.');
        if(ext == NULL || strcmp(ext,".txt") != 0)
        {
            printf("Warning: %s is not a .txt file\n", outfilename);
            continue;
        }

        // 2. Check if file already exists

        fp = fopen(outfilename, "r");

        if(fp != NULL)
        {
            fclose(fp);
            printf("Warning: File '%s' already exists!\n", outfilename);
            printf("1. Overwrite existing file\n");
            printf("2. Enter a new file name\n");
            printf("Enter your choice: ");
            scanf("%d", &choice);

            if (choice == 1)
            {
                break;  // Proceed with overwriting
            }
            else
            {
                continue;   // Loop back and prompt for a new filename
            }
        }
        else
        {
            break;  // File does not exist, safe to create
        }
    }

    fp = fopen(outfilename, "w");
    if(fp == NULL)
    {
        printf("Error: Could not create or open file %s for writing.\n", outfilename);
        return FAILURE;
    }

    // Export formatted data: #index;word;file_count;filename;word_count#
    for(int i =0; i< 27; i++)
    {
        if(HT_arr[i].link != NULL)
        {
            MainNode *main_temp = HT_arr[i].link;

            while(main_temp != NULL)
            {
                fprintf(fp, "#%d;%s;%d;", i, main_temp->word, main_temp->file_count);

                SubNode *sub_temp = main_temp->sub_link;

                while(sub_temp != NULL)
                {
                    fprintf(fp, "%s;%d;", sub_temp->filename, sub_temp->word_count);
                    sub_temp = sub_temp->link;
                }

                fprintf(fp, "#\n");

                main_temp = main_temp->main_link;
            }
        }
    }

    fclose(fp);
    printf(GREEN"Info: Database saved successfully in %s.\n"RESET ,outfilename);

    return SUCCESS;

}