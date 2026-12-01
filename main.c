#include "inverted.h"

int main(int argc, char *argv[])
{
    if(argc < 2)
    {
        printf("Use: %s <f1.txt> <f2.txt>",argv[0]);
        return FAILURE;
    }

    File_node *file_head = NULL;
    Main_node *table[TABLE_SIZE] = {NULL};                      // We need to start all the buckets with NULL, so we are initializing with NULL

    if(validate_argc(argc,argv, &file_head) == FAILURE)
    {
        printf("No valid files to process\n");
        free_files(&file_head);
        return FAILURE;
    }

    if(create_database(file_head, table) == FAILURE)
    {
        printf("Database Creation Failed\n");
        free_database(table);
        free_files(&file_head);
        return FAILURE;
    }

    display_database(table);

    print_files(file_head);

    free_database(table);
    free_files(&file_head);
    return SUCCESS;
}