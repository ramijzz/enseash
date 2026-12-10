// enseash - Question 2: REPL
#include <unistd.h>    
#include <string.h>    
#include <stdlib.h>    
#include <sys/wait.h>  
#include <stdio.h>     

#define MAX_MESSAGE_SIZE 256
#define COMMAND_SIZE 128

#define WELCOME_MESSAGE "Bienvenue dans le Shell ENSEA.\nPour quitter, tapez 'exit'.\n"
#define PROMPT "enseash % "
#define UNKNOWN_COMMAND_MESSAGE "Command not found\n"

void write_message(const char *message)
{
    write(STDOUT_FILENO, message, strnlen(message, MAX_MESSAGE_SIZE));
}


ssize_t read_command(char *command)
{
    ssize_t bytes_read = read(STDIN_FILENO, command, COMMAND_SIZE - 1);
    if (bytes_read > 0) {
        command[bytes_read - 1] = '\0';   
    }
    return bytes_read;
}



void execute_command(const char *command)
{
    int status;
    pid_t pid = fork();

    if (pid == -1) {
        perror("fork");
        exit(EXIT_FAILURE);
    }
    if (pid == 0) {                                  
        execlp(command, command, (char *)NULL);
        write_message(UNKNOWN_COMMAND_MESSAGE);       
        exit(EXIT_FAILURE);
    }
    wait(&status);                                  
}

int main(void)
{
    char command[COMMAND_SIZE];

    write_message(WELCOME_MESSAGE);
    while (1) {
        write_message(PROMPT);
        read_command(command);
        execute_command(command);
    }
    return EXIT_SUCCESS;
}