//VAMOS CRIAR UM PROGRAMA PARA TESTAR AS ROTINAS CRIADAS NO ARQUIVO pi_gauss_legendre_method.h
//COMPILAR ESTE PROGRAMA COM O COMANDO: gcc -o pi_gauss_legendre_method pi_gauss_legendre_method.c -lgmp -O2


//Cabeçalho
#include"pi_gauss_legendre_method.h"


//Função principal
int main(){

  //Variáveis locais
  int n, d;
  mpf_t pi;
  mpf_init2(pi, 32368);


  //Procedimento
    //Recebendo o input do usuário
    printf("[Inteiro - número de iterações do algoritmo] n: ");
    if(scanf("%d", &n));
    printf("[Inteiro - número de dígitos de π a serem exibidos] d: ");
    if(scanf("%d", &d))

    //Computando a razão de ouro
    pi_legendre_gauss_algorithm(pi, n);
    gmp_printf("π ≃ %.*Ff...\n", d, pi);

    //Limpando o cachê de memória
    mpf_clear(pi);


  //Finalizando a aplicação
  return 0;

}
