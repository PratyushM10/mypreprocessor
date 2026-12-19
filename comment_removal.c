
#include "header.h"

void comment_removal(FILE *fp, FILE *fd)
{
    int ch;
    int blank = 0;

    while ((ch = fgetc(fp)) != EOF)
    {
        if (ch == '/')
        {
            ch = fgetc(fp);

            if (ch == '/')
            {
                while ((ch = fgetc(fp)) != EOF && ch != '\n')
                    ;

                if (ch == '\n')
                {
                    if (blank == 0)
                        fputc('\n', fd);
                    blank = 1;
                }
            }
            else if (ch == '*')
            {
                while ((ch = fgetc(fp)) != EOF)
                {
                    if (ch == '*')
                    {
                        ch = fgetc(fp);
                        if (ch == '/')
                            break;
                    }
                }
            }
            else
            {
                fputc('/', fd);

                if (ch != EOF)
                    fputc(ch, fd);

                blank = 0;
            }
        }
        else if (ch == '\n')
        {
            if (blank == 0)
                fputc('\n', fd);

            blank = 1;
        }
        else
        {
            fputc(ch, fd);
            if (ch != ' ' && ch != '\t')
                blank = 0;
        }
    }
}
