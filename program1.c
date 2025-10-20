/* ----------------------------------------------------*/
/* ИМЯ: Pogosian Samvel, ID пользователя: 23К0180      */
/* ДАТА: 02/10/2025                                    */
/* НАЗНАЧЕНИЕ ПРОГРАММЫ:                               */
/* Реализация простой оболочки с поддержкой Ctrl+C     */
/* и имитацией кванта времени через сигнал SIGALRM.   */
/* Пользовательский ввод выполняется в дочернем       */
/* процессе; нажатие Ctrl+C или таймер приостанавливает*/
/* текущий процесс и возвращает управление оболочке.   */
/* ИМЯ ФАЙЛА: program1.c                                */
/* ----------------------------------------------------*/
/* ФУНКЦИИ:                                            */
/* ctrl_c_handler()  – перехватывает Ctrl+C (SIGINT),  */
/*                    приостанавливает текущий процесс*/
/*                    и возвращает управление shell.  */
/* alarm_handler()   – обрабатывает сигнал SIGALRM,    */
/*                    имитирует квант времени, приостанавливая */
/*                    дочерний процесс.              */
/* main()            – основной цикл shell: выводит    */
/*                    приглашение, читает команды,    */
/*                    создаёт дочерний процесс,       */
/*                    устанавливает таймер для кванта,*/
/*                    ждёт завершения или остановки.  */
/* ----------------------------------------------------*/


#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>
pid_t current_child = 0; // текущий запущенный процесс


void alarm_handler(int signum) {
    if (current_child > 0) {
        printf("\n[Handler] Time quantum expired; stopping child process %d\n", current_child);
        kill(current_child, SIGSTOP);
        current_child = 0;
    }
}

void ctrl_c_handler(int sugnum) {
    if (current_child > 0) {
        printf("\nHandler Ctrl+C detected; stopping child process %d\n", current_child);
        kill(current_child, SIGSTOP); // приостанавливаем текущий процесс
        current_child = 0; // сброс текущего процесса
    }
    printf("[Hadnler] Returning to shell promt\n");
}

int main() {
    // Устанавливаем обработчик SIGINT
    if (signal(SIGINT, ctrl_c_handler) == SIG_ERR) {
        perror("signal");
        exit(1);
    }

    // Перехват SIGALRM (квант времени)
    if (signal(SIGALRM, alarm_handler) == SIG_ERR) {
        perror("signal alarm");
        exit(1);
    }

    char command[256];

    while (1) {
        printf("my_shell> ");
        fflush(stdout);

        if (!fgets(command, sizeof(command), stdin)) {
            break; // EOF или ошибка ввода
        }

        // Убираем символ конца строки
        command[strcspn(command, "\n")] = 0;

        if (command[0] == 0) {
            continue; // пустая команда
        }

        pid_t pid = fork();
        if (pid == 0) {
            // дочерний процесс выполняет команду через execvp
            char *args[] = {command, NULL};
            execvp(command, args);
            perror("execvp failed");
            exit(1);
        } else if (pid > 0) {

            // родительский процесс запоминает текущего ребенка
            current_child = pid;

            alarm(5);
            int status;
            waitpid(pid, &status, WUNTRACED); // ждем завершения или остановки child
            
            alarm(0);

            current_child = 0;
        } else {
            perror("fork failed");
        }
    }
    printf("Exiting shell\n");
    return 0;
}
