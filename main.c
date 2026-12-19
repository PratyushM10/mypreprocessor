#include "header.h"
int main(int argc, char **argv)
{
    if (argc != 2)
    {
        printf("USAGE : ./mypreprocessor filename\n");
        return 1;
    }
    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL)
    {
        printf("File %s not found\n", argv[1]);
        return 1;
    }
    char output[100];

    strcpy(output, argv[1]);

    char *p = strrchr(output, '.');

    if (p != NULL)
        strcpy(p, ".i");
    FILE *fd=fopen(output, "w");
    if (fd == NULL)
    {
        printf("Output file cannot be opened\n");
        fclose(fd);
        return 1;
    }
    FILE *temp1 = tmpfile();
    FILE *temp2 = tmpfile();
    FILE *temp3 = tmpfile();

    if (temp1 == NULL || temp2 == NULL|| temp3==NULL)
    {
        printf("Temporary file cannot be created\n");
        if (temp1 != NULL)
            fclose(temp1);
        if (temp2 != NULL)
            fclose(temp2);
        if (temp3 != NULL)
            fclose(temp3);
        fclose(fp);
        fclose(fd);
        return 1;
    }

    comment_removal(fp, temp1);
    rewind(temp1);

    file_inclusion(temp1,temp2);
    rewind(temp2);

    comment_removal(temp2,temp3);
    rewind(temp3);
    macro_handler(temp3, fd);

    fclose(fp);
    fclose(fd);
    fclose(temp1);
    fclose(temp2);
    fclose(temp3);
    

    return 0;
}