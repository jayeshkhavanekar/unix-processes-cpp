/*
I HAVE USED SIGKILL, SIGCONT, SIGSTOP IN MY CODE
THIS CODE HELPED ME TO UNDERSTAND SIGNAL CONTROLLING 
*/
#include<iostream>
#include<unistd.h>
#include<sys/wait.h>
#include<signal.h>
using namespace std;
int main(){

    int id = fork();

    if(id == 0){
        //child 
        while(1){
            cout<<"HELLO WORLD \n";
            sleep(1);
        }
    }
    else{
        //parent
        sleep(5);
        kill(id, SIGSTOP);
        sleep(3);
        kill(id, SIGCONT);
        sleep(5);
        kill(id, SIGKILL);
        wait(NULL);
    }
    return 0;
}