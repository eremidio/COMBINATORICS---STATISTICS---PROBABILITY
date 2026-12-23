//VAMOS CRIAR UM PROGRAMA PARA TESTAR AS ROTINAS CRIADAS NO ARQUIVO euler_mascheroni_constant.h
//COMPILAR ESTE PROGRAMA COM O COMANDO: gcc -o euler_mascheroni_constant euler_mascheroni_constant.c -lgmp -lmpfr -O2


//Cabeçalho
#include"euler_mascheroni_constant.h"
#include<stdio.h>


//Função principal
int main(){

  //Variáveis locais
  uint64_t n;
  mpf_t euler_mascheroni;
  mpf_init2(euler_mascheroni, 262144);


  //Procedimento
    //Recebendo o input do usuário
    printf("[Inteiro - número de iterações do algoritmo] n: ");
    if(scanf("%lu", &n)!=1);

    //Computando a constante de Euler-Mascherorni
    compute_euler_mascheroni_constant(euler_mascheroni, n);
    gmp_printf("γ ≃ %.50001Ff...\n",  euler_mascheroni);

    //Limpando o cachê de memória
    mpf_clear(euler_mascheroni);


  //Finalizando a aplicação
  return 0;

}

