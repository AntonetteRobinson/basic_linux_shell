#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>



#define max_input 1024
#define max_args 64


void user_input(char *input){


        printf("\nbasic_shell>>>");

        if (fgets(input, max_input, stdin) == NULL){
                printf("\n Input error, exiting shell...\n");
                exit(0);
        }
        else{
                input[strcspn(input,"\n")]=0;

        }


}

void parse_input (char *input, char **args){
        int i = 0;

        args[i] = strtok(input, " ");

        while (args[i] != NULL && i <  max_args-1){
        i++;
        args[i]=strtok(NULL," ");
        }
}

int change_dir(char **args){
        if (strcmp(args[0],"cd")== 0){
                if (args[1] == NULL){
                        char *home = getenv("HOME");

                        if(home == NULL){
                        printf("Home directory not found" );
                        return -1;
                        }


                         if( chdir(home) !=0){
                        perror(" cd failed");
                        return -1;
                        }
                }
                else if( chdir(args[1]) !=0){
                        perror(" cd failed");
                        return -1;
                }

        }
 return 0;
}


void execute_command(char ** args){
        pid_t pid = fork();

        if (pid<0){
                perror("fork failed");
        }

        else if (pid ==0){
                execvp(args[0],args);
                perror("command failed");
                exit(1);
        }
        else{
        waitpid(pid,NULL,0);
        }
}


void execute_pipe_command(char **args, char **args2) {

    int command_fd[2];

    if (pipe(command_fd) == -1) {
        perror("Pipe failed");
        return;
    }


    pid_t p1 = fork();

    if (p1 < 0) {
        perror("First fork failed");
        close(command_fd[0]);
        close(command_fd[1]);
        return;
    }

    if (p1 == 0) {


        dup2(command_fd[1], STDOUT_FILENO);

        close(command_fd[0]);
        close(command_fd[1]);

        execvp(args[0], args);

        perror("First command failed");
        exit(1);
    }


    pid_t p2 = fork();

    if (p2 < 0) {
        perror("Second fork failed");
        close(command_fd[0]);
        close(command_fd[1]);
        waitpid(p1, NULL, 0);
        return;
    }

    if (p2 == 0) {


        dup2(command_fd[0], STDIN_FILENO);

        close(command_fd[1]);
        close(command_fd[0]);

        execvp(args2[0], args2);

        perror("Second command failed");
        exit(1);
    }


    close(command_fd[0]);
    close(command_fd[1]);

    waitpid(p1, NULL, 0);
    waitpid(p2, NULL, 0);
}

int parse_pipe( char *input, char **left_args, char **right_args){

        char *pipe_position = strchr(input, '|');
        if (pipe_position == NULL){
                return 0;
        }

        *pipe_position = '\0';
        pipe_position++;

        while (*pipe_position ==' '){
                pipe_position++;
        }

         *left_args = input;
         *right_args = pipe_position;

         return 1;
}
int main(){

        char input[max_input];
        char *args1[max_args], *args2[max_args];


        while(1){

                user_input(input);


                char *left_command, *right_command;
                int pipe_check = parse_pipe(input,&left_command,&right_command);

                if (pipe_check == 1){
                        parse_input(left_command, args1);
                        parse_input(right_command, args2);

                        execute_pipe_command(args1,args2);
                        continue;

                }
                else{

                parse_input(input, args1);
                }


                if (strcmp(args1[0],"exit") == 0 ){
                        printf("Exiting shell....\n");
                        break;
                }
                else if (strcmp(args1[0],"cd")==0){
                        change_dir(args1);
                }

                else{


                        execute_command(args1);

                }
     }
}



