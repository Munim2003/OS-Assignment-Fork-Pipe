#include <iostream>
#include <cstdlib>
#include <ctime>
#include <unistd.h>
#include <sys/wait.h>
#include <climits>

using namespace std;

int main()
{
    const int SIZE = 20;
    int arr[SIZE];

    srand(static_cast<unsigned>(time(nullptr)));
    for (int i = 0; i < SIZE; i++)
    {
        arr[i] = (rand() % 100) + 1; // 1..100
    }

    cout << "Array: ";
    for (int i = 0; i < SIZE; i++)
        cout << arr[i] << " ";
    cout << "\n\n";

    int fd[2];
    if (pipe(fd) == -1)
    {
        perror("pipe");
        return 1;
    }

    pid_t pid = fork();
    if (pid < 0)
    {
        perror("fork");
        return 1;
    }

    if (pid == 0)
    {
        close(fd[0]);

        int childMin = INT_MAX;
        for (int i = SIZE / 2; i < SIZE; i++)
        {
            if (arr[i] < childMin)
                childMin = arr[i];
        }

        if (write(fd[1], &childMin, sizeof(childMin)) == -1)
        {
            perror("write");
            close(fd[1]);
            return 1;
        }
        close(fd[1]);

        cout << "[Child]  PID = " << getpid()
             << " | Min (second half) = " << childMin << "\n";
        return 0;
    }

    close(fd[1]);

    int parentMin = INT_MAX;
    for (int i = 0; i < SIZE / 2; i++)
    {
        if (arr[i] < parentMin)
            parentMin = arr[i];
    }

    int childMinFromPipe = INT_MAX;
    if (read(fd[0], &childMinFromPipe, sizeof(childMinFromPipe)) == -1)
    {
        perror("read");
        close(fd[0]);
        return 1;
    }
    close(fd[0]);

    waitpid(pid, nullptr, 0);

    int overallMin = (parentMin < childMinFromPipe) ? parentMin : childMinFromPipe;

    cout << "[Parent] PID = " << getpid()
         << " | Min (first half) = " << parentMin << "\n";

    cout << "\nFinal minimum of entire array = " << overallMin << "\n";
    return 0;
}