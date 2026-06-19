#include <stdio.h>
#include <dirent.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <string.h>
#include <time.h>
#include <pwd.h>
#include <sys/types.h>

void detailed_print(struct dirent *entry){
    struct stat info;
    stat(entry->d_name, &info);

    printf("%d  ", info.st_mode);

    printf("%ldKB  ", ((info.st_size+1024)/1024));

    struct passwd *pws = getpwuid(info.st_uid);
    printf("%s  ", pws->pw_name);

    time_t timestamp = info.st_mtime;
    struct tm *lt = localtime(&timestamp);
    char time_text[64];
    strftime(time_text, sizeof(time_text), "%Y-%m-%d %H:%M:%S", lt);
    printf("%s  ", time_text);

    if(entry->d_name[0]=='.'){
        printf("\033[42m%s\033[0m\n" , entry->d_name);
    }else{
        printf("\033[1;32m%s\033[0m\n" , entry->d_name);
    }
}

int main(int argc, char* argv[]){
    char cwd[1024];
    int list_flag = 0;
    int hidden_flag = 0;
    int path_flag = 0;

    if(argc>=2){
        if(strcmp(argv[1],"-a")==0){
            hidden_flag=1;
        }else if(strcmp(argv[1],"-l")==0){
            list_flag=1;
        }else if(strcmp(argv[1],"-al")==0){
            hidden_flag=1;
            list_flag=1;
        }else{
            path_flag=1;
            strcpy(cwd, argv[1]);
        }
    }
    if(argc==3){
        path_flag=1;
        strcpy(cwd, argv[2]);
    }

    if((path_flag==1) || getcwd(cwd, sizeof(cwd))!=NULL){
        DIR *folder = opendir(cwd);
        struct dirent *entry;
        if(folder==NULL){
            char *filename = strrchr(cwd, '/');
            filename++;
            printf("\033[1;32m%s\033[0m\n" , filename);
        }else{
            while(entry=readdir(folder)){
                if(entry->d_name[0]=='.' && hidden_flag==0){
                    continue;
                }

                if(list_flag==1){
                    detailed_print(entry);
                }else{
                    if(entry->d_name[0]=='.'){
                        printf("\033[42m%s\033[0m  " , entry->d_name);
                    }else{
                        printf("\033[1;32m%s\033[0m  " , entry->d_name);
                    }
                }
            }
            printf("\n");
            closedir(folder);
        }
    }else{
        exit(1);
    }
    return 0;
}