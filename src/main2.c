#include <stdio.h>
#include <string.h>
#include "lexer.h"
#include "token.h"

int main()
{
    char input[1024];
    token_list list;

    printf("Shellforge Milestone 2\n");
    printf("Enter command: ");

    while (fgets(input, sizeof(input), stdin))
    {
        input[strcspn(input, "\n")] = '\0';

        if (strcmp(input, "exit") == 0)
            break;

        lexer(input, &list);

        token_print(&list);

        printf("\nShellforge$ ");
    }

    return 0;
}
