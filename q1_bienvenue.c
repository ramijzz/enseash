//Question 1: bienvenue
#include <unistd.h>   
#include <string.h>  
#include <stdlib.h>  

#define MAX_MESSAGE_SIZE 256
#define WELCOME_MESSAGE "Bienvenue dans le Shell ENSEA.\nPour quitter, tapez 'exit'.\n"
#define PROMPT "enseash % "


void write_message(const char *message)
{
    write(STDOUT_FILENO, message, strnlen(message, MAX_MESSAGE_SIZE));
}

int main(void)
{
    write_message(WELCOME_MESSAGE);
    write_message(PROMPT);
    return EXIT_SUCCESS;
}