#include "main.h"

extern char prompt[50];
extern int pid;
void signal_handler(int sig_num)
{
    // if  child is not present
    if (pid == 0)
    {
        printf("\n");
        printf("%s", prompt);
        fflush(stdout);
    }
    else
    {
        // if child is present
        // if signum in SIGTSTP
        // store the process into LL as insert_at_first
    }
}