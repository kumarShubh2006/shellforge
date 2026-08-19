#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <readline/readline.h>
#include <readline/history.h>

#include "lexer.h"
#include "parser.h"


int main(void)
{
    printf("====================================\n");
    printf("            Shellforge\n");
    printf("    A Unix Style Shell written in C\n");
    printf("====================================\n");


    while (1)
    {
        /*
         * Read command
         */

        char *line =
            readline("shellforge$ ");


        /*
         * Ctrl + D
         */

        if (line == NULL)
        {
            printf("\nGoodbye!\n");
            break;
        }


        /*
         * Empty line
         */

        if (strlen(line) == 0)
        {
            free(line);
            continue;
        }


        /*
         * Add to history
         */

        add_history(line);


        /*
         * --------------------
         * LEXER
         * --------------------
         */

        token_list tokens;

        token_list_init(&tokens);

        lexer(
            line,
            &tokens
        );


        /*
         * Print tokens
         */

        token_print(
            &tokens
        );


        /*
         * --------------------
         * PARSER
         * --------------------
         */

        pipeline p;

        if (!parse(
                &tokens,
                &p
            ))
        {
            free(line);
            continue;
        }


        /*
         * --------------------
         * PRINT PIPELINE
         * --------------------
         */

        pipeline_print(&p);


        /*
         * --------------------
         * EXIT
         * --------------------
         */

        if (
            p.command_count == 1 &&
            p.commands[0].argc > 0 &&
            strcmp(
                p.commands[0].argv[0],
                "exit"
            ) == 0
        )
        {
            free(line);

            printf("Exiting...\n");

            break;
        }


        /*
         * Free input line
         */

        free(line);
    }


    return 0;
}
