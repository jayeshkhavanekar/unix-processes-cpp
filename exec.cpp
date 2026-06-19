/*
fork()
Creates duplicate process

exec()
Replaces process memory with new program
Never returns if successful

wait()
Parent blocks until child finishes
Prevents zombie process
*/

#include<iostream>
#include<unistd.h>
#include<sys/wait.h>
using namespace std;
int main(){
    
    int pid = fork();

    if(pid < 0) {
        perror("fork failed");
        return 1;
    }

    if(pid == 0){
        //child
        cout<<"CHILD EXECUTING...\n";
        execlp("ls", "ls", NULL);

        perror("EXEC FAILED");

    }
    else{
        //parent
        cout<<"PARENT WAITING FOR CHILD...\n";
        wait(NULL);
        cout<<"PARENT : CHILD FINISHED \n";

    }
    return 0;
}