#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

int main(int argc, char* argv[]){
    if(argc==1) exit(1);

    char option='x';
    if(argv[1][0] == '-'){
        if(strlen(argv[1])==2){
            option = argv[1][1];
        }
    }

    int i=1;
    if(option!='x') i++;
    for(;i<argc;i++){
        int fd = open(argv[i], O_RDONLY);
        if(fd==-1){
            printf("Error with file: %s", argv[i]);
            exit(1);
        }
        int line = 1;
        int flag = 1;
        do{
            char c;
            int r = read(fd, &c, 1);
            if(r<=0) break;
            if(flag){
                flag=0;
                if(option=='n' || (option=='b' && c!='\n') ){
                    char buf[20];
                    int len = snprintf(buf, sizeof(buf), "%d  ", line);
                    write(1, buf, len);
                    line++;
                }
            }
            write(1, &c, 1);
            if(c=='\n' && (option=='n' || option=='b')) flag = 1;
        }while(1);

        close(fd);
    }

    return 0;
}