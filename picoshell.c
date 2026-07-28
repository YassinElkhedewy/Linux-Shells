#include<stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#define in_SIZE 20000
#define path_SIZE 1000
int main()
{
	int status = 0;
	int wstatus;
    char in[in_SIZE];
    char path[path_SIZE];
    while (1) {
	    printf("pico prompt here @ ");
	    fflush(stdout);
	if (fgets(in, in_SIZE, stdin) == NULL) {
	    break;
	}
	char *tokn;
	char *argmnts[1000];
	tokn = strtok(in, " \n");
	int i = 0;
	while (tokn != NULL) {
	    argmnts[i] = tokn;
	    tokn = strtok(NULL, " \n");
	    i++;

	}
	argmnts[i] = NULL;
	if (argmnts[0] == NULL) {
	    continue;
	}
	else if(strcmp(argmnts[0],"echo") == 0){
		int j = 1;
		while(argmnts[j] != NULL){
		printf("%s",argmnts[j]);
		if(argmnts[j+1] != NULL){
		printf(" ");
		}
		j++;
		}
		printf("\n");
	}
	else if(strcmp(argmnts[0],"pwd") == 0){

		if(getcwd(path,sizeof(path)) == NULL){
			perror("getcwd");
			status = 1;
		}	
		else{
		printf("%s\n",path);
	}
	}
	else if(strcmp(argmnts[0],"cd") == 0){
		if(argmnts[1] != NULL){
		if(chdir(argmnts[1]) != 0){
		perror("chdir");
		status = 1;
		}
		}
	}
	else if(strcmp(argmnts[0],"exit") == 0){
		printf("Good Bye\n");
		break;
	}
	else{
		pid_t pid = fork();
		if(pid > 0){
		wait(&wstatus);
		status = WEXITSTATUS(wstatus);
		}
		else if(pid == 0){
		execvp(argmnts[0],argmnts);
		printf("%s: command not found\n", argmnts[0]);
		exit(-1);
		}
		else{
		perror("fork");
		}

	}

    	}
    return status;
}

