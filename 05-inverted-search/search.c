#include "inverted.h"

void search_database(mainnode *hash[], char *key)
{
    if (key == NULL || key[0] == '\0')
    {
        printf("Word not found in database\n");
        return;
    }

    int index = tolower((unsigned char)key[0]) - 'a';

    if (index < 0 || index >= HASH_SIZE)
    {
        printf("Word not found in database\n");
        return;
    }

    mainnode *mtemp = hash[index];

    while (mtemp != NULL)
    {
        if (strcmp(mtemp->word, key) == 0)
        {
            printf("\nWord found: %s\n", key);

            subnode *stemp = mtemp->slink;

            while (stemp != NULL)
            {
                printf("File: %s  Count: %d\n",
                       stemp->fname,
                       stemp->count);

                stemp = stemp->next;
            }

            return;
        }

        mtemp = mtemp->next;
    }

    printf("Word not found in database\n");
}