#include "header.h"

void comment_removal(FILE *fp, FILE *fd)
{
    int ch;
    //FILE *fd = fopen("output.txt", "w");

    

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
                    fputc('\n', fd);
            }
            else if(ch == '*')
            {
                while ((ch = fgetc(fp)) != EOF)
                {
                    if (ch == '*')
                    {
                        ch = fgetc(fp);
                        if (ch == '/')
                            break;
                         if (ch == '\n')
                            fputc('\n', fd);
                    }
                }
            }

            else
            {
                fputc('/', fd);

                if (ch != EOF)
                    fputc(ch, fd);
            }
        }
        else
        {
            fputc(ch, fd);
        }
    }

    //fclose(fd);
}