// ## DOCUMENTATION:

/*
Name : sowmeka
Reg.no : 26005_042
Start date :25/08/2026
End date : 02/09/2026

Description :
This project is about implementing an Inverted Index using the C programming language.

-> An Inverted Index is a data structure mainly used in search engines and document retrieval systems to perform fast searching operations.

-> In this project, multiple text files are taken as input and each word from the files is stored along with the file name and the number of times the word appears.

-> Instead of storing complete file data, the program stores:
      Word  -->  File information and occurrence count

-> The project uses linked lists to organize and manage the indexing data efficiently.

-> Each unique word is stored only once in the database, while duplicate words update the file count and word occurrence information.

-> Hashing techniques are used to reduce search time by storing words in different index positions based on their starting character.

-> The program supports important operations such as:
      - Creating the database
      - Updating the database
      - Searching for a word
      - Displaying the database
      - Saving the database into a file

-> Search operation becomes faster because the program directly checks the indexed location instead of scanning every file repeatedly.

-> Proper validation is implemented to handle invalid files, duplicate files, and incorrect user inputs.

-> Dynamic memory allocation is used to create nodes during runtime, helping the program efficiently manage memory.

-> This project improves understanding of:
      - Linked Lists
      - Hashing
      - File Handling
      - Dynamic Memory Allocation
      - Data Structures
      - Searching Techniques

-> Overall, this project gives practical knowledge about how search engines internally organize and retrieve data efficiently using indexing techniques.

*/


#include "inverted.h"

int validate_files(char *argv[], int argc)
{
    for (int i = 1; i < argc; i++)
    {
        char *ext = strrchr(argv[i], '.');

        if (ext == NULL || strcmp(ext, ".txt") != 0)
        {
            printf("%s : Not a .txt file\n", argv[i]);
            return 0;
        }

        for (int j = i + 1; j < argc; j++)
        {
            if (strcmp(argv[i], argv[j]) == 0)
            {
                printf("%s : Duplicate file\n", argv[i]);
                return 0;
            }
        }

        FILE *fp = fopen(argv[i], "r");

        if (fp == NULL)
        {
            printf("%s : File not found\n", argv[i]);
            return 0;
        }

        fseek(fp, 0, SEEK_END);

        if (ftell(fp) == 0)
        {
            printf("%s : Empty file\n", argv[i]);
            fclose(fp);
            return 0;
        }

        fclose(fp);
    }

    return 1;
}

int main(int argc, char *argv[])
{
    mainnode *hash[HASH_SIZE] = {NULL};

    int db_created = 0;
    int choice;
    char key[WORD_SIZE];

    while (1)
    {
        printf("\n------ INVERTED SEARCH MENU ------\n");
        printf("1. Create Database\n");
        printf("2. Display Database\n");
        printf("3. Search Word\n");
        printf("4. Save Database\n");
        printf("5. Update Database\n");
        printf("6. Exit\n");
        printf("----------------------------------\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
            {
                if (db_created)
                {
                    printf("Database already created.\n");
                    break;
                }

                if (argc < 2)
                {
                    printf("No files passed from command line\n");
                    break;
                }

                if (!validate_files(argv, argc))
                {
                    printf("Validation failed\n");
                    break;
                }

                int success = 1;

                for (int i = 1; i < argc; i++)
                {
                    if (!create_database(argv[i], hash))
                    {
                        success = 0;
                        break;
                    }
                }

                if (success)
                {
                    db_created = 1;
                    printf("Database created successfully\n");
                }
                else
                {
                    printf("Database creation failed\n");
                }

                break;
            }

            case 2:
            {
                if (!db_created)
                {
                    printf("Create database first\n");
                    break;
                }

                display_database(hash);
                break;
            }

            case 3:
            {
                if (!db_created)
                {
                    printf("Create database first\n");
                    break;
                }

                printf("Enter word to search: ");
                scanf("%49s", key);

                for (int i = 0; key[i] != '\0'; i++)
                {
                    key[i] = (char)tolower((unsigned char)key[i]);
                }

                search_database(hash, key);
                break;
            }

            case 4:
            {
                if (!db_created)
                {
                    printf("Create database first\n");
                    break;
                }

                save_database(hash);
                break;
            }

            case 5:
            {
                update_database(hash);
                db_created = 1;
                break;
            }

            case 6:
            {
                clear_database(hash);
                exit(0);
            }

            default:
                printf("Invalid choice\n");
        }
    }
}