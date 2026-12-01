#include "inverted.h"

void display_database(Main_node *table[])
{
    printf("------------------------------------------------------------\n");
    printf("%-6s %-20s %-6s %s\n", "Index", "Word", "Files", "File (word count)");
    printf("------------------------------------------------------------\n");

    for (int i = 0; i < TABLE_SIZE; i++)            // go through all 28 buckets
    {
        Main_node *m = table[i];
        while (m != NULL)                           // go through every word in the bucket
        {
            printf("%-6d %-20s %-6d", i, m->word, m->file_count);

            Sub_node *s = m->sub_link;
            while (s != NULL)                       // go through every file of the word
            {
                printf(" %s(%d)", s->file_name, s->word_count);
                s = s->next;
            }
            printf("\n");                           // end the line ONCE, after all files

            m = m->next;
        }
    }
    printf("------------------------------------------------------------\n");
}