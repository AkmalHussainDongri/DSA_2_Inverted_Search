#include "inverted.h"

int search_database(Main_node *table[], const char *word)
{
    Main_node *m = table[hash_index(word[0])];        // To search only for that one bucket rather than traversing all the table

    while(m != NULL && strcmp(m->word, word) != 0)
        m = m->next;

    if(m == NULL)                     //If word is not present so m will be NULL
    {
        printf("Word -> \"%s\" -> is not present in the database\n", word);
        return FAILURE;
    }

    printf("Word -> \"%s\" -> is present in %d file(s): \n", m->word, m->file_count);
    for(Sub_node *s = m->sub_link; s != NULL; s = s->next)
    {
        printf(" %-20s : %d time(s) \n", s->file_name, s->word_count);
    }

    return SUCCESS;
}