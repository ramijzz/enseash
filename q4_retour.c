// enseash - Question 4: Affichage du code de retour (ou du signal) de la commande precedente dans le prompt
#include <unistd.h>    
#include <string.h>    
#include <stdlib.h>    
#include <sys/wait.h>  
#include <stdio.h>     

#define MAX_MESSAGE_SIZE 256
#define COMMAND_SIZE 128
#define PROMPT_SIZE 64

#define WELCOME_MESSAGE "Bienvenue dans le Shell ENSEA.\nPour quitter, tapez 'exit'.\n"
#define PROMPT "enseash % "

#define EXIT_PROMPT_FORMAT "enseash [exit:%d] %% "
#define SIGNAL_PROMPT_FORMAT "enseash [sign:%d] %% "

#define UNKNOWN_COMMAND_MESSAGE "Command not found\n"

#define EXIT_COMMAND "exit"
#define GOODBYE_MESSAGE "Bye bye...\n"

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



int is_exit_requested(const char *command, ssize_t bytes_read)
{
    if (bytes_read == 0) {
        return 1;
    }
    return strncmp(command, EXIT_COMMAND, COMMAND_SIZE) == 0;
}

int execute_command(const char *command)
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
    return status;                               
}


void build_prompt(char *prompt, int status)
{
    if (WIFEXITED(status)) {
        snprintf(prompt, PROMPT_SIZE, EXIT_PROMPT_FORMAT, WEXITSTATUS(status));
    } else if (WIFSIGNALED(status)) {
        snprintf(prompt, PROMPT_SIZE, SIGNAL_PROMPT_FORMAT, WTERMSIG(status));
    }
}

int main(void)
{
    char command[COMMAND_SIZE];

    char prompt[PROMPT_SIZE];
    int status;
    strncpy(prompt, PROMPT, PROMPT_SIZE);   

    write_message(WELCOME_MESSAGE);
    while (1) {
        write_message(prompt);
        
        ssize_t bytes_read = read_command(command);
        if (is_exit_requested(command, bytes_read)) {
            write_message(GOODBYE_MESSAGE);
            break;
        }

        status = execute_command(command);
        build_prompt(prompt, status);
    }
    return EXIT_SUCCESS;
}