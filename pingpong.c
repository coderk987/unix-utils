#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(int argc, char* argv[]){
    int pipe1[2]; // Child(1) => Parent(0)
    int pipe2[2];  // Parent(1) => Child(0)

    pipe(pipe1);
    pipe(pipe2);

    int pid = fork();

    if(pid==-1) exit(2);

    if(pid==0){
        //child
        close(pipe1[0]);
        close(pipe2[1]);

        while(1){
            int x;
            read(pipe2[0],&x,sizeof(x)); //Child doesnt run till its queue has something from the parent
            printf("Received From Parent: %d\n", x);
            int y;
            printf("Enter Y:");
            scanf("%d", &y);
            int res = x+y;
            write(pipe1[1], &res,sizeof(res));
            printf("Sent to Parent: %d\n", res);
        }

        close(pipe1[1]);
        close(pipe2[0]);
    }else{
        //parent
        close(pipe1[1]);
        close(pipe2[0]);

        while(1){
            int x;
            printf("Enter X:");
            scanf("%d", &x);
            write(pipe2[1], &x, sizeof(x));
            printf("Sent to Child: %d\n", x);
            int res;
            read(pipe1[0], &res, sizeof(res)); //Parent is put to sleep till pipe dosnt have something to read
            printf("Received from Child: %d\n\n", res);
            //sleep(2);
        }

        close(pipe1[0]);
        close(pipe2[1]);
    }

    return 0;
}