
#include "header.h"

void file_inclusion(FILE *fp, FILE *fd)
{
    char s[500], filename[100];
    char *p, *q;
    int ch, len, last, system_header;
    FILE *inc;

    while (fgets(s, sizeof(s), fp))
    {
        p = s;

        while (*p == ' ' || *p == '\t')
            p++;

        if (strncmp(p, "#include", 8) == 0 &&
            (p[8] == ' ' || p[8] == '\t'))
        {
            p = p + 8;

            while (*p == ' ' || *p == '\t')
                p++;

            system_header = 0;
            q = NULL;

            if (*p == '"')
                q = strchr(p + 1, '"');

            else if (*p == '<')
            {
                q = strchr(p + 1, '>');
                system_header = 1;
            }

            if (q != NULL)
            {
                len = q - p - 1;

                if (len > 0 && len < (int)sizeof(filename))
                {
                    strncpy(filename, p + 1, len);
                    filename[len] = '\0';

                    inc = fopen(filename, "r");

                    if (inc == NULL)
                    {
                        if (system_header)
                        {
                            fputs(s, fd);
                            continue;
                        }

                        printf("Header file %s not found\n", filename);
                        fputs(s, fd);
                        continue;
                    }

                    last = '\n';

                    while ((ch = fgetc(inc)) != EOF)
                    {
                        fputc(ch, fd);
                        last = ch;
                    }

                    if (last != '\n')
                        fputc('\n', fd);

                    fclose(inc);
                    continue;
                }
            }
        }

        fputs(s, fd);
    }
}
