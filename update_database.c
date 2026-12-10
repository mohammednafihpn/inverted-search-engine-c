#include "main.h"

int update_database(HashHead *HT_arr, Flist **head)
{
    // 1. Check if Database is Already Created
    for (int i = 0; i < 27; i++)
    {
        if (HT_arr[i].link != NULL)
        {
            printf(RED "Error: Database is already created/loaded! Cannot execute update_database.\n" RESET);
            return FAILURE;
        }
    }

    // 2. Read filename from User
    char filename[30];
    printf("Enter filename to update database from: ");
    scanf(" %29[^\n]", filename);

    // 3. File Extension Validation (.txt)
    char *ext = strrchr(filename, '.');
    if (ext == NULL || strcmp(ext, ".txt") != 0)
    {
        printf(YELLOW "Warning: %s is not a .txt file\n" RESET, filename);
        return FAILURE;
    }

    // 4. Backup File Format Validation
    FILE *fp = fopen(filename, "r");
    if (fp == NULL)
    {
        printf(RED "Error: Could not open file %s for reading.\n" RESET, filename);
        return FAILURE;
    }

    char ch = fgetc(fp);
    if (ch != '#')
    {
        printf(RED "Error: File '%s' is not a valid database backup!\n" RESET, filename);
        fclose(fp);
        return FAILURE;
    }
    rewind(fp);

    // 5. Read Line by Line & Rebuild Database
    char line[200];
    while (fscanf(fp, " %[^\n]", line) != EOF)
    {
        // Extract Index
        char *token = strtok(line, "#;");
        if (token == NULL) continue;
        int index = atoi(token);

        // Extract Word
        token = strtok(NULL, "#;");
        if (token == NULL) continue;
        char word[30];
        strcpy(word, token);

        // Extract File Count
        token = strtok(NULL, "#;");
        if (token == NULL) continue;
        int file_count = atoi(token);

        // Allocate MainNode
        MainNode *main_node = malloc(sizeof(MainNode));
        if (main_node == NULL)
        {
            fclose(fp);
            return FAILURE;
        }

        strcpy(main_node->word, word);
        main_node->file_count = file_count;
        main_node->sub_link = NULL;

        // Insert First into HT_arr[index]
        main_node->main_link = HT_arr[index].link;
        HT_arr[index].link = main_node;

        // Extract SubNodes for each file
        SubNode *prev_sub = NULL;
        for (int j = 0; j < file_count; j++)
        {
            token = strtok(NULL, "#;");
            if (token == NULL) break;
            char fname[50];
            strcpy(fname, token);

            token = strtok(NULL, "#;");
            if (token == NULL) break;
            int w_count = atoi(token);

            SubNode *sub_node = malloc(sizeof(SubNode));
            if (sub_node == NULL)
            {
                fclose(fp);
                return FAILURE;
            }

            strcpy(sub_node->filename, fname);
            sub_node->word_count = w_count;
            sub_node->link = NULL;

            if (main_node->sub_link == NULL)
            {
                main_node->sub_link = sub_node;
            }
            else
            {
                prev_sub->link = sub_node;
            }
            prev_sub = sub_node;

            // Remove restored file from Flist so create_database doesn't re-index it
            delete_file_from_list(head, fname);
        }
    }

    fclose(fp);
    printf(GREEN "Info: Database successfully restored from '%s'.\n" RESET, filename);
    return SUCCESS;
}