#include "inverted.h"

void update_database(mainnode *hash[])
{
    char fname[FILE_SIZE];

    printf("Enter backup file name: ");
    scanf("%49s", fname);

    char *ext = strrchr(fname, '.');

    if (ext == NULL || strcmp(ext, ".txt") != 0)
    {
        printf("Only .txt files allowed\n");
        return;
    }

    FILE *fp = fopen(fname, "r");

    if (fp == NULL)
    {
        printf("File not found\n");
        return;
    }

    mainnode *temp_hash[HASH_SIZE] = {NULL};

    char line[512];
    int record_found = 0;

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        line[strcspn(line, "\n")] = '\0';

        int len = strlen(line);

        if (len < 2 || line[0] != '#' || line[len - 1] != '#')
        {
            printf("Invalid database file format\n");
            clear_database(temp_hash);
            fclose(fp);
            return;
        }

        line[len - 1] = '\0';

        char *token = strtok(line + 1, ";");

        if (token == NULL)
        {
            printf("Invalid database file format\n");
            clear_database(temp_hash);
            fclose(fp);
            return;
        }

        char *endptr;
        long index_long = strtol(token, &endptr, 10);

        if (*endptr != '\0' ||
            index_long < 0 ||
            index_long >= HASH_SIZE)
        {
            printf("Invalid hash index\n");
            clear_database(temp_hash);
            fclose(fp);
            return;
        }

        int index = (int)index_long;

        token = strtok(NULL, ";");

        if (token == NULL ||
            token[0] == '\0' ||
            strlen(token) >= WORD_SIZE)
        {
            printf("Invalid word in backup file\n");
            clear_database(temp_hash);
            fclose(fp);
            return;
        }

        mainnode *newm = malloc(sizeof(mainnode));

        if (newm == NULL)
        {
            printf("Memory allocation failed\n");
            clear_database(temp_hash);
            fclose(fp);
            return;
        }

        strcpy(newm->word, token);
        newm->slink = NULL;
        newm->next = temp_hash[index];

        temp_hash[index] = newm;

        token = strtok(NULL, ";");

        if (token == NULL)
        {
            printf("Invalid file count\n");
            clear_database(temp_hash);
            fclose(fp);
            return;
        }

        long fcount_long = strtol(token, &endptr, 10);

        if (*endptr != '\0' || fcount_long < 0)
        {
            printf("Invalid file count\n");
            clear_database(temp_hash);
            fclose(fp);
            return;
        }

        int fcount = (int)fcount_long;

        subnode *last = NULL;

        for (int i = 0; i < fcount; i++)
        {
            token = strtok(NULL, ";");

            if (token == NULL ||
                token[0] == '\0' ||
                strlen(token) >= FILE_SIZE)
            {
                printf("Invalid file name in backup\n");
                clear_database(temp_hash);
                fclose(fp);
                return;
            }

            subnode *news = malloc(sizeof(subnode));

            if (news == NULL)
            {
                printf("Memory allocation failed\n");
                clear_database(temp_hash);
                fclose(fp);
                return;
            }

            strcpy(news->fname, token);

            token = strtok(NULL, ";");

            if (token == NULL)
            {
                free(news);
                printf("Invalid word count in backup\n");
                clear_database(temp_hash);
                fclose(fp);
                return;
            }

            long count_long = strtol(token, &endptr, 10);

            if (*endptr != '\0' || count_long < 0)
            {
                free(news);
                printf("Invalid word count in backup\n");
                clear_database(temp_hash);
                fclose(fp);
                return;
            }

            news->count = (int)count_long;
            news->next = NULL;

            if (newm->slink == NULL)
                newm->slink = news;
            else
                last->next = news;

            last = news;
        }

        token = strtok(NULL, ";");

        if (token != NULL)
        {
            printf("Invalid extra data in backup file\n");
            clear_database(temp_hash);
            fclose(fp);
            return;
        }

        record_found = 1;
    }

    fclose(fp);

    if (!record_found)
    {
        printf("Backup file is empty\n");
        clear_database(temp_hash);
        return;
    }

    clear_database(hash);

    for (int i = 0; i < HASH_SIZE; i++)
    {
        hash[i] = temp_hash[i];
        temp_hash[i] = NULL;
    }

    printf("Database updated successfully from backup file\n");
}

void clear_database(mainnode *hash[])
{
    for (int i = 0; i < HASH_SIZE; i++)
    {
        mainnode *m = hash[i];

        while (m != NULL)
        {
            subnode *s = m->slink;

            while (s != NULL)
            {
                subnode *stmp = s;
                s = s->next;
                free(stmp);
            }

            mainnode *mtmp = m;
            m = m->next;

            free(mtmp);
        }

        hash[i] = NULL;
    }
}