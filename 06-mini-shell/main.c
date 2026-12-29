#include "header.h"
char promt[30] = "minishell$:";
char *external_cmd[155];
pid_t pid;
int last_status;
pid_t shell_pid;
volatile sig_atomic_t child_running = 0;
int main()
{
    signal(SIGINT, signal_handler);
    signal(SIGTSTP, signal_handler);
    shell_pid = getpid();
    char input_string[50];
    system("clear");
    extract_external_cmd(external_cmd);
    scanf_input(promt, input_string);
}

void scanf_input(char *promt, char *input_string)
{
    while (1)
    {
        printf("%s", promt);
        fflush(stdout);
        if (fgets(input_string, 50, stdin) == NULL)
        {
            clearerr(stdin);
            continue;
        }
        input_string[strcspn(input_string, "\n")] = '\0';
        char *ptr;
        if(input_string[0]=='\0')
        continue;
        if (ptr = strstr(input_string, "PS1="))
        {
            ptr = strchr(ptr, '=');
            char *buff;
            if ((buff = strchr(ptr, ' ')) == NULL)
            {
                strcpy(promt, ++ptr);
            }
            else
            {
                printf("%s: command not found\n", buff);
            }
        }
        else
        {
            space(input_string);
            char *command = get_cmd(input_string);
            int type = check_cmd_type(command);
            if (type == external)
            {
                if (strncmp(input_string, "echo ", 4) == 0)
                {
                    char *ptr = input_string + 4;
                    while (isspace((unsigned char)*ptr))
                        ptr++;
                    if (strcmp(ptr, "$?") == 0)
                    {
                        printf("%d\n", last_status);
                        continue;
                    }
                }
                child_running = 1;
                pid = fork();
                if (pid == 0)
                {
                    signal(SIGINT, SIG_DFL);
                    signal(SIGTSTP, SIG_DFL);
                    execute_external_cmd(input_string);
                    exit(0);
                }
                else if (pid > 0)
                {
                    int status;
                    waitpid(pid, &status, WUNTRACED);
                    child_running = 0;
                    if (WIFEXITED(status))
                    {
                        last_status = WEXITSTATUS(status);
                    }
                    else if (WIFSIGNALED(status))
                    {
                        write(STDOUT_FILENO, "\n", 1);
                    }
                    if (WIFSTOPPED(status))
                    {
                        printf("\n[%d] Stopped\n", pid);

                        insert_first(&head, pid);
                        child_running = 0;
                        continue;
                    }
                }
            }
            else if (type == builtin)
            {

                execute_builtin_cmd(input_string);
            }
            else
            {
                printf("command not found\n");
            }
        }
    }
}

char *get_cmd(char *input_string)
{
    int i = 0;
    while (input_string[i] != ' ' && input_string[i] != '\0')
        i++;

    char *cmd = malloc(i + 1);

    for (int j = 0; j < i; j++)
        cmd[j] = input_string[j];

    cmd[i] = '\0';
    return cmd;
}

void extract_external_cmd(char **external_cmd)
{

    FILE *fp = fopen("external_cmd.txt", "r");
    char buffer[20];
    int i = 0;
    while (fscanf(fp, " %[^\n]", buffer) == 1)
    {
        char *cmd = malloc(strlen(buffer) + 1);
        strcpy(cmd, buffer);
        external_cmd[i++] = cmd;
    }
    external_cmd[i] = NULL;
}

int check_cmd_type(char *command)
{
    int i = 0;
    while (external_cmd[i] != NULL)
    {
        if (strcmp(external_cmd[i], command) == 0)
            return external;

        i++;
    }
    i = 0;
    while (builtins[i] != NULL)
    {
        if (strcmp(builtins[i], command) == 0)
            return builtin;

        i++;
    }
    return no_commands;
}

void execute_external_cmd(char *input_string)
{

    if (strncmp(input_string, "echo ", 4) == 0)
    {
        char *ptr = input_string + 4;
        while (isspace((unsigned char)*ptr))
            ptr++;
        if (strcmp(ptr, "$$") == 0)
        {
            printf("%d\n", shell_pid);
            return;
        }
        else if (strcmp(ptr, "$?") == 0)
        {
            return;
        }
        else if (strcmp(ptr, "$SHELL") == 0)
        {
            printf("%s\n", getenv("SHELL"));
            return;
        }
    }
    char *cmd[strlen(input_string)];
    int i = 0, j = 0, k = 0;
    char buffer[strlen(input_string)];
    while (input_string[i] != '\0')
    {
        if (input_string[i] != ' ')
        {
            buffer[j++] = input_string[i++];
        }
        else
        {
            if (i != 0 && input_string[i - 1] != ' ')
            {
                buffer[j] = '\0';
                char *ptr = malloc(i + 1);
                strcpy(ptr, buffer);
                cmd[k++] = ptr;
                j = 0;
            }
            i++;
        }
    }
    buffer[j] = '\0';
    char *ptr = malloc(i + 1);
    strcpy(ptr, buffer);
    cmd[k++] = ptr;
    cmd[k] = NULL;
    i = 0;
    int flag = 0;
    while (cmd[i] != NULL)
    {
        if (strcmp(cmd[i], "|") == 0)
        {
            flag = 1;
            break;
        }
        i++;
    }
    if (flag == 0)
    {
        i = 0;
        while (cmd[i] != NULL)
        {
            execvp(cmd[0], cmd);

            perror("execvp");
            exit(EXIT_FAILURE);
            i++;
        }
    }
    else
    {
        int index[k];
        int j = 0;
        int i;

        for (i = 0; cmd[i] != NULL; i++)
        {
            if (strcmp(cmd[i], "|") == 0)
            {
                index[j++] = i;
                cmd[i] = NULL;
            }
        }

        int fd[2];
        int backup_stdin = dup(0);
        pid_t pid[j + 1];

        for (i = 0; i < j + 1; i++)
        {
            if (i != j)
            {
                if (pipe(fd) == -1)
                {
                    perror("pipe");
                    break;
                }
            }

            pid[i] = fork();

            if (pid[i] == -1)
            {
                perror("fork");
                break;
            }

            if (pid[i] == 0)
            {
                if (i != j)
                {
                    close(fd[0]);

                    dup2(fd[1], 1);

                    close(fd[1]);

                    if (i == 0)
                    {
                        execvp(cmd[0], &cmd[0]);
                    }
                    else
                    {
                        execvp(cmd[index[i - 1] + 1],
                               &cmd[index[i - 1] + 1]);
                    }
                }
                else
                {
                    execvp(cmd[index[i - 1] + 1],
                           &cmd[index[i - 1] + 1]);
                }

                perror("execvp");
                _exit(1);
            }
            else
            {
                if (i < j)
                {
                    close(fd[1]);

                    dup2(fd[0], 0);

                    close(fd[0]);
                }
            }
        }

        dup2(backup_stdin, 0);
        close(backup_stdin);

        for (i = 0; i < j + 1; i++)
        {
            waitpid(pid[i], NULL, 0);
        }
    }
}

void execute_builtin_cmd(char *input_string)
{
    if (strcmp(input_string, "exit") == 0)
    {
        exit(0);
    }
    else if (strncmp(input_string, "cd ", 3) == 0)
    {
        char *ptr = input_string + 3;
        while (isspace((unsigned char)*ptr))
            ptr++;

        if (chdir(ptr) == -1)
            perror("cd");
        return;
    }
    else if (strcmp(input_string, "fg") == 0)
    {
        execute_fg();
        return;
    }
    else if (strcmp(input_string, "bg") == 0)
    {
        execute_bg();
        return;
    }
    pid = fork();
    if (pid == 0)
        execute_external_cmd(input_string);
    else if (pid > 0)
        wait(NULL);
}

void signal_handler(int signum)
{
    if (signum == SIGTSTP)
    {
        if (!child_running)
        {
            write(STDOUT_FILENO, "\n", 1);
            write(STDOUT_FILENO, promt, strlen(promt));
        }
    }
    else if (signum == SIGINT)
    {
        if (!child_running)
        {
            write(STDOUT_FILENO, "\n", 1);
            write(STDOUT_FILENO, promt, strlen(promt));
        }
    }
}

void insert_first(Slist **head, pid_t pid)
{
    Slist *ptr = (Slist *)malloc(sizeof(Slist));

    ptr->pid = pid;

    if (*head == NULL)
    {
        *head = ptr;
        ptr->link = NULL;
    }
    else
    {
        ptr->link = *head;
        *head = ptr;
    }
}

void delete_first(Slist **head)
{

    Slist *temp = *head;
    *head = temp->link;
    free(temp);
}

void execute_fg(void)
{
    if (!head)
    {
        printf("bash: fg: current: no such job\n");
        return;
    }
    pid_t fg_pid = head->pid;

    if (kill(fg_pid, SIGCONT) == -1)
    {
        perror("SIGCONT:");
        return;
    }
    delete_first(&head);
    int status;
    waitpid(fg_pid, &status, WUNTRACED);

    if (WIFEXITED(status)) // normal exit
    {
        last_status = WEXITSTATUS(status);
    }
    else if (WIFSIGNALED(status)) // signal exit
    {
        last_status = 128 + WTERMSIG(status);
    }
    else if (WIFSTOPPED(status)) // signal is stoped
    {
        insert_first(&head, fg_pid);
    }
}

void execute_bg(void)
{
    if (!head)
    {
        printf("bash: fg: current: no such job\n");
        return;
    }
    pid_t bg_pid = head->pid;

    if (kill(bg_pid, SIGCONT) == -1)
    {
        perror("SIGCONT:");
        return;
    }
    delete_first(&head);
    printf("[%d] Running in background\n", bg_pid);
}

void space(char *input_string)
{
    int i = 0, j = 0;
    while (input_string[i] == ' ')
        i++;
    if (i != 0)
    {
        while (input_string[i] != '\0')
            input_string[j++] = input_string[i++];

        input_string[j] = '\0';
    }
}