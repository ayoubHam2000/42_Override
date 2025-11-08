#include <stdio.h>
#include <wait.h>


int main()
{
  char buffer[0x80];
  int stat_loc; // 0x1c
  
  memset(buffer, 0, 0x0);
  int child = fork(); // 0xac
  if (!child) {
    while (1) {
      wait(&stat_loc);
      
      if (!(stat_loc & 0x7f) || ((((char)stat_loc & 0x7f) + 1) >> 1) > 0) {
        puts("child is exiting...");
        break;
      }
      if (ptrace(3, child, 0x2c, 0) == 0xb) {
        puts("no exec() for you");
        kill(child, 9);
        break ;
      }
    }
  } else {
    prctl(1, 1);
    ptrace(0, 0, 0, 0);
    puts("Give me some shellcode, k");
    gets(buffer);
  }
  return 0;
}