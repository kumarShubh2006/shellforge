#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <readline/readline.h>
#include <readline/history.h>

#include "lexer.h"
#include "token.h"

int main(void)
{
    char *input;
    token_list list;

    printf("=====================================\n");
    printf("           Shellforge\n");
    printf("     A Unix Style Shell written in C\n");
    printf("=====================================\n");

    while (1)
    {
        input = readline("shellforge$ ");

        /* Ctrl + D */
        if (input == NULL)
        {
            printf("\n");
            break;
        }

        /* Ignore empty commands */
        if (strlen(input) == 0)
        {
            free(input);
            continue;
        }

        /* Exit command */
        if (strcmp(input, "exit") == 0)
        {
            free(input);
            break;
        }

        /* Save command in history */
        add_history(input);

        /* Send command to lexer */
        lexer(input, &list);

        /* Display tokens */
        token_print(&list);

        free(input);
    }

    return 0;
}
