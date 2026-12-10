#include "main.h"

//get index based on first char
int get_index(char *word)
{
    char ch = word[0];
    if(isupper(ch))
    {
        return ch - 'A';
    }
    else if(islower(ch))
    {
        return ch - 'a';
    }
    else
    {
        return 26;
    }
}

//Initialise hash table
void init_hash_table(HashHead *HT_arr)
{
    for(int i =0 ;i< 27;i++)
    {
        HT_arr[i].index= i;
        HT_arr[i].link = NULL;
    }
}

//Create Database
int create_database(Flist *head, HashHead *HT_arr)
{
    Flist *file_temp  = head;
    while(file_temp != NULL)
    {
        FILE *fp = fopen(file_temp->filename, "r");
        if(fp == NULL)
        {
            file_temp = file_temp->link;
            continue;
        }

        char word[30];

        while(fscanf(fp, "%29s", word) != EOF)
        {

            int index = get_index(word);
            
            // Case 1: Bucket is completely empty
            if(HT_arr[index].link == NULL)
            {

                MainNode *main_node = malloc(sizeof(MainNode));
                SubNode *sub_node = malloc(sizeof(SubNode));

                if(main_node == NULL || sub_node == NULL)
                {
                    printf("Error: Memory Allocation failed.\n");
                    fclose(fp);
                    return FAILURE;
                }

                //SubNode
                strcpy(sub_node->filename, file_temp->filename);
                sub_node->word_count = 1;
                sub_node->link = NULL;

                //MainNode
                strcpy(main_node->word, word);
                main_node->file_count = 1;
                main_node->main_link = NULL;
                main_node->sub_link = sub_node;

                //Connect to Hash table array
                HT_arr[index].link = main_node;
            }
            else
            {
                // Case 2: Bucket is NOT empty
                MainNode *main_temp = HT_arr[index].link;
                MainNode *prev_main = NULL;

                // Search for the word in MainNode list
                while(main_temp != NULL)
                {
                    if(strcmp(main_temp->word, word) == 0)
                    {
                        break;
                    }
                    prev_main = main_temp;
                    main_temp = main_temp->main_link;
                }

                // Sub-case A: Word WAS FOUND in MainNode list
                if(main_temp != NULL)
                {
                    SubNode *sub_temp = main_temp->sub_link;
                    SubNode *prev_sub = NULL;

                    while(sub_temp != NULL)
                    {
                        if(strcmp(sub_temp->filename, file_temp->filename) == 0)
                        {
                            break;
                        }
                        prev_sub = sub_temp;
                        sub_temp = sub_temp->link;
                    }
                    
                    if (sub_temp != NULL)
                    {
                        // 1. Word is from the SAME file -> Increment word count
                        sub_temp->word_count++;
                    }
                    else
                    {
                        // 2. Word is from a NEW file -> Create new SubNode
                        SubNode *new_sub = malloc(sizeof(SubNode));
                        if(new_sub == NULL)
                        {
                            return FAILURE;
                        }

                        strcpy(new_sub->filename, file_temp->filename);
                        new_sub->word_count = 1;
                        new_sub->link = NULL;

                        // Attach to end of sub_node chain
                        prev_sub->link = new_sub;

                        // Increment file_count in MainNode!
                        main_temp->file_count++;
                    }
                }
                else
                {
                    // Sub-case B: Word WAS NOT FOUND -> Create new MainNode & SubNode
                    MainNode *new_main = malloc(sizeof(MainNode));
                    SubNode *new_sub = malloc(sizeof(SubNode));

                    if(new_main == NULL || new_sub == NULL)
                    {
                        return FAILURE;
                    }

                    //New SubNode
                    strcpy(new_sub->filename, file_temp->filename);
                    new_sub->word_count = 1;
                    new_sub->link = NULL;

                    //New MainNode
                    strcpy(new_main->word, word);
                    new_main->file_count = 1;
                    new_main->main_link = NULL;
                    new_main->sub_link = new_sub;
                    
                    // Attach to last MainNode in chain
                    prev_main->main_link = new_main;
                }
            }

        }
        fclose(fp);
        file_temp = file_temp->link;
    }
    return SUCCESS;
}