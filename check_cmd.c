#include "main.h"
#define MAX_CMDS 200 /* caller: char *external_cmds[MAX_CMDS]; */
extern char *external_commands[200];
int check_command_type(char *command)
{

    char *builtins[] = {"echo", "printf", "read", "cd", "pwd", "pushd", "popd", "dirs", "let", "eval",
                        "set", "unset", "export", "declare", "typeset", "readonly", "getopts", "source",
                        "exit", "exec", "shopt", "caller", "true", "type", "hash", "bind", "help", NULL};

    // check the command is interanl/  or not.

    for (int i = 0; builtins[i] != NULL; i++)
    {
        if (strcmp(builtins[i], command) == 0)
            return BUILTIN;
    }

    // check the command is interanl/  or not.
    for (int i = 0; external_commands[i] != NULL; i++)
    {
        if (strcmp(external_commands[i], command) == 0)
            return EXTERNAL;
    }
    return NO_COMMAND;
}

// strp2 => read ome by one char till \n;

// step3 => allocate memory dynamically_command 2Darrry

// step4=> check for EOF, if not reached => repeat Step 2.
// step 5=> if EOF readed store the null  them return

void extract_external_commands(char **external_commands)
{
    /* step 1: open the file in read mode */
    int fd = open("externalcmd.txt", O_RDONLY);
    if (fd == -1)
    {
        perror("external_cmds.txt");
        external_commands[0] = NULL;
        return;
    }

    char buf[100], ch;
    int len = 0, count = 0;
    ssize_t n;

    /* step 2: read one char at a time till '\n' */
    do
    {
        n = read(fd, &ch, 1);

        if (n == 1 && ch != '\n')
        {
            if (ch != '\r' && len < (int)sizeof(buf) - 1)
                buf[len++] = ch;
        }
        else if (len > 0 && count < MAX_CMDS - 1) /* end of line or file */
        {
            buf[len] = '\0';

            /* step 3: allocate memory and store the command */
            external_commands[count] = malloc(len + 1);
            if (external_commands[count] == NULL)
            {
                perror("malloc");
                break;
            }
            strcpy(external_commands[count++], buf);
            len = 0;
        }
    } while (n == 1);

    external_commands[count] = NULL; /* end of list */
    close(fd);
}
