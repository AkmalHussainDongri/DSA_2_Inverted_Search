#ifndef INVERTED_H
#define INVERTED_H

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>

#define SUCCESS 0
#define FAILURE -1

#define TABLE_SIZE 28        // 0-25 alphabets , 26 - digits, 27 - other characters 
#define FNAME_SIZE 50
#define WORD_SIZE 50 


typedef struct file_node
{
    char file_name[FNAME_SIZE];
    struct file_node *next;
}File_node;

typedef struct sub_node         
{
    int word_count;                         // In sub-node we will store file name & word count
    char file_name[FNAME_SIZE];
    struct sub_node *next;
}Sub_node;

typedef struct main_node
{
    char word[WORD_SIZE];                   //// In main-node we will store word name & file count & sub-node link part
    int file_count;
    struct main_node *next;
    Sub_node *sub_link;
}Main_node;

// For hash.c
int hash_index(char ch); 

// For validate.c
int has_txt_extn(const char *name);
int validate_args(int argc, char *argv[], File_node **head);
int insert_file(File_node **head, const char *name);
int file_in_list(File_node *head, const char *name);
void print_files(File_node *head);
void free_files(File_node **head);

//For Create_db.c
int create_database(File_node *file_head, Main_node *table[]);
void free_database(Main_node *table[]);
int database_empty(Main_node *table[]);

//For Display.c
void display_database(Main_node *table[]);

//For Search.c
int search_database(Main_node *table[], const char *word);

//For Update.c
int update_database(Main_node *table[], File_node **file_head, const char *backup_name);

//For Save.c
int save_database(Main_node *table[], const char *file_name);

#endif
