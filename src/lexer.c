#include <ctype.h>
#include <string.h>
#include "lexer.h"

void lexer(const char *input, token_list *list)
{
    token_list_init(list);

    int i = 0;

    while (input[i] != '\0')
    {
        /* Skip spaces */
        if (isspace((unsigned char)input[i]))
        {
            i++;
            continue;
        }

        /* Pipe | */
        if (input[i] == '|')
        {
            token_add(list, TOKEN_PIPE, "|");
            i++;
            continue;
        }

        /* Input < */
        if (input[i] == '<')
        {
            token_add(list, TOKEN_INPUT, "<");
            i++;
            continue;
        }

        /* Output > or Append >> */
        if (input[i] == '>')
        {
            if (input[i + 1] == '>')
            {
                token_add(list, TOKEN_APPEND, ">>");
                i += 2;
            }
            else
            {
                token_add(list, TOKEN_OUTPUT, ">");
                i++;
            }

            continue;
        }

        /* Background & */
        if (input[i] == '&')
        {
            token_add(list, TOKEN_BACKGROUND, "&");
            i++;
            continue;
        }

        /* Single or double quoted word */
        if (input[i] == '\'' || input[i] == '"')
        {
            char quote = input[i];
            char word[MAX_TOKEN_LEN];
            int j = 0;

            i++;

            while (input[i] != '\0' &&
                   input[i] != quote &&
                   j < MAX_TOKEN_LEN - 1)
            {
                word[j++] = input[i++];
            }

            word[j] = '\0';

            /* Skip closing quote */
            if (input[i] == quote)
                i++;

            token_add(list, TOKEN_WORD, word);

            continue;
        }

        /* Normal word */
        {
            char word[MAX_TOKEN_LEN];
            int j = 0;

            while (input[i] != '\0' &&
                   !isspace((unsigned char)input[i]) &&
                   input[i] != '|' &&
                   input[i] != '<' &&
                   input[i] != '>' &&
                   input[i] != '&' &&
                   j < MAX_TOKEN_LEN - 1)
            {
                /* Handle escape character */
                if (input[i] == '\\' && input[i + 1] != '\0')
                {
                    i++;
                    word[j++] = input[i++];
                }
                else
                {
                    word[j++] = input[i++];
                }
            }

            word[j] = '\0';

            if (j > 0)
                token_add(list, TOKEN_WORD, word);
        }
    }

    token_add(list, TOKEN_END, "END");
}
