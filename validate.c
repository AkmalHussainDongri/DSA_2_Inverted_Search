#include "inverted.h"

static int has_txt_extn(const char *name)
{
    size_t len = strlen(name);
    return len > 4 && strcmp(name + len - 4, ".txt") == 0;           // Length must be greater than 4 AND the last 4 characters must be ".txt".
}

int file_in_list(File_node *head, const char *name)
{
    while(head != NULL)
    {
        if(strcmp(head->file_name, name) == 0)                         // To check for file is present in the list or not , it will check in the file node with the given name from CLA's
            return FAILURE;
        head = head->next;
    }
    return SUCCESS;
}

int insert_file(File_node **head, const char *name)
{
    File_node *new = malloc(sizeof(File_node));
    if(new == NULL)
    {
        return FAILURE;
    }

    strcpy(new->file_name, name);          // Copied the given file_name to the file_node structure
    new->next = NULL;

    if(*head == NULL)
    {
        *head = new;
        return SUCCESS;
    }

    File_node *temp = *head;
    while(temp->next != NULL)                 // We need to stop at the Last node so we haven't written temp != NULL
    {
        temp = temp->next;
    }
    temp->next = new;
    return SUCCESS;
}

int validate_argc(int argc, char *argv[], File_node **head)
{
    for(int i = 1; i < argc; i++)
    {
        if(strlen(argv[i]) > FNAME_SIZE)
        {
            printf("Skipping %s: File name is too long\n",argv[i]);
            printf("Please provide a shorter file name\n");
            continue;
        }

        if(!has_txt_extn(argv[i]))
        {
           printf("Skipping %s: not a .txt file",argv[i]);
           printf("Please provide .txt file\n");
           continue; 
        }

        FILE *fp = fopen(argv[i],"r");
        if(fp == NULL)
        {
            printf("Skipping %s: File is Empty\n",argv[i]);
            continue;
        }

        int ch = fgetc(fp);
        fclose(fp);

        if(ch == EOF)
        {
            printf("Skipping %s: File is Empty\n",argv[i]);
            continue;
        }

        if(file_in_list(*head, argv[i]))
        {
            printf("Skipping %s: Duplicate File\n",argv[i]);
            continue;
        }

        if(insert_file(head,argv[i]) == FAILURE)
        {
            printf("Memory Allocation Failed\n");
            return FAILURE;
        }
        printf("Added %s\n",argv[i]);
    }

    return (*head == NULL) ? FAILURE : SUCCESS ; 
}

void print_files(File_node *head)
{
    printf("Files to index: ");
    while(head != NULL)
    {
        printf("%s%s",head->file_name, head->next ? ",":"");
        head = head->next;
    }
    printf("\n");
}

void free_files(File_node **head)
{
    File_node *temp;
    while(*head != NULL)
    {
        temp = *head;
        *head = (*head)->next;
        free(temp);
    }
}
