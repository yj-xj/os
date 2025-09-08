/*
* Filename : ppipe.c
* copyright : (C) 2006 by zhanghonglie
* Function : 利用管道实现在父子进程间传递整数
*/
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

int fx(int x) {
    if (x == 1) {
        return 1;
    }
    else {
        return fx(x - 1) * x;
    }
}
int fy(int y) {
    if (y == 1 || y == 2) {
        return 1;
    }
    else {
        return fy(y - 1) + fy(y - 2);
    }

}
int fxy(int x, int y) {
    return f(x) + f(y);
}

int main(int argc, char* argv[])
{
    int pid1; //进程号
    int pid2;
    int pipe1[2]; //存放第一个无名管道标号
    int pipe2[2]; //存放第二个无名管道标号
    int x; // 存放要传递的整数
    int y;
    int fx;
    int fy;
    int fxy;
    printf("input x and y:\n");
    scanf("%d, %d", &x, &y);
    //使用pipe()系统调用建立两个无名管道。建立不成功程序退出，执行终止
    if (pipe(pipe1) < 0) {
        perror("pipe not create");
        exit(EXIT_FAILURE);
    }
    if (pipe(pipe2) < 0) {
        perror("pipe not create");
        exit(EXIT_FAILURE);
    }

    //使用fork()系统调用建立子进程,建立不成功程序退出，执行终止
    if ((pid1 = fork()) < 0) {
        perror("process not create");
        exit(EXIT_FAILURE);
    }

    //子进程号等于0 表示子进程在执行,
    else if (pid1 == 0) {
        fx = fx(x);
        close(pipe1[0]);
        write(pipe1[1], &fx, sizeof(int));
        close(pipe1[1]);
        //子进程执行结束
        exit(EXIT_SUCCESS);
    }

    //子进程号大于0 表示父进程在执行,
    else {
        if ((pid2 = fork()) < 0) {
            perror("process not create");
            exit(EXIT_FAILURE);
        }
        else if (pid2 == 0) {
            close(pipe2[0]);
            fy = fy(y);
            write(pipe2[1], &fy, sizeof(int));
            close(pipe2[1]);
            exit(EXIT_SUCCESS);
        }
        // 父进程负责从管道2的0端读,管道1的1端写，
        // 所以关掉管道1 的0 端和管道2 的1端。
        else {
            close(pipe1[1]);
            close(pipe2[1]);
            read(pipe1[0], &fx, sizeof(int));
            read(pipe2[0], &fy, sizeof(int));
            fxy = fx + fy;
            printf("f(x)=%d\n", fx);
            printf("f(y)=%d\n", fy);
            printf("f(x,y)= %d\n", fxy);
            close(pipe1[0]);
            close(pipe2[0]);
        }

    }
    //父进程执行结束
    return EXIT_SUCCESS;
}