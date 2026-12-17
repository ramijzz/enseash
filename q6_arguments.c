// enseash - Question 6: Gere arguments
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <stdio.h>
#include <time.h>

#define MAX_MESSAGE_SIZE 256
#define COMMAND_SIZE 128
#define PROMPT_SIZE 64
#define MAX_ARGS 32

#define WELCOME_MESSAGE "Bienvenue dans le Shell ENSEA.\nPour quitter, tapez 'exit'.\n"
#define PROMPT "enseash % "
#define EXIT_PROMPT_FORMAT "enseash [exit:%d|%ldms] %% "
#define SIGNAL_PROMPT_FORMAT "enseash [sign:%d|%ldms] %% "
#define MS_PER_SECOND 1000
#define NS_PER_MS 1000000
#define UNKNOWN_COMMAND_MESSAGE "Command not found\n"
#define EXIT_COMMAND "exit"
#define GOODBYE_MESSAGE "Bye bye...\n"
#define ARG_SEPARATORS " \t"

void write_message(const char *message)
{
    write(STDOUT_FILENO, message, strnlen(message, MAX_MESSAGE_SIZE));
}

ssize_t read_command(char *command)
{
    ssize_t bytes_read = read(STDIN_FILENO, command, COMMAND_SIZE - 1);
    if (bytes_read > 0) {
        command[bytes_read - 1] = '\0';
    } else {
        command[0] = '\0';
    }
    return bytes_read;
}

int split_command(char *command, char **argv)
{
    int argc = 0;
    char *word = strtok(command, ARG_SEPARATORS);

    while (word != NULL && argc < MAX_ARGS - 1) {
        argv[argc] = word;
        argc++;
        word = strtok(NULL, ARG_SEPARATORS);
    }
    argv[argc] = NULL;
    return argc;
}

int is_exit_requested(char **argv, ssize_t bytes_read)
{
    if (bytes_read == 0) {
        return 1;
    }
    return argv[0] != NULL && strncmp(argv[0], EXIT_COMMAND, COMMAND_SIZE) == 0;
}

int execute_command(char **argv)
{
    int status;
    pid_t pid = fork();

    if (pid == -1) {
        perror("fork");
        exit(EXIT_FAILURE);
    }
    if (pid == 0) {
        execvp(argv[0], argv);
        write_message(UNKNOWN_COMMAND_MESSAGE);
        exit(EXIT_FAILURE);
    }
    wait(&status);
    return status;
}

void build_prompt(char *prompt, int status, long duration_ms)
{
    if (WIFEXITED(status)) {
        snprintf(prompt, PROMPT_SIZE, EXIT_PROMPT_FORMAT, WEXITSTATUS(status), duration_ms);
    } else if (WIFSIGNALED(status)) {
        snprintf(prompt, PROMPT_SIZE, SIGNAL_PROMPT_FORMAT, WTERMSIG(status), duration_ms);
    }
}

long elapsed_ms(struct timespec start, struct timespec end)
{
    return (end.tv_sec - start.tv_sec) * MS_PER_SECOND
         + (end.tv_nsec - start.tv_nsec) / NS_PER_MS;
}

int main(void)
{
    char command[COMMAND_SIZE];
    char *argv[MAX_ARGS];
    char prompt[PROMPT_SIZE];
    int status;
    struct timespec start, end;

    strncpy(prompt, PROMPT, PROMPT_SIZE);
    write_message(WELCOME_MESSAGE);
    while (1) {
        write_message(prompt);
        ssize_t bytes_read = read_command(command);
        int argc = split_command(command, argv);

        if (is_exit_requested(argv, bytes_read)) {
            write_message(GOODBYE_MESSAGE);
            break;
        }
        if (argc == 0) {
            continue;
        }
        clock_gettime(CLOCK_MONOTONIC, &start);
        status = execute_command(argv);
        clock_gettime(CLOCK_MONOTONIC, &end);
        build_prompt(prompt, status, elapsed_ms(start, end));
    }
    return EXIT_SUCCESS;
}