#include "main.h"
char prompt[50] = "minishell$ ";
int pid;
char *external_commands[200];
int status;
int main()
{

    system("clear");
    char input_string[50];
    scan_input(prompt, input_string);
}
void scan_input(char *prompt, char *input_string)
{
    signal(SIGINT, signal_handler);
    signal(SIGTSTP, signal_handler);
    extract_external_commands(external_commands);

    while (1)
    {
        printf("%s", prompt);
        scanf(" %[^\n]", input_string);
        // check whether input_string or [not]

        if (strncmp("PS1=", input_string, 4) == 0)
        {
            int i = 0;
            int flag = 0;
            // check whitespaces present or not
            while (input_string[i])
            {

                if (input_string[i] == ' ')
                {
                    printf("Command: %s not found\n", input_string + i);
                    flag = 1;
                    break;
                }
                i++;
            }

            // if not present
            if (flag == 0)
            {
                strcpy(prompt, input_string + 4);
            }
        }
        else
        {
            char *command = get_command(input_string);
            int ret = check_command_type(command);
            if (ret == BUILTIN)
            {
                execute_internal_commands(input_string);
            }
            else if (ret == EXTERNAL)
            {
                // Step 1: Convert input_string into argv
                char *argv[100];
                int argc = 0;

                char *token = strtok(input_string, " ");

                while (token != NULL && argc < 99)
                {
                    argv[argc++] = token;
                    token = strtok(NULL, " ");
                }

                argv[argc] = NULL;

                // Handle empty input
                if (argc == 0)
                {
                    continue; // If this code is inside your shell loop
                }

                // Step 2: Check whether pipe is present
                int pipe_flag = 0;

                for (int i = 0; i < argc; i++)
                {
                    if (strcmp(argv[i], "|") == 0)
                    {
                        pipe_flag = 1;
                        break;
                    }
                }

                // Step 3: Create child process
                int pid = fork();

                if (pid == 0)
                {
                    // Child process

                    if (pipe_flag == 1)
                    {
                        signal(SIGINT, SIG_DFL);
                        signal(SIGTSTP, SIG_DFL);
                        execute_n_pipe(argv);
                        perror("execvp");
                        exit(EXIT_FAILURE);
                    }
                    else
                    {
                        execvp(argv[0], argv);

                        // Executes only if execvp fails
                        perror("execvp");
                        exit(EXIT_FAILURE);
                    }

                    // If execute_n_pipe returns
                    exit(EXIT_SUCCESS);
                }
                else if (pid > 0)
                {
                    // Parent process
                    waitpid(pid, &status, WUNTRACED);
                }
                else
                {
                    perror("fork");
                }
            }
            else if (ret == NO_COMMAND)
            {
                printf("%s Command not found !\n", command);
            }
        }
    }
}
char *get_command(char *input_string)
{

    // cd batch =>cmd=cd
    //  ls -l => cmd =ls
    //  get the first word of the string
    int i = 0, j = 0;

    char *cmd = malloc(strlen(input_string) + 1);

    // Skip leading spaces
    while (input_string[i] == ' ')
    {
        i++;
    }

    // Copy characters until space or null character
    while (input_string[i] != ' ' &&
           input_string[i] != '\0')
    {
        cmd[j] = input_string[i];

        i++;
        j++;
    }

    cmd[j] = '\0';

    return cmd;
}
