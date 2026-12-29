#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "header.h"

int syncsafe_to_int(unsigned char s[4])
{
    return ((s[0] & 0x7F) << 21) |
           ((s[1] & 0x7F) << 14) |
           ((s[2] & 0x7F) << 7) |
           (s[3] & 0x7F);
}

void edit_tag(const char *filename, char option, const char *value)
{
    FILE *fp = fopen(filename, "r+b");

    if (!fp)
    {
        printf(RED "File open error\n" RESET);
        return;
    }

    unsigned char header[10];

    /* Read ID3 header */
    if (fread(header, 1, 10, fp) != 10)
    {
        printf(RED "Invalid MP3 file\n" RESET);
        fclose(fp);
        return;
    }

    /* Check ID3 signature */
    if (memcmp(header, "ID3", 3) != 0)
    {
        printf(RED "No ID3 tag found\n" RESET);
        fclose(fp);
        return;
    }

    int tag_size = syncsafe_to_int(&header[6]);
    long tag_end = tag_size + 10;

    int found = 0;

    while (ftell(fp) < tag_end)
    {
        char id[5] = {0};
        unsigned char size_bytes[4];

        /* Read frame ID */
        if (fread(id, 1, 4, fp) != 4)
            break;

        if (id[0] == '\0')
            break;

        /* Read frame size */
        if (fread(size_bytes, 1, 4, fp) != 4)
            break;

        int size =
            (size_bytes[0] << 24) |
            (size_bytes[1] << 16) |
            (size_bytes[2] << 8) |
            size_bytes[3];

        /* Skip frame flags */
        if (fseek(fp, 2, SEEK_CUR) != 0)
            break;

        long frame_data_start = ftell(fp);

        /* Make sure frame stays inside ID3 tag */
        if (frame_data_start + size > tag_end)
        {
            printf(RED "Invalid frame size\n" RESET);
            break;
        }

        char target_id[5] = {0};

        if (option == 't')
            strcpy(target_id, "TIT2");
        else if (option == 'a')
            strcpy(target_id, "TPE1");
        else if (option == 'A')
            strcpy(target_id, "TALB");
        else if (option == 'y')
            strcpy(target_id, "TYER");
        else if (option == 'g')
            strcpy(target_id, "TCON");
        else if (option == 'c')
            strcpy(target_id, "COMM");
        else
        {
            printf(RED "Invalid option\n" RESET);
            fclose(fp);
            return;
        }

        /* Check whether this is the required frame */
        if (strncmp(id, target_id, 4) == 0)
        {
            found = 1;

            /*
             * Text frame
             *
             * Frame data:
             * 1 byte  - encoding
             * remaining bytes - text
             */
            if (option != 'c')
            {
                if (size < 1)
                {
                    printf(RED "Invalid text frame\n" RESET);
                    break;
                }

                /* Skip encoding byte */
                if (fseek(fp, 1, SEEK_CUR) != 0)
                    break;

                int old_text_size = size - 1;
                int new_text_size = strlen(value);

                /*
                 * New text must fit inside the existing frame.
                 * We don't resize the MP3 file here.
                 */
                if (new_text_size > old_text_size)
                {
                    printf(RED "New value is too long\n" RESET);
                    fclose(fp);
                    return;
                }

                long text_position = ftell(fp);

                /* Write new value */
                if (fwrite(value, 1, new_text_size, fp) !=
                    (size_t)new_text_size)
                {
                    printf(RED "Write error\n" RESET);
                    fclose(fp);
                    return;
                }

                /*
                 * Fill remaining space with zeros.
                 */
                int remaining = old_text_size - new_text_size;

                for (int i = 0; i < remaining; i++)
                {
                    fputc('\0', fp);
                }

                (void)text_position;

                printf(GREEN "Tag updated successfully\n" RESET);
                fclose(fp);
                return;
            }

            /*
             * COMM frame
             *
             * Structure:
             *
             * 1 byte  - Encoding
             * 3 bytes - Language
             * n bytes - Short description
             * n bytes - Comment
             */
            else
            {
                if (size < 4)
                {
                    printf(RED "Invalid COMM frame\n" RESET);
                    break;
                }

                /* Skip encoding + language */
                if (fseek(fp, 4, SEEK_CUR) != 0)
                    break;

                int remaining = size - 4;
                int desc_len = 0;
                int ch;

                /*
                 * Find the end of short description.
                 *
                 * IMPORTANT:
                 * We only search inside this COMM frame.
                 * This fixes the previous infinite/out-of-frame
                 * reading problem.
                 */
                while (desc_len < remaining)
                {
                    ch = fgetc(fp);

                    if (ch == EOF)
                        break;

                    desc_len++;

                    if (ch == '\0')
                        break;
                }

                if (desc_len > remaining)
                {
                    printf(RED "Invalid COMM frame\n" RESET);
                    break;
                }

                int comment_size = remaining - desc_len;
                int new_comment_size = strlen(value);

                /*
                 * We cannot make the frame larger.
                 */
                if (new_comment_size > comment_size)
                {
                    printf(RED "New comment is too long\n" RESET);
                    fclose(fp);
                    return;
                }

                /* Write new comment */
                if (fwrite(value, 1, new_comment_size, fp) !=
                    (size_t)new_comment_size)
                {
                    printf(RED "Write error\n" RESET);
                    fclose(fp);
                    return;
                }

                /*
                 * Fill remaining comment space with zeros.
                 */
                int remaining_space = comment_size - new_comment_size;

                for (int i = 0; i < remaining_space; i++)
                {
                    fputc('\0', fp);
                }

                printf(GREEN "Tag updated successfully\n" RESET);
                fclose(fp);
                return;
            }
        }
        else
        {
            /* Skip unsupported/unwanted frame */
            if (fseek(fp, size, SEEK_CUR) != 0)
                break;
        }
    }

    fclose(fp);

    if (!found)
    {
        printf(RED "Requested tag not found\n" RESET);
    }
}