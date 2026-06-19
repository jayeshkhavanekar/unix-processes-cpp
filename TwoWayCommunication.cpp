//TWO WAY COMMUNICATION BETWEEN PROCESSES WITH PIPES

#include<iostream>
#include<unistd.h>
using namespace std;
int main(){
    int fd1[2]; // parent to child
    int fd2[2]; // child to parent

    if(pipe(fd1) == -1 || pipe(fd2) == -1) {
    perror("pipe failed");
    return 1;
}

    int pid = fork();

    if(pid == 0){
        //CHILD PROCESS
        close(fd1[1]);
        close(fd2[0]);

        int x;
        read(fd1[0], &x, sizeof(x));
        cout<<"CHILD RECEIVED : "<< x<< "\n";


        int y = x*2;
        write(fd2[1], &y, sizeof(y));

        close(fd1[0]);
        close(fd2[1]);

    }
    else{
        //PARENT PROCESS
        close(fd1[0]);
        close(fd2[1]);

        int x = 10;
        cout<<"PARENT IS SENDING "<<x<< endl;
        write(fd1[1], &x, sizeof(x));

        int result;
        read(fd2[0], &result, sizeof(result));
        cout<<"PARENT RECEIVED : "<<result <<endl;

        close(fd1[1]);
        close(fd2[0]);

    }
    return 0;
}

