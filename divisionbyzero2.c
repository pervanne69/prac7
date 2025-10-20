/* ----------------------------------------------------*/
/* ИМЯ: Pogosian Samvel, ID пользователя: 23К0180      */
/* ДАТА: 02/10/2025                                    */
/* НАЗНАЧЕНИЕ ПРОГРАММЫ:                               */
/* Демонстрация обработки деления на ноль с использованием*/
/* сигнала SIGFPE.                                     */
/* Программа перехватывает целочисленное деление на 0, */
/* выводит сообщение об ошибке и корректно завершает программу.*/
/* ИМЯ ФАЙЛА: dividebyzero_signal.c                     */
/* ----------------------------------------------------*/
/* ФУНКЦИИ:                                            */
/* main()                 – выполняет следующие действия:*/
/*                          1) Устанавливает обработчик SIGFPE.*/
/*                          2) Инициализирует переменные v1=121, v2=0.*/
/*                          3) Выполняет деление v1/v2.*/
/*                          4) Если деление прошло без SIGFPE, выводит результат.*/
/* handler_dividebyzero() – вызывается при возникновении SIGFPE, */
/*                          выводит сообщение о делении на ноль и завершает программу.*/
/* ----------------------------------------------------*/


#include<stdio.h>
#include<signal.h>
#include<stdlib.h>


void handler_dividebyzero(int signum);

int main() {
   int result;
   int v1, v2;
   void (*sigHandlerReturn)(int);
   sigHandlerReturn=signal(SIGFPE, handler_dividebyzero);
   if (sigHandlerReturn == SIG_ERR) {
      perror("Signal Error: ");
      return 1;
   }
   v1 = 121;
   v2 = 0;
   result = v1/v2;
   printf("Result of Divide by Zero is %d\n", result);
   return 0;
}

void handler_dividebyzero(int signum) {
   if (signum == SIGFPE) {
      printf("Received SIGFPE, Divide by Zero Exception\n");
      exit (0);
   } 
   else
      printf("Received %d Signal\n", signum);
      return;
}

