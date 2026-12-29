#include <stdio.h>
#include <string.h>
#include "header.h"

void view_tag(const char *file)
{
    FILE *fp = fopen(file, "rb");

    if (!fp)
    {
        printf(RED "File open error\n" RESET);
        return;
    }

    unsigned char header[10];

    if (fread(header, 1, 10, fp) != 10)
    {
        printf(RED "Invalid MP3 file\n" RESET);
        fclose(fp);
        return;
    }

    if (memcmp(header, "ID3", 3) != 0)
    {
        printf(RED "No ID3 tag found\n" RESET);
        fclose(fp);
        return;
    }

    int tag_size = syncsafe_to_int(&header[6]);
    long tag_end = tag_size + 10;

    while (ftell(fp) < tag_end)
    {
        char id[5] = {0};
        unsigned char size_bytes[4];

        /* Read frame ID */
        if (fread(id, 1, 4, fp) != 4)
            break;

        /* Empty frame ID means no more frames */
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

        /*
         * Make sure the frame does not go beyond
         * the ID3 tag.
         */
        long frame_data_start = ftell(fp);

        if (frame_data_start + size > tag_end)
        {
            printf(RED "Invalid frame size\n" RESET);
            break;
        }

        /* Handle common text frames */
        if (!strncmp(id, "TIT2", 4) ||
            !strncmp(id, "TPE1", 4) ||
            !strncmp(id, "TALB", 4) ||
            !strncmp(id, "TYER", 4) ||
            !strncmp(id, "TCON", 4))
        {
            if (size > 0)
            {
                /* Skip text encoding byte */
                fseek(fp, 1, SEEK_CUR);

                int text_size = size - 1;

                char data[256] = {0};

                /*
                 * Never read more than 255 characters
                 * because data can hold only 256 bytes
                 * including '\0'.
                 */
                int read_size = text_size;

                if (read_size > 255)
                    read_size = 255;

                if (read_size > 0)
                {
                    fread(data, 1, read_size, fp);
                    data[read_size] = '\0';
                }

                /*
                 * If the frame contains more data than
                 * our buffer can hold, skip the remaining
                 * bytes safely.
                 */
                if (text_size > read_size)
                {
                    fseek(fp, text_size - read_size, SEEK_CUR);
                }

                if (!strncmp(id, "TIT2", 4))
                    printf(CYAN "Title   : %s\n" RESET, data);

                if (!strncmp(id, "TPE1", 4))
                    printf(CYAN "Artist  : %s\n" RESET, data);

                if (!strncmp(id, "TALB", 4))
                    printf(CYAN "Album   : %s\n" RESET, data);

                if (!strncmp(id, "TYER", 4))
                    printf(CYAN "Year    : %s\n" RESET, data);

                if (!strncmp(id, "TCON", 4))
                    printf(CYAN "Genre   : %s\n" RESET, data);
            }
        }

        /* Handle comment frame */
        else if (!strncmp(id, "COMM", 4))
        {
            char comment[256] = {0};

            /*
             * COMM frame structure:
             *
             * 1 byte  - Encoding
             * 3 bytes - Language
             * n bytes - Short description
             * n bytes - Actual comment
             */

            if (size >= 4)
            {
                /* Skip encoding + language */
                fseek(fp, 4, SEEK_CUR);

                int remaining = size - 4;
                int desc_len = 0;
                int ch;

                /*
                 * Find the end of the short description.
                 * We never read beyond this COMM frame.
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

                /* Remaining bytes are the actual comment */
                remaining -= desc_len;

                if (remaining > 0)
                {
                    int read_size = remaining;

                    /*
                     * Protect comment[256].
                     */
                    if (read_size > 255)
                        read_size = 255;

                    fread(comment, 1, read_size, fp);

                    comment[read_size] = '\0';

                    /*
                     * Skip any remaining comment bytes
                     * that could not fit in our buffer.
                     */
                    if (remaining > read_size)
                    {
                        fseek(fp, remaining - read_size, SEEK_CUR);
                    }
                }
            }

            printf(CYAN "Comment : %s\n" RESET, comment);
        }

        /* Skip unknown or unsupported frames */
        else
        {
            fseek(fp, size, SEEK_CUR);
        }
    }

    fclose(fp);
}