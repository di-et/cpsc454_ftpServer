#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <stdio.h>

int main(int argc, char *argv[])
{
    printf("Hello World\n");

    if (argc != 4)
    {
        fprintf(stderr, "Usage: %s <inp> <cmd> <out>\n", argv[0]);
        exit(1);
    }

    char *absolute_path[1000]; // absolute path of the command
    char *path;                // path of the command

    // execute forever until the type exit.



    return 0;
}

/*
Just a REPL (read-eval-print-loop)
Parsing
What is a command?
What are “specials” (redirect modfiers)
What is a command line?
(very much like web server request line processing, but less fixed and more options)
Handling
Catch and act on the “internals”
For each command, find the path (you’ve done this)
Set up appropriate pipes and fds, fork the processes, enjoy! (you’ve done this)
Iterative and Incremental
Don’t worry about specials at first
Start with the internals first!
Do pipe last
*/
