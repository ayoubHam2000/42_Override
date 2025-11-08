#include <stdlib.h>
#include <stdio.h>
#include <sys/ptrace.h>
#include <string.h>

typedef struct s_form {
  char msg[0x8c];
  char username[0x28];
  int  len; //12 byte
} t_form;

void  secret_backdoor()
{
    char buffer[0x80];
    
    fgets(buffer, 0x80, stdin);
    system(buffer);
}

void  set_msg(t_form *form)
{
    char buf[0x400];
    
    memset(buf, 0, 0x80);
    puts(">: Msg @Unix-Dude");
    printf(">>: ");
    fgets(buf, 0x400, stdin);
    strncpy(form->msg, buf, form->len);
}

void set_username(t_form *form)
{
    char buf[0x8c];
    
    memset(buf, 0, 0x80);
    puts(">: Enter your username");
    printf(">>: ");
    fgets(buf, 0x80, stdin);
    for (int i = 0; i <= 0x28 && buf[i]; i += 1)
      form->username[i] = buf[i];
    printf(">: Welcome, %s", form->username);
}

void handle_msg()
{
    t_form form;

    memset(form.username, 0, 0x28);
    form.len = 0x8c;
    set_username(&form);
    set_msg(&form);
    puts(">: Msg sent!");
}

int main(int argc, char** argv, char** envp)
{
    puts("--------------------------------------------\n|   ~Welcome to l33t-m$n ~    "
    "v1337        |\n--------------------------------------------");
    handle_msg();
    return 0;
}
