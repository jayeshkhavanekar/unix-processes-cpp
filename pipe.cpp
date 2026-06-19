#include<iostream>
#include<unistd.h>
using namespace std;
int main(int argc, char* argv[]){
    int fd[2];
    pipe(fd);
    //fd 0 = read
    //fd 1 = write

    int id = fork();
    if(id == 0){
        //child process
        close(fd[0]);
        int x;
        cout<<"INPUT A NUMBER : ";
        cin>> x;
        write(fd[1], &x, sizeof(x));
        close(fd[1]);
    }

    else{
        //parent process
        close(fd[1]);
        int y;
        read(fd[0], &y, sizeof(y));
        cout<<"RECEIVED FROM CHILD : " <<y << "\n";
        close(fd[0]);
    }

    return 0;
}