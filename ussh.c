/* See LICENSE file for copyright details */

#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

/*** Definitions ***/

#define BASE_TOKENS 10
#define DELIMIT " \t\r\n\a" 
#define BASE_INPUT_SIZE 1000
#define EXIT_USSH -1 
#define NO_INPUT NULL

/*** Prototypes ***/

void die(char *msg);
char *ussh_read(void);
void ussh_catch_signal(void);
char **ussh_parse(char* text);
int ussh_split_cmd(char **args);
void ussh_execute(char **args);

int main(void) 
{
    char **args;
    char *input;

    ussh_catch_signal();

    /* Main loop */
    for (;;) {
        input = ussh_read();
        if (input == NO_INPUT) {
            free(input);
            continue;
        }

        args = ussh_parse(input);
        if (ussh_split_cmd(args) == EXIT_USSH) {
            free(input);
            free(args);
            break;
        }
        free(input);
        free(args);

        wait(NULL);
    }

    return 0;
}

/*** Functions ***/

/** Input **/

char *ussh_read(void)
{
    char c;
    char *input;
    int sz;
    int i;
    input = calloc(BASE_INPUT_SIZE, sizeof(char));

    if (input == NULL) {
        die("calloc");
    }

    fflush(stdout);
    printf("? ");

    sz = BASE_INPUT_SIZE;
    i = 0;

    while ((c = getchar()) != EOF && c != '\n') {

        /* Increase buffer size if fully used */
        if (i >= sz-1) {
          sz += BASE_INPUT_SIZE;
          input = realloc(input, sizeof(char) * sz);
          if (input == NULL) {
            die("realloc");
          }
        }

        input[i] = c;
        i++;
      }

    if (input[0] != 0) {
        return input;
    /* Control D */
    } else if (c == EOF) { 
        free(input);
        putchar('\n');
        exit(0);
    } else {
        return NO_INPUT; 
    }
}

/** Parse **/

char **ussh_parse(char *text)
{
    int i;
    int tokens;
    char *token;
    char **arr = malloc(sizeof(char *) * BASE_TOKENS);
    if (arr == NULL) {
        free(text);
        die("malloc");
    }

    /* Parse through text */
    token = strtok(text, DELIMIT);
    tokens = BASE_TOKENS;
    i = 0;
    while (token != NULL) {
        arr[i] = token;
        i++;

        /* Increase buffer size if fully used */
        if (i >= tokens-1) {
          tokens += BASE_TOKENS;
          arr = realloc(arr, tokens * sizeof(char *)); 
          if (arr == NULL) {
            free(text);
            die("realloc");
          } 
        }
        token = strtok(NULL, DELIMIT);
    }
    arr[i] = NULL;

    return arr;
}


/** Execute **/

/* Decide builtin or regular, then execute  */
int ussh_split_cmd(char **args) 
{
    if (strncmp(args[0], "exit", BASE_INPUT_SIZE) == 0 && args[1] == NULL) {
        return EXIT_USSH;
    } else if (strncmp(args[0], "cd", BASE_INPUT_SIZE) == 0) {
        /* Default to home if no location specified */
        if (args[1] == NULL) {
            chdir("/home");
        } else if (chdir(args[1]) == -1) {
            perror("cd");
        }
    } else if (strncmp(args[0], "help", BASE_INPUT_SIZE) == 0 && args[1] == NULL) {
          printf("ussh v0.01\nEnter a command.\n");
    /* If not builtin - execute normally */
    } else {
        ussh_execute(args);
    }

    return 0;
}

/* Execute command */
void ussh_execute(char **args) {
    pid_t child;

    child = fork();
    if (child == -1) {
      die("fork");
    } else if (child == 0) {
      if (execvp(args[0], args) == -1) {
        die(args[0]);
      }
    }
}

/** Error handling **/

void die(char *msg) 
{
    perror(msg);
    exit(-1);
}

/** Signal handling - ignore all signals **/

void ussh_catch_signal(void) 
{
    sigset_t all_signals;
    sigfillset(&all_signals);
    sigprocmask(SIG_BLOCK, &all_signals, NULL);
}
