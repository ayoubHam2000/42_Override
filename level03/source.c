#include <stdio.h>
#include <time.h>
#include <stdlib.h>


void decrypt(int a) {
  // sub esp, 0x40
  int str[] = "Q}|u`sfg~sf{}|a3"; // ebp-0x1d

  int len = strlen(str); // ebp-0x24
  int i = 0; // ebp-0x28
  while (i < len)
  {
    str[i] = a ^ str[i];
    i++;
  }

  if (!strncmp(str, "Congratulations!", 0x11)){
    system("/bin/sh");
  } else {
    puts("\nInvalid Password");
  }
}

void  test(int a, int b) {
  // sub esp, 0x28
  
  
  int var1 = b - a; //ebp-0xc
  

  switch(var1) {
    case 0x1:
    case 0x2:
    case 0x3:
    case 0x4:
    case 0x5:
    case 0x6:
    case 0x7:
    case 0x8:
    case 0x9:
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x13:
    case 0x14:
    case 0x15:
      decrypt(var1);
      break;
    default:
      decrypt(rand());
      break;
  }
  

}

int main(int ac, char **av) {
  // sub esp, 0x20
  
  int a; // esp+0x1c

  srand(time(0));
  puts("***********************************");
  puts("*\t\tlevel03\t\t**");
  puts("***********************************");
  printf("Password:");
  scanf("%d", &a);
  test(a, 0x1337d00d);
  return 0;
}