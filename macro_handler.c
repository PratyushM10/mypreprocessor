
#include "header.h"

struct macro
{
    char name[100];
    char arg[100];
    char value[500];
    int type;
} m[100];

int macro_count = 0;

int is_start(int c)
{
    return (c >= 'A' && c <= 'Z') ||
           (c >= 'a' && c <= 'z') || c == '_';
}

int is_part(int c)
{
    return is_start(c) || (c >= '0' && c <= '9');
}

int skip_space(char *s, int i)
{
    while (s[i] == ' ' || s[i] == '\t')
        i++;

    return i;
}
int get_word(char *s, int i, char *word)
{
    int j = 0;

    while (is_part(s[i]))
    {
        if (j < 99)
            word[j++] = s[i];

        i++;
    }

    word[j] = '\0';
    return i;
}
int find_macro(char *word)
{
    int k;

    for (k = 0; k < macro_count; k++)
    {
        if (strcmp(word, m[k].name) == 0)
            return k;
    }

    return -1;
}
void add_macro(char *s, int i)
{
    struct macro temp = {0};
    int j, old;

    i = skip_space(s, i);
    i = get_word(s, i, temp.name);

    if (temp.name[0] == '\0')
        return;
    if (s[i] == '(')
    {
        temp.type = 1;
        i++;

        i = skip_space(s, i);
        i = get_word(s, i, temp.arg);
        i = skip_space(s, i);

        if (s[i] != ')')
            return;

        i++;
    }
    i = skip_space(s, i);
    j = 0;

    while (s[i] != '\n' && s[i] != '\r' && s[i] != '\0')
    {
        if (j < 499)
            temp.value[j++] = s[i];

        i++;
    }

    temp.value[j] = '\0';
    old = find_macro(temp.name);

    if (old != -1)
    {
        m[old] = temp;
        return;
    }

    if (macro_count >= 100)
        return;

    m[macro_count++] = temp;
}
void remove_macro(char *s, int i)
{
    char name[100];
    int k, j;

    i = skip_space(s, i);
    get_word(s, i, name);

    k = find_macro(name);

    if (k == -1)
        return;

    for (j = k; j < macro_count - 1; j++)
        m[j] = m[j + 1];

    macro_count--;
}
int get_actual(char *s, int i, char *actual)
{
    int a = 0, depth = 1, quote = 0;

    i++;

    while (s[i] && depth > 0)
    {
        if (quote)
        {
            if (s[i] == '\\' && s[i + 1])
            {
                if (a < 499)
                    actual[a++] = s[i++];

                if (a < 499)
                    actual[a++] = s[i++];

                continue;
            }

            if (s[i] == quote)
                quote = 0;
        }
        else
        {
            if (s[i] == '"' || s[i] == '\'')
                quote = s[i];

            else if (s[i] == '(')
                depth++;

            else if (s[i] == ')')
                depth--;
        }

        if (depth > 0 && a < 499)
            actual[a++] = s[i];

        i++;
    }

    actual[a] = '\0';

    if (depth != 0)
        return -1;

    return i;
}
void put_value(FILE *fd, int k, char *actual)
{
    char word[100];
    int v = 0, quote = 0;

    while (m[k].value[v])
    {
        if (quote)
        {
            fputc(m[k].value[v], fd);

            if (m[k].value[v] == '\\' && m[k].value[v + 1])
            {
                v++;
                fputc(m[k].value[v], fd);
            }
            else if (m[k].value[v] == quote)
                quote = 0;

            v++;
        }
        else if (m[k].value[v] == '"' ||
                 m[k].value[v] == '\'')
        {
            quote = m[k].value[v];
            fputc(m[k].value[v++], fd);
        }
        else if (is_start(m[k].value[v]))
        {
            v = get_word(m[k].value, v, word);

            if (strcmp(word, m[k].arg) == 0)
                fputs(actual, fd);
            else
                fputs(word, fd);
        }
        else
        {
            fputc(m[k].value[v], fd);
            v++;
        }
    }
}
void macro_handler(FILE *fp, FILE *fd)
{
    char s[1024], word[100], actual[500];
    int i, k, next, end, quote;

    while (fgets(s, sizeof(s), fp))
    {
        i = skip_space(s, 0);
        if (strncmp(s + i, "#define", 7) == 0 &&
            (s[i + 7] == ' ' || s[i + 7] == '\t'))
        {
            add_macro(s, i + 7);
            continue;
        }
        if (strncmp(s + i, "#undef", 6) == 0 &&
            (s[i + 6] == ' ' || s[i + 6] == '\t'))
        {
            remove_macro(s, i + 6);
            continue;
        }

        i = 0;

        while (s[i])
        {
            if (s[i] == '"' || s[i] == '\'')
            {
                quote = s[i];
                fputc(s[i++], fd);

                while (s[i] && s[i] != quote)
                {
                    if (s[i] == '\\' && s[i + 1])
                        fputc(s[i++], fd);

                    fputc(s[i++], fd);
                }

                if (s[i])
                    fputc(s[i++], fd);
            }
            else if (is_start(s[i]))
            {
                i = get_word(s, i, word);
                k = find_macro(word);

                if (k == -1)
                    fputs(word, fd);

                else if (m[k].type == 0)
                    fputs(m[k].value, fd);

                else
                {
                    next = skip_space(s, i);
                    end = -1;

                    if (s[next] == '(')
                        end = get_actual(s, next, actual);

                    if (end == -1)
                        fputs(word, fd);
                    else
                    {
                        put_value(fd, k, actual);
                        i = end;
                    }
                }
            }
            else
            {
                fputc(s[i], fd);
                i++;
            }
        }
    }
}
