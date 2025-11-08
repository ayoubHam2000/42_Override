#include <stdio.h>

int main()
{
  char buffer[0x64];
  
  fgets(buffer, 0x64, stdin);

  int a = 0; //0x8c
  while (a < strlen(buffer)) {
    if (buffer[a] > 0x40 && buffer[a] <= 0x5a) {
      buffer[a] = buffer[a] ^ 0x20;
    }
    a++;
  }
  printf(buffer);
  exit(0);
}