#include "my_shell.h"

int shell_builts(char** args, char** env, char* initial_directory)
{
    // printf("Arg[0]: %s", args[0]);
    // printf("\n");
    if (my_strcmp(args[0], "cd") == 0) {
        return command_cd(args, initial_directory);
    } else if (my_strcmp(args[0], "pwd") == 0) {
        return command_pwd();
    } else if (my_strcmp(args[0], "echo") == 0) {
        return command_echo(args, env);
    } else if (my_strcmp(args[0], "env") == 0) {
        return command_env(env);
    } else if (my_strcmp(args[0], "which") == 0) {
        // return command_which(args, env);
    } else if (my_strcmp(args[0], "exit") == 0 || my_strcmp(args[0], "quit") == 0) {
        exit(EXIT_SUCCESS);
    } else {
       
        return executor(args, env);
    }
    return 0;
}


void shell_loop(char** env)
{
    char* input = NULL;
    size_t input_size = 0;

    char** args;

    char* initial_directory = getcwd(NULL, 0);

    while (1)
    {
        printf("[my_shell]> ");
        if (getline(&input, &input_size, stdin) == -1) 
        {
            perror("getline");
            break;
        }    

        args = parse_input(input);

        if (!args[0]) {
            return;
        } else if (my_strcmp(args[0], "setenv") == 0) {
            env = command_setenv(args, env);
        } else if (my_strcmp(args[0], "unsetenv") == 0) {
            env = command_unsetenv(args, env);
        } else {
            shell_builts(args, env, initial_directory);
        }
    }
    
    free_tokens(args);
    free(env);
} 

int main (int argc, char** argv, char** env)
{
    (void)argc;
    (void)argv;

    shell_loop(env);


    return 0;
}