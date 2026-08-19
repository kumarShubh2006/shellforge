#include <stdio.h>
#include <string.h>

#include "parser.h"


void command_init(command *cmd)
{
    cmd->argc = 0;

    cmd->input_file[0] = '\0';
    cmd->output_file[0] = '\0';

    cmd->has_input = 0;
    cmd->has_output = 0;

    cmd->append = 0;
    cmd->background = 0;
}


void pipeline_init(pipeline *p)
{
    p->command_count = 0;

    for (int i = 0; i < MAX_COMMANDS; i++)
    {
        command_init(&p->commands[i]);
    }
}


int parse(const token_list *tokens, pipeline *p)
{
    pipeline_init(p);

    if (tokens == NULL || tokens->count == 0)
    {
        return 0;
    }

    /*
     * First command
     */
    p->command_count = 1;

    int current = 0;

    int i = 0;


    while (i < tokens->count)
    {
      const  token *t = &tokens->tokens[i];

        command *cmd = &p->commands[current];


        /*
         * -------------------------
         * TOKEN_WORD
         * -------------------------
         */

        if (t->type == TOKEN_WORD)
        {
            if (cmd->argc >= MAX_ARGS - 1)
            {
                printf("Error: too many arguments\n");
                return 0;
            }

            strcpy(
                cmd->argv[cmd->argc],
                t->text
            );

            cmd->argc++;

            i++;

            continue;
        }


        /*
         * -------------------------
         * TOKEN_INPUT <
         * -------------------------
         */

        if (t->type == TOKEN_INPUT)
        {
            /*
             * There must be a WORD
             * after <
             */

            if (i + 1 >= tokens->count ||
                tokens->tokens[i + 1].type != TOKEN_WORD)
            {
                printf(
                    "Error: filename expected after <\n"
                );

                return 0;
            }

            strcpy(
                cmd->input_file,
                tokens->tokens[i + 1].text
            );

            cmd->has_input = 1;

            i += 2;

            continue;
        }


        /*
         * -------------------------
         * TOKEN_OUTPUT >
         * -------------------------
         */

        if (t->type == TOKEN_OUTPUT)
        {
            /*
             * There must be a WORD
             * after >
             */

            if (i + 1 >= tokens->count ||
                tokens->tokens[i + 1].type != TOKEN_WORD)
            {
                printf(
                    "Error: filename expected after >\n"
                );

                return 0;
            }

            strcpy(
                cmd->output_file,
                tokens->tokens[i + 1].text
            );

            cmd->has_output = 1;

            cmd->append = 0;

            i += 2;

            continue;
        }


        /*
         * -------------------------
         * TOKEN_APPEND >>
         * -------------------------
         */

        if (t->type == TOKEN_APPEND)
        {
            /*
             * There must be a WORD
             * after >>
             */

            if (i + 1 >= tokens->count ||
                tokens->tokens[i + 1].type != TOKEN_WORD)
            {
                printf(
                    "Error: filename expected after >>\n"
                );

                return 0;
            }

            strcpy(
                cmd->output_file,
                tokens->tokens[i + 1].text
            );

            cmd->has_output = 1;

            cmd->append = 1;

            i += 2;

            continue;
        }


        /*
         * -------------------------
         * TOKEN_BACKGROUND &
         * -------------------------
         */

        if (t->type == TOKEN_BACKGROUND)
        {
            cmd->background = 1;

            i++;

            continue;
        }


        /*
         * -------------------------
         * TOKEN_PIPE |
         * -------------------------
         */

        if (t->type == TOKEN_PIPE)
        {
            /*
             * There must be a command
             * before the pipe.
             */

            if (cmd->argc == 0)
            {
                printf(
                    "Error: command expected before |\n"
                );

                return 0;
            }


            /*
             * Check command limit
             */

            if (p->command_count >= MAX_COMMANDS)
            {
                printf(
                    "Error: too many commands in pipeline\n"
                );

                return 0;
            }


            /*
             * Move to next command
             */

            current++;

            p->command_count++;

            command_init(
                &p->commands[current]
            );

            i++;

            continue;
        }


        /*
         * -------------------------
         * TOKEN_END
         * -------------------------
         */

        if (t->type == TOKEN_END)
        {
            /*
             * Make sure the final command
             * actually contains something.
             */

            if (cmd->argc == 0)
            {
                printf(
                    "Error: command expected\n"
                );

                return 0;
            }

            return 1;
        }


        /*
         * -------------------------
         * UNKNOWN TOKEN
         * -------------------------
         */

        printf(
            "Error: unknown token: %s\n",
            t->text
        );

        return 0;
    }


    return 1;
}


void pipeline_print(const pipeline *p)
{
    printf("\n");
    printf("========== PIPELINE ==========\n\n");


    for (int i = 0; i < p->command_count; i++)
    {
        const command *cmd =
            &p->commands[i];


        printf("Command %d\n", i + 1);

        printf("------------------------------\n");


        /*
         * Arguments
         */

        printf("Arguments\n");

        for (int j = 0; j < cmd->argc; j++)
        {
            printf(
                "argv[%d] = %s\n",
                j,
                cmd->argv[j]
            );
        }


        /*
         * Input
         */

        if (cmd->has_input)
        {
            printf(
                "Input     : %s\n",
                cmd->input_file
            );
        }
        else
        {
            printf(
                "Input     : None\n"
            );
        }


        /*
         * Output
         */

        if (cmd->has_output)
        {
            printf(
                "Output    : %s\n",
                cmd->output_file
            );
        }
        else
        {
            printf(
                "Output    : None\n"
            );
        }


        /*
         * Append
         */

        if (cmd->append)
        {
            printf(
                "Append    : Yes\n"
            );
        }
        else
        {
            printf(
                "Append    : No\n"
            );
        }


        /*
         * Background
         */

        if (cmd->background)
        {
            printf(
                "Background: Yes\n"
            );
        }
        else
        {
            printf(
                "Background: No\n"
            );
        }


        printf("------------------------------\n");
    }


    printf("==============================\n");
}
