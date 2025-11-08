#include <stdlib.h>
#include <stdio.h>
#include <sys/ptrace.h>
#include <string.h>


void log_wrapper(FILE* file, char* str, char* name)
{
  char buffer[0x108];

  strcpy(buffer, str);   
  snprintf(buffer + strlen(buffer), 0xfe - strlen(buffer), name);
  buffer[strcspn(buffer, "\n")] = 0;
  fprintf(file, "LOG: %s\n", buffer);
}


int main(int argc, char** argv, char** envp)
{
    if (argc != 2)
        printf("Usage: %s filename\n", *argv);
    

    FILE *log_file = fopen("./backups/.log", "w");
    if (!log_file)
    {
        printf("ERROR: Failed to open %s\n", "./backups/.log");
        exit(1);
    }
    
    log_wrapper(log_file, "Starting back up: ", argv[1]);
    
    FILE* origin = fopen(argv[1], "r");
    if (!origin)
    {
        printf("ERROR: Failed to open %s\n", argv[1]);
        exit(1);
    }
    
    char file[0x64];
    strncpy(file, "./backups/", 0xb);

    
    strncat(&file, argv[1], 0x63 - strlen(file));
    int fd = open(&file, 0xc1, 0x1b0);
    
    if (fd < 0)
    {
        printf("ERROR: Failed to open %s%s\n", "./backups/", argv[1]);
        exit(1);
    }
    
    while (1)
    {
        char c = fgetc(origin);
        
        if (c == 0xff)
            break;
        
        write(fd, &c, 1);
    }
    
    log_wrapper(log_file, "Finished back up ", argv[1]);
    fclose(origin);
    close(fd);
    return 0;
}
