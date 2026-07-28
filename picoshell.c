#include<stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <errno.h>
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
	int capacity = 10;
	char** argmnts = malloc(capacity * sizeof(char*));
	if (argmnts == NULL){
		perror("malloc");
		exit(1);
	}
	tokn = strtok(in, " \n");
	int i = 0;
	while (tokn != NULL) {
		if(i == capacity){
		capacity = capacity * 2;
		char** temp = realloc(argmnts,capacity * sizeof(char*));
		if (temp == NULL){
		free(argmnts);
		perror("realloc");
		exit(1);	
		}
		argmnts = temp;
		}
	    argmnts[i] = tokn;
	    tokn = strtok(NULL, " \n");
	    i++;

	}
	argmnts[i] = NULL;
	if (argmnts[0] == NULL) {
		free(argmnts);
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
		status = 0;
	}
	else if(strcmp(argmnts[0],"pwd") == 0){

		if(getcwd(path,sizeof(path)) == NULL){
			perror("getcwd");
			status = 1;
		}	
		else{
		printf("%s\n",path);
		status = 0;
	}
	}
	else if(strcmp(argmnts[0],"cd") == 0){
		if(argmnts[1] != NULL){
		if(chdir(argmnts[1]) != 0){
		printf("cd: %s: %s\n",argmnts[1],strerror(errno));
		status = 1;
		}
		else{
		status = 0;
		}
		}
		else{
			status = 1;
		}
	}
	else if(strcmp(argmnts[0],"exit") == 0){
		printf("Good Bye\n");
		free(argmnts);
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
		status = 1;
		}

	}
	free(argmnts);

    	}
    return status;
}

