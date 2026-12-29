#include "inverted.h"

void save_database(mainnode *hash[])
{
    char fname[FILE_SIZE];

    printf("Enter file name to save database: ");
    scanf("%49s", fname);

    char *ext = strrchr(fname, '.');

    if (ext == NULL || strcmp(ext, ".txt") != 0)
    {
        printf("File must be .txt\n");
        return;
    }

    FILE *fp = fopen(fname, "w");

    if (fp == NULL)
    {
        printf("Unable to create file\n");
        return;
    }

    for (int i = 0; i < HASH_SIZE; i++)
    {
        mainnode *mtemp = hash[i];

        while (mtemp != NULL)
        {
            int file_count = 0;

            subnode *stemp = mtemp->slink;

            while (stemp != NULL)
            {
                file_count++;
                stemp = stemp->next;
            }

            fprintf(fp, "#%d;%s;%d;",
                    i,
                    mtemp->word,
                    file_count);

            stemp = mtemp->slink;

            while (stemp != NULL)
            {
                fprintf(fp, "%s;%d;",
                        stemp->fname,
                        stemp->count);

                stemp = stemp->next;
            }

            fprintf(fp, "#\n");

            mtemp = mtemp->next;
        }
    }

    fclose(fp);

    printf("Database saved successfully in %s\n", fname);
}