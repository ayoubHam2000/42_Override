## Access for level03
```
Hh74RPnuQ9sa5JAEXgNWCqz7sXGnh5J5M9KfPg3H
```

## Explanation
This program uses `decrypt` function on a string ```'Q}|u`sfg~sf{}|a3'```, applying the formula `a ^ str[i]`. The result is then compared to the string`'Congratulations'` and if they match, `system("/bin/sh")` is executed. All we need to do is to provide the correct number `a`

It turns out that `a` is obtained as `0x1337d00d - our_input_number` and the results is then used in a switch statement.

Therefore, we just need to identify which case in the switch statement leads to a successful match, and provide the corresponding input value.

## Exploitation

> C code to determine the value of `a`

```c
#include <stdio.h>

int main() {
  char str[] = "Q}|u`sfg~sf{}|a3";
  char buffer[0x11];

  int a = 1;
  while (a < 0x15) {
    int i = 0;
    while (i < 0x10) {
      buffer[i] = str[i] ^ a;
      i++;
    }
    buffer[i] = 0;
    printf("%d -> %s\n", a, buffer);
    a++;
  }

  return 0;
}
```

> Using the results to provide the correct input.

```
18 -> Congratulations! -> 0x12
322424845 - 18 = 322424827
```

```
level03@OverRide:~$ ./level03 
***********************************
*		level03		**
***********************************
Password:322424827
$ cat /home/users/level04/.pass
kgv3tkEb9h2mLkRsPkXRfc2mHbjMxQzvb2FrgKkf
```

## Flag for level03
```
kgv3tkEb9h2mLkRsPkXRfc2mHbjMxQzvb2FrgKkf
```
