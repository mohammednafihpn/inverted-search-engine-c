#include "main.h"

//Duplicate file Validation
int check_duplicates(Flist *head, char *filename)
{
    Flist *temp = head;

    while(temp != NULL)
    {
        if(strcmp(temp->filename, filename) == 0)
        {
            return REPEATATION;
        }
        temp = temp->link;
    }

    return SUCCESS;
}

int insert_at_last(Flist **head, char *filename)
{
    Flist *new_node = malloc(sizeof(Flist));
    if(new_node == NULL)
    {
        return FAILURE;
    }

    strcpy(new_node->filename, filename);
    new_node->link = NULL;

    if(*head == NULL)
    {
        *head = new_node;
        return SUCCESS;
    }

    Flist *temp = *head;
    while(temp->link != NULL)
    {
        temp = temp->link;
    }
    temp->link = new_node;

    return SUCCESS;
}

//Remove file from Flist if already present in a restord bacjup file
void delete_file_from_list(Flist **head, char *filename)
{
    if(*head == NULL)
    {
        return;
    }

    Flist *temp = *head;
    Flist *prev = NULL;

    //Compare head node
    if(strcmp(temp->filename, filename) == 0)
    {
        *head = temp->link;
        free(temp);
        return;
    }

    while(temp != NULL && strcmp(temp->filename, filename) != 0)
    {
        prev = temp;
        temp = temp->link;
    }

    //File found in list
    if(temp != NULL)
    {
        prev->link = temp->link;
        free(temp); 
    }
}

//Print all valid files stored in Flist
void print_file_list(Flist *head)
{
    if(head == NULL)
    {
        printf(YELLOW "Info: List is Empty!\n" RESET);
        return;
    }
    Flist *temp = head;
    printf(GREEN "Valid files in list: " RESET);
    while(temp != NULL)
    {
        printf("%s -> ",temp->filename);
        temp = temp->link;
    }
    printf("NULL\n");
}

//Validation of each file in Flist
int validate_n_insert_filenames(Flist **head, char *filename[], int argc)
{
    for(int i =1; i < argc; i++)
    {
        //1.Check File Extension (.txt)
        char *ext = strrchr(filename[i], '.');
        if(ext == NULL || strcmp(ext,".txt") != 0)
        {
            printf(YELLOW "Warning: %s is not a .txt file\n" RESET, filename[i]);
            continue;
        }

        //2.Check File Existence
        FILE *fp =fopen(filename[i], "r");
        if(fp == NULL)
        {
            printf(YELLOW "Warning: %s file does not exist\n" RESET, filename[i]);
            continue;
        }

        //3. Check If File Is Empty
        fseek(fp, 0, SEEK_END);
        if(ftell(fp) == 0)
        {
            fclose(fp);
            printf(YELLOW "Warning: %s file is empty\n" RESET, filename[i]);
            continue;
        }
        //file is valid and non-empty!
        fclose(fp);

        //4.Check For Duplicates in List
        if(check_duplicates(*head, filename[i]) == REPEATATION)
        {
            printf(YELLOW "Warning: %s is repeated in arguments\n" RESET, filename[i]);
            continue;
        }

        //5.Insert into Linked List
        insert_at_last(head, filename[i]);

    }
    if(*head == NULL)
    {
        return FAILURE;
    }
    return SUCCESS;
}