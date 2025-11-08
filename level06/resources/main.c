#include <stdlib.h>
#include <stdio.h>
#include <sys/ptrace.h>
#include <string.h>

int auth(char *login, int serial) {    
    login[strcspn(login, "\n")] = 0;

    size_t len = strnlen(login, 0x20);
    if (len <= 5)
        return 1;

    
    if (ptrace(0, 0, 1, 0) == -1)
    {
        puts("\x1b[32m.---------------------------.");
        puts("\x1b[31m| !! TAMPERING DETECTED !!  |");
        puts("\x1b[32m'---------------------------'");
        return 1;
    }
    
    int hash = ((int)login[3] ^ 0x1337) + 0x5eeded; // ebp-10
    
    for (int i = 0; i < len; i += 1)
    {
        if (login[i] <= 0x1f)
            return 1;
        
        hash += (login[i] ^ hash) % 0x539;
    }
    
    printf("%d\n", hash);
    if (serial == hash)
        return 0;
    
    return 1;
}


int main()
{
	char login_buffer[0x20];
	int serial; // esp+0x28

	puts("***********************************");
	puts("*\t\tlevel06\t\t  *");
	puts("***********************************");
	printf("-> Enter Login: ");
	fgets(login_buffer, 0x20, stdin);

	puts("***********************************");
	puts("***** NEW ACCOUNT DETECTED ********");
	puts("***********************************");
	printf("-> Enter Serial: ");
	scanf("%u", &serial);

	if (!auth(login_buffer, serial)) {
		puts("Authenticated!");
		system("/bin/sh");
		return 0;
	}
	return 1;
}