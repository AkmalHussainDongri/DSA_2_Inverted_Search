#include "inverted.h"

int save_database(Main_node *table[], const char *file_name)
{
    FILE *fp = fopen(file_name, "w");
    if(fp == NULL)
        return FAILURE;

    for(int i = 0; i < TABLE_SIZE; i++)
    {
        for(Main_node *m = table[i]; m != NULL; m = m->next)
        {
            fprintf(fp, "#%d;%s;%d", i, m->word, m->file_count);    // It is printed at the start of the line

        for(Sub_node *s = m->sub_link; s != NULL; s = s->next)

            fprintf(fp, ";%s;%d", s->file_name, s->word_count);     // It is printed one line per file

        fprintf(fp, ";#\n");          // End marker or denoter
        }
    }
    fclose(fp);
    return SUCCESS;
}