#include <stdlib.h>
#include <stdio.h>
#include <sys/ptrace.h>
#include <string.h>

void clear_stdin() {
    int val = 0;

    while (1) {
        val = getchar();
        if (val == '\n' || val == EOF) {
            return;
        }
    }
}

int get_unum()
{
    int result = 0;

    fflush(stdout);
    scanf("%u", &result);
    clear_stdin();
    return result;
}

int store_number(unsigned int *buffer) {
    printf(" Number: ");
    int number = get_unum();
    printf(" Index: ");
    int index = get_unum();

    if ((index % 3) == 0 || (number >> 24) == 0xb7)
    {
        puts(" *** ERROR! ***");
        puts("   This index is reserved for wil!");
        puts(" *** ERROR! ***");
        return 1;
    }
    buffer[index] = number;
    return 0;
}

int read_number(unsigned int *buffer) {
    printf("Index: ");
    int index = get_num();
    printf(" Number at data[%u] is %u\n", index, buffer[index]);
}

int main(int argc, char** argv, char** envp)
{
    char **av = argv; //0x1c
    char **env = envp; //0x18

    int flag = 0; //0x1b4
    char command[0x14]; //0x1b8
    char nb_buffer[0x64]; //0x24

    memset(command, 0, 0x14);
    memset(nb_buffer, 0, 0x64);
    
    while (*av) {
        memset(*av, 0, strlen(*av));
        *av++;
    }
    while (*env) {
        memset(*env, 0, strlen(*env));
        *env++;
    }
    
    puts("----------------------------------------------------\n  Welcome to wil's "
    "crappy number storage service!   \n"
    "----------------------------------------------------\n Commands:                                          "
    "    store - store a number into the data storage    \n    read  - read a number "
    "from the data storage     \n    quit  - exit the program                        \n----------------------------------------------------\n  "
    " wil has reserved some storage :>                 \n----------------------------------");
    

    while (1)
    {
        printf("Input command: ");
        fgets(command, 0x14, stdin);
        command[strlen(command) - 1] = 0;
        flag = 1;
        if (!strncmp(command, "store", 0x5)) {
            flag = store_number(nb_buffer);
        } else if (!strncmp(command, "read", 0x4)){
            flag = read_number(nb_buffer);
        } else if (!strncmp(command, "quit", 0x4)) {
            break;
        }
        if (flag)
            printf(" Failed to do %s command\n", nb_buffer);
        else {
            printf(" Completed %s command successfully\n", nb_buffer);
        }
        memset(command, 0, 0x14);
    }
    return 0;
}
