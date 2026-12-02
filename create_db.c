#include "inverted.h"

static Sub_node *make_sub(const char* file_name)
{
    Sub_node *sub = malloc(sizeof(Sub_node));
    if(sub == NULL)
    {
        return NULL;
    }
    sub->word_count = 1;
    strcpy(sub->file_name,file_name);      // Copies given file name to the sub-node
    sub->next = NULL;
    return sub;
}

static int insert_word(Main_node *table[], const char *word, const char * file_name)
{
    int idx = hash_index(word[0]);           // word[0] is needed coz we need the first character to store it in the hash index
    Main_node *cur = table[idx], *prev = NULL;

    while(cur != NULL && strcmp(cur->word, word) != 0)       // To Search the bucket for the word already present or not, remembering prev node
    {
        prev = cur;
        cur = cur->next;
    }

    if(cur == NULL)                        // Case - 1: If word is not found , then create the main node & sub node 
    {
        Main_node * new_main = malloc(sizeof(Main_node));
        Sub_node * new_sub = make_sub(file_name);

        if(new_main == NULL || new_sub == NULL)
        {
            free(new_main);
            free(new_sub);
            return FAILURE;
        }

        strcpy(new_main->word,word);    // To copy word into main node   // This four lines for main node 
        new_main->file_count = 1;
        new_main->sub_link = new_sub;
        new_main->next = NULL;

        if(prev == NULL)                         // Empty Bucket
            table[idx] = new_main;
        else
            prev->next = new_main;              // Attach at the end of the main node list

        return SUCCESS;

    }

    // Case - 2:  Word found, search in it's sub-node for this file
    Sub_node *sub = cur->sub_link , *sprev = NULL;
    while(sub != NULL && strcmp(sub->file_name, file_name) != 0)
    {
        sprev = sub;
        sub = sub->next;
    } 

    // Case - 3: word found in the same file again
    if(sub != NULL)
    {
        sub->word_count++;
        return SUCCESS;
    }

    // Case - 2: word found, but this file is new for it
    Sub_node *new_sub = make_sub(file_name);
    if(new_sub == NULL)
    {
        return FAILURE;
    }

    sprev->next = new_sub;          // sub-list is never empty, so sprev is valid
    cur->file_count++;
    return SUCCESS;
}

int create_database(File_node *file_head, Main_node *table[])
{
    char word[WORD_SIZE];    // Temporary buffer to store the word read from the file
    while(file_head != NULL)
    {
        FILE *fp = fopen(file_head->file_name, "r");
        if(fp == NULL)
        {
            printf("Cannot open the %s file, so Skipping\n",file_head->file_name);
            file_head = file_head->next;       // Move to next file in the list & continue process
            continue;
        }

        while(fscanf(fp, "%49s", word) == 1)           // fscanf reads one word at a time from the file, 1 byte is reserved for null character
        {
            for (int  i = 0; word[i] != '\0'; i++)
            {
                word[i] = tolower((unsigned char) word[i]);   // Converted each character to lower case to avoid duplicates due to case sensitivity
            }

            if(insert_word(table, word, file_head->file_name) == FAILURE)
            {
                fclose(fp);
                return FAILURE;
            }
        }
        fclose(fp);
        file_head = file_head->next;
    }
    return SUCCESS;
}

void free_database(Main_node *table[])
{
    for(int i = 0; i < TABLE_SIZE; i++)
    {
        Main_node * m = table[i];
        while(m != NULL)
        {
            Main_node *next_main = m->next;        // Saving next before freeing
            Sub_node *s = m->sub_link;

            while(s != NULL)                         // For freeing the sub-list
            {
                Sub_node *next_sub = s->next;
                free(s);
                s = next_sub;
            }
            free(m);
            m = next_main;
        }
        table[i] = NULL;
    }
}

int database_empty(Main_node *table[])
{
    for(int i = 0; i < TABLE_SIZE; i++)
    {
        if(table[i] != NULL)
            return SUCCESS;        // Found a word, so it isn't empty
    }
    return FAILURE;    // Not found a word,so it's empty
}