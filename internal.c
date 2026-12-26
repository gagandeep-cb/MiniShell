#include "main.h"

extern int status;

void execute_internal_commands(char *input_string)
{
    // 1. exit
    // 2. pwd
    // 3. cd
    // 4. echo

    if (strcmp(input_string, "exit") == 0)
    {
        exit(0);
    }

    else if (strcmp(input_string, "pwd") == 0)
    {
        char buff[1024];

        if (getcwd(buff, sizeof(buff)) != NULL)
        {
            printf("%s\n", buff);
        }
        else
        {
            perror("pwd");
        }
    }

    else if (strcmp(input_string, "cd") == 0)
    {
        char *path = getenv("HOME");

        if (path != NULL && chdir(path) == -1)
        {
            perror("cd");
        }
    }

    else if (strncmp(input_string, "cd ", 3) == 0)
    {
        if (chdir(&input_string[3]) == -1)
        {
            perror("cd");
        }
    }

    else if (strncmp(input_string, "echo", 4) == 0)
    {
        // echo $SHELL
        if (strcmp(input_string, "echo $SHELL") == 0)
        {
            char *get = getenv("SHELL");

            if (get != NULL)
            {
                printf("%s\n", get);
            }
        }

        // echo $?
        else if (strcmp(input_string, "echo $?") == 0)
        {
            if (WIFEXITED(status))
            {
                printf("%d\n", WEXITSTATUS(status));
            }
            else
            {
                printf("%d\n", status);
            }
        }

        // echo $$
        else if (strcmp(input_string, "echo $$") == 0)
        {
            printf("%d\n", getpid());
        }

        // echo normal text
        else if (strncmp(input_string, "echo ", 5) == 0)
        {
            printf("%s\n", &input_string[5]);
        }
        else if (strcmp(input_string, "echo") == 0)
        {
            printf("\n");
        }
    }
}