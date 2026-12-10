#include "main.h"

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        printf(RED "Error: Please pass files via CLA.\nUsage: ./in_serach.out <file1.txt> <file2.txt> ...\n" RESET);
        return FAILURE;
    }

    Flist *head = NULL;

    // Step 1: CLA Validation
    if(validate_n_insert_filenames(&head, argv, argc) == FAILURE)
    {
        printf(RED "Error: No valid files provided to process. Exiting.\n" RESET);
        return FAILURE;
    }

    // Step 2: Print validated list
    print_file_list(head);

    //Step 3: Declare and initialize Hash Table
    HashHead HT_arr[27];
    init_hash_table(HT_arr);

    //Step4: Flags for tracking create and update databse
    int create_flag = 0;
    int update_flag = 0;


    // Step 5: Interactive Menu Loop
    int choice;
    char search_word[30];

    while(1)
    {
        printf("\n" BLUE "=============================\n");
        printf("      INVERTED SEARCH MENU   \n");
        printf("=============================" RESET "\n");
        printf("1. Create Database\n");
        printf("2. Display Database\n");
        printf("3. Search Database\n");
        printf("4. Save Database\n");
        printf("5. Update Database\n");
        printf("6. Exit\n");
        printf(CYAN "Enter your choice: " RESET);

        if(scanf("%d", &choice) != 1)
        {
            break;
        }

        switch(choice)
        {
            case 1:
                //cannot call create_database again if already called
                if(create_flag == 1)
                {
                    printf(YELLOW "Warning: create_database cannot be executed again!\n" RESET);
                }
                else 
                {
                    if(create_database(head, HT_arr) == SUCCESS)
                    {
                        printf(GREEN "Info: Database created successfully!\n" RESET);
                        create_flag = 1;
                
                    }
                }
                break;

            case 2:
                display_database(HT_arr);
                break;

            case 3:
                printf("Enter word to search: ");
                scanf("%29s", search_word);
                search_database(HT_arr, search_word);
                break;

            case 4:
                save_database(HT_arr);
                break;

            case 5:
                // Cannot call update_database after create_database
                if (create_flag == 1)
                {
                    printf(RED "Error: Cannot execute update_database after create_database!\n" RESET);
                }
                // Cannot call update_database again if already updated
                else if (update_flag == 1)
                {
                    printf(YELLOW "Warning: update_database cannot be executed again!\n" RESET);
                }
                else
                {
                    if (update_database(HT_arr, &head) == SUCCESS)
                    {
                        update_flag = 1;
                        print_file_list(head);
                    }
                }
                break;

            case 6:
                printf(GREEN "Exiting application!!!\n" RESET);
                return SUCCESS;
            
            default:
                printf(RED "Invalid choice! Please choose between 1 and 6.\n" RESET);
        }
    }

    return SUCCESS;
}

