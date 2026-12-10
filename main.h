#ifndef MAIN_H
#define MAIN_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define SUCCESS 0
#define FAILURE -1
#define FILE_EMPTY -2
#define FILE_NOTAVAILABLE -3
#define REPEATATION -4

#define RED "\033[1;31m"
#define GREEN "\033[1;32m"
#define YELLOW "\033[1;33m"
#define BLUE "\033[1;34m"
#define CYAN "\033[1;36m"
#define RESET "\033[0m"

// Structure to store validated Command Line File names (SLL)
typedef struct file_node
{
    char filename[30];
    struct file_node *link;
}Flist;

//Function Prototype for File Validation &List Operations
int validate_n_insert_filenames(Flist **head, char *filename[], int argc);
int insert_at_last(Flist **head, char *filename);
int check_duplicates(Flist *head, char *filename);
void print_file_list(Flist *head);
void delete_file_from_list(Flist **head, char *filename);

//Menu Driven Function
void display_menu(void);

// SubNode Structure: Stores file name and word frequency
typedef struct sub_node
{
    int word_count;
    char filename[50];
    struct sub_node *link;
} SubNode;

// MainNode Structure: Stores unique word and file count
typedef struct main_node
{
    int file_count;
    char word[30];
    SubNode *sub_link;
    struct main_node *main_link;
} MainNode;

// Hash Table Head Structure
typedef struct hash_head
{
    int index;
    struct main_node *link;
} HashHead;

// Function Prototypes for Hash Table & Database Operations

//Implement — Hashing Function
int get_index(char *word);
//Implement — Hash Table Initialization
void init_hash_table(HashHead *HT_arr);
//Create Database
int create_database(Flist *head, HashHead *HT_arr);
//Display Database
void display_database(HashHead *HT_arr);
//Search Database
int search_database(HashHead *HT_arr, char *word);
//Save Database
int save_database(HashHead *HT_arr);
//Update Datbase
int update_database(HashHead *HT_arr, Flist **head);


#endif