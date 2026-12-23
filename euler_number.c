//VAMOS CRIAR UM PROGRAMA QUE IMPLEMENTA AS ROTINAS CRIADAS NO ARQUIVO euler_number.h
//COMPILAR ESTE PROGRAMA: gcc -o euler_number euler_number.c -lm -lgmp -O2


//Cabeçalho
#include"euler_number.h"
#include<stdio.h>


//Função principal
int main(){

  //Variáveis locais
  int n;
  mpf_t euler;
  mpf_init2(euler, 524288);


  //Procedimento
    //Recebendo o input do usuário
    printf("[Inteiro - número de iterações do algoritmo] n: ");
    if(scanf("%d", &n)!=1);

    //Computando o número de Euler
    compute_euler_number(euler, n);
    gmp_printf("e ≃ %.100000Ff...\n",  euler);

    //Limpando o cachê de memória
    mpf_clear(euler);


  //Finalizando a aplicação
  return 0;

}
