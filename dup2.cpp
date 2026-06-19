/*
I HAVE ALSO USED FORK AND EXECVP IN MY CODE
DUP2 REDIRECTS THE CONTENT TO THE FILE INSTEAD OF TERMINAL
COUT ---> STDOUT ----> OUTPUT.TXT
*/

#include <iostream>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>

using namespace std;

int main() {

    pid_t pid = fork();

    if (pid == 0) {  // Child

        int fd = open("output.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);

        dup2(fd, STDOUT_FILENO);   // stdout -> file

        close(fd);

        char *args[] = {
            (char*)"ls",
            nullptr
        };

        execvp(args[0], args);

        perror("execvp failed");
    }

    else {   // Parent

        wait(NULL);

        cout << "Child completed.\n";
    }

    return 0;
}