#ifndef header
#define header

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#include<signal.h>
#include<unistd.h>
#include<sys/wait.h>
#define external 1
#define builtin 2
#define no_commands 3
typedef struct node
{
	pid_t pid;
	struct node *link;
}Slist;
Slist *head=NULL;
void scanf_input(char *promt,char *input_string);
char *get_cmd(char *input_string);
void extract_external_cmd(char ** external_cmd);
int check_cmd_type(char *command);
void execute_external_cmd(char * input_string);
void execute_builtin_cmd(char* input_string);
void signal_handler(int signum);
void signal_handler1(int signum);
void insert_first(Slist**head,pid_t pid);
void delete_first(Slist **head);
void execute_fg(void);
void execute_bg(void);
void space(char *input_string);
char *builtins[] = {"echo", "printf", "read", "cd", "pwd", "pushd", "popd", "dirs", "let", "eval",
						"set", "unset", "export", "declare", "typeset", "readonly", "getopts", "source",
						"exit", "exec", "shopt", "caller", "true", "type", "hash", "bind", "help","fg","bg","clear", NULL};
#endif 