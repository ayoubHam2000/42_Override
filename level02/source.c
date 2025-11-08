#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char **argv) {
    char username_buffer[0x64];
    char pass_buffer[0x30];
    char pwd_buffer[0x40];
    size_t read_ret = 0;
    FILE *pwd_file = 0;

    memset(username_buffer, 0, 12);
    memset(pass_buffer, 0, 5);
    memset(pwd_buffer, 0, 12);

    pwd_file = fopen("/home/users/level03/.pass", 'r');
    if (pwd_file == 0) {
        fwrite("ERROR: failed to open password file\n", 1, 0x24, stderr);
        exit(1);
    }

    read_ret = fread(pass_buffer, 1, 0x29, pwd_file);
    pass_buffer[strcspn(pass_buffer, "\n")] = 0;
    if (read_ret == 0x29) {
        fwrite("ERROR: failed to read password file\n", 1, 0x24, stderr);
        exit(1);
    }

    fclose(pwd_file);

    puts("===== [ Secure Access System v1.0 ] =====");
    puts("/***************************************\\");
    puts("| You must login to access this system. |");
    puts("\\**************************************/");
    printf("--[ Username: ");
    fgets(username_buffer, 0x64, stdin);
    username_buffer[strcspn(username_buffer, "\n")] = 0;
    printf("--[ Password: ");
    fgets(pwd_buffer, 0x64, stdin);
    pwd_buffer[strcspn(pwd_buffer, "\n")] = 0;
    puts("*****************************************");

    if (!strncmp(pass_buffer, pwd_buffer, 0x29)) {
        printf("Greetings, %s!\n", username_buffer);
        system("/bin/sh");
        return 0;
    }
    printf(username_buffer);
    puts(" does not have access!");
    exit(1);
}
