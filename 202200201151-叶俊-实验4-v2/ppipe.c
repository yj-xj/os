/*
* Filename : ppipe.c
* copyright : (C) 2006 by zhanghonglie
* Function : 利用管道实现在父子进程间传递整数
*/
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

int fx(int x) {
    if (x == 1) return 1;
    else if (x > 1) {
        return fx(x - 1) * x;
    }
}

int fy(int y) {
    if (y == 1 || y == 2) return 1;
    else if (y > 2) {
        return fy(y - 1) + fy(y - 2);
    }
}

int fxy(int x, int y) {
    return x + y;
}

int main(int argc, char* argv[])
{
    int pid1, pid2; //进程号
    int pipe1[2]; //存放第一个无名管道标号
    int pipe2[2]; //存放第二个无名管道标号
    int x, y; // 存放要传递的整数
    int x0, y0, z;
    printf("please enter two number:");
    printf("\n");
    printf("x:");
    scanf("%d", &x);
    printf("\n");
    printf("y:");
    scanf("%d", &y);
    printf("\n");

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
    if (pid1 == 0) {
        //子进程负责从管道1的0端读,管道2的1端写，
        //所以关掉管道1 的1 端和管道2 的0端。
        close(pipe1[0]);
        x0 = fx(x);
        //每次循环从管道1 的0 端读一个整数放入变量X 中,
        //并对X 加1后写入管道2的1端，直到X大于10
        printf("f(x) = %d", x0);
        printf("\n");
        write(pipe1[1], &x0, sizeof(int));
        close(pipe1[1]);
    }

    //子进程号大于0 表示父进程在执行,
    else {
        // 父进程负责从管道2的0端读,管道1的1端写，
        // 所以关掉管道1 的0 端和管道2 的1端。
        pid2 = fork();
        if (pid2 < 0) {
            perror("process not create");
            exit(EXIT_FAILURE);
        }
        if (pid2 == 0) {
            close(pipe2[0]);
            //每次循环向管道1 的1 端写入变量X 的值,并从
            //管道2的0 端读一整数写入X 再对X加1，直到X 大于10
            y0 = fy(y);
            printf("f(y) = %d", y0);
            printf("\n");
            write(pipe2[1], &y0, sizeof(int));
            //读写完成后,关闭管道
            close(pipe2[1]);
        }
    }
    if (pid1 != 0 && pid2 != 0) {
        close(pipe1[1]);
        close(pipe2[1]);
        read(pipe1[0], &x0, sizeof(int));
        read(pipe2[0], &y0, sizeof(int));
        z = fxy(x0, y0);
        printf("f(x,y) = %d", z);
        printf("\n");
        close(pipe1[1]);
        close(pipe2[1]);
        //父进程执行结束
        return EXIT_SUCCESS;
    }
}