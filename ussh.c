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
#define BASE_INPUT_SIZE 100
#define EXIT_USSH -1 
#define NO_INPUT NULL

/*** Prototypes ***/

void die(char *msg);
char *ussh_read(void);
void ussh_catch_signal(void);
char **ussh_parse(char* text);
int ussh_execute(char **args);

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
    if (ussh_execute(args) == EXIT_USSH) {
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
    if (i >= sz) {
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
  /* If Control D */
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
    if (i >= tokens) {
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
int ussh_execute(char **args) 
{
  pid_t child;

  /* Execute diff builtin based on input */
  if (strncmp(args[0], "exit", BASE_INPUT_SIZE) == 0 && args[1] == NULL) {
    return EXIT_USSH;
  } else if (strncmp(args[0], "cd", BASE_INPUT_SIZE) == 0) {
      if (args[1] == NULL) {
        chdir("/home");
      } else if (chdir(args[1]) == -1) {
        perror("cd");
      }
  } else if (strncmp(args[0], "help", BASE_INPUT_SIZE) == 0 && args[1] == NULL) {
      printf("ussh v0.01\nEnter a command.\n");
  /* If not builtin - execute normally */
  } else {
    child = fork();
    if (child == -1) {
      die("fork");
    } else if (child == 0) {
      if (execvp(args[0], args) == -1) {
        die(args[0]);
      }
    }
  }

  return 0;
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
  signal(SIGINT, SIG_IGN);
  signal(SIGQUIT, SIG_IGN);
  signal(SIGTERM, SIG_IGN);
  signal(SIGSEGV, SIG_IGN);
  signal(SIGSYS, SIG_IGN);
  signal(SIGTSTP, SIG_IGN);
  signal(SIGHUP, SIG_IGN);
  signal(SIGABRT, SIG_IGN);
  signal(SIGALRM, SIG_IGN);
  signal(SIGILL, SIG_IGN);
  signal(SIGPROF, SIG_IGN);
  signal(SIGPOLL, SIG_IGN);
  signal(SIGPIPE, SIG_IGN);
  signal(SIGFPE, SIG_IGN);
  signal(SIGTTIN, SIG_IGN);
  signal(SIGTTOU, SIG_IGN);
  signal(SIGTRAP, SIG_IGN);
  signal(SIGBUS, SIG_IGN);
  signal(SIGKILL, SIG_IGN);
  signal(SIGXCPU, SIG_IGN);
  signal(SIGXFSZ, SIG_IGN);
  signal(SIGVTALRM, SIG_IGN);
}
