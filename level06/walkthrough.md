## Access for level06
```
h4GtNnaMs2kZFN92ymTr2DcJHAzMfzLW25Ep59mq
```

## Explanation
The program calls `/bin/sh` only if the `auth()` function returns 0. When entering the login, the program computes its hash and compares it to the provided serial.

To exploit this, we can input a random string, let the program calculate its corresponding serial hash, and then re-enter both the same string and the matching serial. This causes `auth()` to return 0, triggering the `/bin/sh` call.

The ptrace check can be bypassed either by skipping it using a GDB jump command or by running the reversed (patched) version of the program.

## Exploitation

> Using 'sdfsdf' as Login
```
b *0x80487ae // before ptrace
b *0x8048863
jump *0x80487ed
(gdb) x/wx $ebp-0x10
0xffffd268:     0x005f1b04
(gdb) print /d 0x005f1b04
$1 = 6232836
```

```
level06@OverRide:~$ ./level06 
***********************************
*		level06		  *
***********************************
-> Enter Login: sdfsdf
***********************************
***** NEW ACCOUNT DETECTED ********
***********************************
-> Enter Serial: 6232836
Authenticated!
$ 
```

Or just using the modified source.c at `./resources/main.c` 


## Flag for level07
```
Level Pass: GbcPDRgsFK77LNnnuh7QyFYA2942Gp8yKj9KrWD8
```
