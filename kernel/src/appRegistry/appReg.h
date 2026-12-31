#define NULL ((void *)0)
#define REGISTERAPPSCOUNT 32

int reggisterApp(char*, void (*entry)(void));

int callApp(int);