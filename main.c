#include "inverted.h"

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        printf("Usage: %s <file1.txt> <file2.txt> ...\n", argv[0]);
        return 1;
    }

    File_node *file_head = NULL;
    Main_node *table[TABLE_SIZE] = {NULL};

    if (validate_args(argc, argv, &file_head) == FAILURE)
    {
        printf("No valid files to process\n");
        free_files(&file_head);
        return 1;
    }

    int choice, db_created = 0;
    char word[WORD_SIZE];
    char fname[FNAME_SIZE];

    while (1)
    {
        printf("\n1. Create database\n2. Display database\n3. Search database\n");
        printf("4. Update database\n5. Save database\n6. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)              // not a number
        {
            int c;
            while ((c = getchar()) != '\n' && c != EOF)
                ;                                   // throw away the bad input
            if (c == EOF)
                break;
            printf("Invalid input, enter a number from 1 to 6\n");
            continue;
        }

        switch (choice)
        {
            case 1:
                if (db_created)
                {
                    printf("Database is already created\n");
                    break;
                }
                if(file_head == NULL)
                {
                    printf("No files are left to add, every file is already added in the database\n");
                    break;
                }
                if (create_database(file_head, table) == FAILURE)
                {
                    printf("Database creation failed\n");
                    free_database(table);
                    break;
                }
                db_created = 1;
                printf("Database created successfully\n");
                break;

            case 2:
                if (database_empty(table))
                    printf("Database is empty, create it first\n");
                else
                    display_database(table);
                break;

            case 3:
                if (database_empty(table))
                {
                    printf("Database is empty, create it first\n");
                    break;
                }
                printf("Enter the word to search: ");
                if (scanf("%49s", word) != 1)
                {
                    printf("Invalid input\n");
                    break;
                }
                for (int i = 0; word[i] != '\0'; i++)
                    word[i] = tolower((unsigned char)word[i]);
                search_database(table, word);
                break;

            case 4:
                if(!database_empty(table))
                {
                    printf("Update option is available only when the database is Empty\n");
                    break;
                }
                printf("Enter the Saved Database file name(.txt): ");
                if(scanf("%49s", fname) != 1)
                {
                    printf("Invalid Input!!\n");
                    break;
                }
                if(!has_txt_extn(fname))
                {
                    printf("The File name must end with .txt\n");
                    break;
                }
                if(update_database(table, &file_head, fname) == SUCCESS)
                    printf("Database Updated Successfully\n");
                break;

            case 5:
                if (database_empty(table))
                {
                    printf("Database is empty, nothing to save\n");
                    break;
                }
                printf("Enter the file name to save (.txt): ");
                if (scanf("%49s", fname) != 1)
                {
                    printf("Invalid input\n");
                    break;
                }
                if (!has_txt_extn(fname))
                {
                    printf("File name must end with .txt\n");
                    break;
                }
                if (file_in_list(file_head, fname))
                {
                    printf("%s is an input file, choose another name\n", fname);
                    break;
                }
                if (save_database(table, fname) == SUCCESS)
                    printf("Database saved to %s\n", fname);
                else
                    printf("Could not write %s\n", fname);
                break;

            case 6:
                free_database(table);
                free_files(&file_head);
                return 0;

            default:
                printf("Invalid choice, enter a number from 1 to 6\n");
        }
    }

    free_database(table);
    free_files(&file_head);
    return 0;
}