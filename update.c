#include "inverted.h"

#define LINE_SIZE 4096      // Maximum line size to read from file - 4096 bytes

// "123" -> 123 (Rejects empty letters, negative & huge values)  
static int to_int(const char *s, int *value)
{
    char *end;
    if(s == NULL || *s == '\0')
        return FAILURE;

    long n = strtol(s, &end, 10);   // Converting string to long int using base 10 with strtol function (safely converts than atoi)
    if(*end != '\0' || n < 0 || n > 2000000000L) // Check for invalid input or for range of integer
        return FAILURE;

    *value = (int)n;
    return SUCCESS;
}

static void free_main(Main_node *m)        // It frees one main node with its sub-list
{
    Sub_node *s = m->sub_link;
    while(m != NULL)
    {
        Sub_node *next = s->next;
        free(s);
        s = next;
    }
    free(m);
}

static void remove_file(File_node **head, const char *name)      // It deletes the node with this file name from the file list , if it is present
{
    File_node *cur = *head, *prev = NULL;
    while(cur != NULL && strcmp(cur->file_name, name) != 0)
    {
        prev = cur;
        cur = cur->next;
    }

    if(cur == NULL)
        return;

    if(prev == NULL)              // If it is the first node
        *head = cur->next;
    else
        prev->next = cur->next;
    free(cur);
}

/* "#22;world;2;f1.txt;1;f2.txt;1;#"  ->  a new main node, or NULL if the line is invalid */

/*  parse line
     ↓
  create complete Main_node
     ↓
    add_node()*/

static Main_node *parse_line(char *line)
{
    int idx, fc, count;
    size_t len = strlen(line);

    while(len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r'))   // Removing trailing newline and carriage return characters
        line[--len] = '\0';
    
    if(len < 3 || line[0] != '#' || line[len - 1] != '#' || line[len - 2] != ';')  // Validating format of the line, it should start with '#' and end with ';#'  so that is why this if is used
        return NULL;

    line[len - 2] = '\0';       // Cutting the trailing ";#"
    char *body = line + 1;      // Skippin' the trailing "#"

    char *tok = strtok(body, ";");              // 1. Index
    if(tok == NULL || to_int(tok, &idx) == FAILURE || idx >= TABLE_SIZE)
        return NULL;
    
    char *word = strtok(NULL, ";");             // 2. Word
    if(word == NULL || strlen(word) >= WORD_SIZE || hash_index(word[0]) != idx)
        return NULL;

    tok = strtok(NULL, ";");                    // 3. file_count
    if(tok == NULL || to_int(tok, &fc) == FAILURE || fc >= TABLE_SIZE)
        return NULL;

    Main_node *m = malloc(sizeof(Main_node));
    if(m == NULL)
        return NULL;
    strcpy(m->word, word);
    m->file_count = fc;
    m->sub_link = NULL;
    m->next = NULL;

    Sub_node *tail = NULL;
    for(int i = 0; i < fc; i++)              // 4. Exactly file_count pairs of (file & count) 
    {
        char *fname = strtok(NULL,";");
        char *cnt = strtok(NULL, ";");

        if(fname == NULL || cnt == NULL || strlen(fname) >= FNAME_SIZE || to_int (cnt, &count) == FAILURE || count < 1)
        {
            free_main(m);
            return NULL;
        }

        Sub_node *s = malloc(sizeof(Sub_node));
        if(s == NULL)
        {
            free_main(m);
            return NULL;
        }
        strcpy(s->file_name, fname);
        s->word_count = count;
        s->next = NULL;

        if(tail == NULL)
            m->sub_link = s;
        else
            tail->next = s;
        tail = s;
    }

    if(strtok(NULL, ";") != NULL)            // Checking for the extra data after the last pair
    {
        free_main(m);
        return NULL;
    }
    return m;

}

/* Take an already-created Main_node *m and insert it into the correct hash-table bucket */
static int add_node(Main_node *table[], Main_node *m)           // It attaches 'm' at the end of it's bucket & It will fail if word is already there
{
    int idx = hash_index(m->word[0]);
    Main_node *cur = table[idx], *prev = NULL;

    while(cur != NULL && strcmp(cur->word, m->word) != 0)
    {
        prev = cur;
        cur = cur->next;
    }

    if(cur != NULL)              // Same word is present in two lines
        return FAILURE;

    if(prev == NULL)
        table[idx] = m;
    else
        prev->next = m;

    return SUCCESS;
}

int update_database(Main_node *table[], File_node **file_head, const char * backup_name)
{
    FILE *fp = fopen(backup_name, "r");
    if(fp == NULL)
    {                                                                           
        printf("Cannot open %s\n",backup_name);
        return FAILURE;
    }

    char line[LINE_SIZE];
    int line_no = 0, loaded = 0;

    while(fgets(line, sizeof(line), fp) != NULL)
    {
        line_no++;
        if(line[0] == '\n' || line[0] == '\r')       // Ignore the blank lines
        {
            continue;
        }

        Main_node *m = parse_line(line);
        if(m == NULL || add_node(table, m) == FAILURE)  // Backup line can be invalid or duplicate word is present
        {
            if(m != NULL)
                free_main(m);                        // It is freed as it is a duplicate word , so m was not attached
            printf("%s is not a valid saved database  (Problem is in line %d)\n",backup_name, line_no);
            fclose(fp);
            free_database(table);
            return FAILURE;
        }
        loaded++;
    }
    fclose(fp);

    if(loaded == 0)   // Checking for Empty Backup
    {
        printf("%s is Empty\n",backup_name);
        return FAILURE;
    }

    for(int i = 0; i < TABLE_SIZE; i++)   // Remove already loaded files
    {
        for(Main_node *m = table[i]; m != NULL; m = m->next)
        {
            for(Sub_node *s = m->sub_link; s != NULL; s = s->next)
            {
                remove_file(file_head, s->file_name);
            }
        }
    }

    return SUCCESS;
}


/*
Open Backup File
        |
Read Each Line
        |
parse_line()
        |
Create Main Node           -> Overall flow of the Update Database option
        |
add_node()
        |
Insert Into Hash Table
        |
All Lines Loaded ?
        |
       Yes
        |
Remove Loaded Files
        |
SUCCESS
*/

