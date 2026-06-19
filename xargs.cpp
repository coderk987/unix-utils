#include <iostream>
#include <vector>
#include <string>
#include <unistd.h>     
#include <sys/wait.h> 
#include <sys/types.h>

using namespace std;

int main(int argc, char* argv[]){
    
    vector<string> tokens;
    char* command = argv[1];
    string s;
    while(cin>>s){
        tokens.push_back(s);
    }

    pid_t pid = fork();
    if(pid==0){
        vector<char *> newargs;
        for(int i=1;i<argc;i++) newargs.push_back(argv[i]);
        for(auto &tok: tokens) newargs.push_back(const_cast<char*>(tok.c_str()));
        newargs.push_back(NULL);
        execvp(command, newargs.data());
        exit(0);
    }else{
        waitpid(pid, NULL, 0);
    }

    return 0;
}