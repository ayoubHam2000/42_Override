## Access for level00
```
level00
```

## Explanation
By checking the source code, it is easy to just provide `5276` as the password to direct the program flow to execute `system('/bin/sh')`, since the program has SUID, this allow us to have a shell with the privileges of level01.


## Exploitation
```
level00@OverRide:~$ ./level00 
***********************************
* 	     -Level00 -		  *
***********************************
Password:5276

Authenticated!
$ cat /home/users/level01/.pass
uSq2ehEGT6c9S24zbshexZQBXUGrncxn5sD5QfGL
```

## Flag for level01
```
uSq2ehEGT6c9S24zbshexZQBXUGrncxn5sD5QfGL
```