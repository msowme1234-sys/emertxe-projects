#include "inverted.h"

int create_database(char *fname, mainnode *hash[])
{
    FILE *fp = fopen(fname, "r");

    if (fp == NULL)
        return 0;

    char word[WORD_SIZE];

    while (fscanf(fp, "%49s", word) == 1)
    {
        for (int i = 0; word[i] != '\0'; i++)
        {
            word[i] = (char)tolower((unsigned char)word[i]);
        }

        if (!isalpha((unsigned char)word[0]))
            continue;

        int index = word[0] - 'a';

        if (index < 0 || index >= HASH_SIZE)
            continue;

        mainnode *mtemp = hash[index];

        while (mtemp != NULL)
        {
            if (strcmp(mtemp->word, word) == 0)
                break;

            mtemp = mtemp->next;
        }

        if (mtemp == NULL)
        {
            mainnode *newm = malloc(sizeof(mainnode));

            if (newm == NULL)
            {
                fclose(fp);
                return 0;
            }

            strcpy(newm->word, word);
            newm->slink = NULL;
            newm->next = hash[index];

            hash[index] = newm;

            subnode *news = malloc(sizeof(subnode));

            if (news == NULL)
            {
                hash[index] = newm->next;
                free(newm);
                fclose(fp);
                return 0;
            }

            strcpy(news->fname, fname);
            news->count = 1;
            news->next = NULL;

            newm->slink = news;
        }
        else
        {
            subnode *stemp = mtemp->slink;

            while (stemp != NULL)
            {
                if (strcmp(stemp->fname, fname) == 0)
                {
                    stemp->count++;
                    break;
                }

                if (stemp->next == NULL)
                    break;

                stemp = stemp->next;
            }

            if (stemp == NULL || strcmp(stemp->fname, fname) != 0)
            {
                subnode *news = malloc(sizeof(subnode));

                if (news == NULL)
                {
                    fclose(fp);
                    return 0;
                }

                strcpy(news->fname, fname);
                news->count = 1;
                news->next = NULL;

                if (stemp == NULL)
                    mtemp->slink = news;
                else
                    stemp->next = news;
            }
        }
    }

    fclose(fp);
    return 1;
}