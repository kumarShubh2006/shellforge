#ifndef PARSER_H
#define PARSER_H

#include "token.h"

#define MAX_COMMANDS 50
#define MAX_ARGS 50

typedef struct
{
    char argv[MAX_ARGS][MAX_TOKEN_LEN];
    int argc;

    char input_file[MAX_TOKEN_LEN];
    char output_file[MAX_TOKEN_LEN];

    int has_input;
    int has_output;
    int append;
    int background;

} command;

typedef struct
{
    command commands[MAX_COMMANDS];
    int command_count;

} pipeline;

void command_init(command *cmd);

void pipeline_init(pipeline *p);

int parse(const token_list *tokens, pipeline *p);

void pipeline_print(const pipeline *p);

#endif
