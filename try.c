#include<stdio.h>
#include<unistd.h>// getpid & getppid & sleep
#include<sys/wait.h>// wait
#include<stdlib.h>// exit
int main(){
 pid_t p0, p1, p2 , p3 , p4;
 int i;
 p0=fork();
 if (p0==0)
 {
    p1=fork();
    p1=getpid();
    p1=getppid();
    p1=exit(0);
 }
  if (p1==0)
 {
    p2=fork();
    p2=getpid();
    p2=getppid();
    p2=exit(0);
 }
  if (p2==0)
 {
    p3=fork();
    p3=getpid();
    p3=getppid();
    p3=exit(0);

    p4=fork();
    p4=getpid();
    p4=getppid();
    p4=exit(0);
 }
 p0=wait(NULL);
 p1=wait(NULL);
 p2=wait(NULL);

 sleep(3);
}
