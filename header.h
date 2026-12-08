
#ifndef INVERTED_SEARCH_H
#define INVERTED_SEARCH_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define SIZE 26

typedef enum
{
    FAILURE,
    SUCCESS
} Status;

//Validated file list 
typedef struct node
{
    char *file_name;
    struct node *link;
} file;

//Sub node 
typedef struct sub_node
{
    int word_count;
    char *file_name;
    struct sub_node *link;
} sub_node;

//Main node
typedef struct main_node
{
    int file_count;
    char *word;
    sub_node *sub_link;
    struct main_node *link;
} main_node;

//Hash table
typedef struct hash
{
    int index;
    main_node *link;
} hash;

// Validation functions 
Status validate_files(int argc, char *argv[], file **head);
Status validate_extension(char *file_name);
Status validate_file(char *file_name);
Status validate_duplicate(char *file_name, file *head);
Status insert_file(file **head, char *file_name);
void display_list(file *head);


// Database functions 
void initialize_hash_table(hash arr[]);
Status create_database(file *file_head, hash arr[]);
int get_index(char *word);

//Main node
Status insert_main_node(main_node **head, char *word);
void display_database(hash arr[]);

//Sub node
Status insert_sub_node(main_node *main, char *file_name);
// Display
void display_database(hash arr[]);
// search
Status search_word(hash arr[], char *word);
//update and save
Status delete_file(file **head, char *file_name);
Status update_database(hash arr[], file **head, char *backup);
Status save_database(hash arr[], char *backup);
int is_backup_file(char *file_name);
#endif
