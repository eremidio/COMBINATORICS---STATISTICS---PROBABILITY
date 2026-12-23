//VAMOS CRIAR UM PROGRAMA PARA COMPUTAR O NÚMERO DE EULER e

/*

O NÚMERO DE EULER e≃2,7818... É UM NÚMERO IRRACIONAL TRANSCENDENTAL. UMA DAS CONSTANTES MAIS IMPORTANTES EM MATEMÁTICA ESTE NÚMERO
É A BASE DO LOGARITMO NATURAL, SENDO RECORRENTE EM PROBLEMAS ENVOLVENDO O CRESCIMENTO EXPONENCIAL, PROBABILIDADE, ENTRE OUTRAS
ÁREAS DA MATEMÁTICA.

e PODE SER COMPUTADO USANDO-SE A EXPANSÃO DA FUNÇÃO EXPONECIAL EM SÉRIE DE TAYLOR e^x=Σ{x^n}/n! n = 0, 1, 2, ...; COM x=1. SOMAS
PARCIAIS DESTA SEŔIE PODEM SER COMPUTADAS DE FORMA MAIS EFICIENTE USANDO-SE AS FUNÇÕES RECURSIVAS p(a, b) E q(a,b) COM ARGUMENTOS
INTEIROS a, b DEFINIDAS POR MEIO DAS RELAÇÕES:

q(a, b) = b SE b=a+1 
q(a, b) = q(a, m)q(m, b) CASO CONTRÁRIO COM m=|_(a+b)/2_|

p(a, b) = b SE b=a+1 
p(a, b) = p(a, m)q(m, b)+p(m, b) CASO CONTRÁRIO COM m=|_(a+b)/2_|

A n-ÉSIMA APROXIMAÇÃO DA SÉRIE DE TAYLOR É DADA POR e~1+p(0, n)/q(0, n). COMBINADO COM EFICIENTES ROTINAS PARA ARITMÉTICA DE
PRECISÃO MÚLTIPLA ESSAS RELAÇÕES PERMITEM CALCULAR OS DÍGITOS DE e COM O GRAU DE PRECISÃO DESEJADO.


PARA MAIORES INFORMAÇÕES: https://en.wikipedia.org/wiki/E_(mathematical_constant)#Computing_the_digits


*/


//************************************************************************************************************************************
//CABEÇALHO
#ifndef EULER_NUMBER_H
#define EULER_NUMBER_H
#include<stdlib.h>
#include<stdint.h>
#include<math.h>
#include<gmp.h>


//************************************************************************************************************************************
//DECLARAÇÕES DE FUNÇÕES
void compute_pq_functions(mpz_t, mpz_t, int64_t, int64_t);
void compute_euler_number(mpf_t, int);


//************************************************************************************************************************************
//FUNÇÕES 
//Funções que computam as funções p(a, b) e q(a,b) 
void compute_pq_functions(mpz_t p, mpz_t q, int64_t a, int64_t b){

  //Caso base: b=a+1
  if(b==(a+1)){
    mpz_set_si(p, 1);
    mpz_set_si(q, b);
    return;
  }

  //Caso geral: chamada recursiva da função

  //Variáveis locais
  int64_t m=floor((a+b)/2.0);
  mpz_t p_am, q_am, p_mb, q_mb;

  //Inicializando as variáveis locais
  mpz_init(p_am); mpz_init(q_am); mpz_init(p_mb); mpz_init(q_mb); 

  //Procedimento
    //Chamada recursiva da função
    compute_pq_functions(p_am, q_am, a, m);
    compute_pq_functions(p_mb, q_mb, m, b);

    //Computando os valores de p(a, b) e q(a,b)
    mpz_mul(q, q_am, q_mb);
    mpz_mul(p, p_am, q_mb); mpz_add(p, p, p_mb);

    //Limpando o cachê de memória
    mpz_clear(p_am); mpz_clear(q_am); mpz_clear(p_mb); mpz_clear(q_mb);

};


//Função que computa o número de Euler e
void compute_euler_number(mpf_t e, int n){

  //Variáveis locais
  mpz_t p, q;
  mpf_t num, den, ratio;

  //Inicializando as variáveis locais
  mpz_init(p); mpz_init(q);
  mpf_init2(num, 524288); mpf_init2(den, 524288); mpf_init2(ratio, 524288);


  //Procedimento
    //Caculando o valor de p(a, b) e q(a,b)
    compute_pq_functions(p, q, 0, (int64_t)n);

    //Computando o número de Euler
    mpf_set_z(num, p); mpf_set_z(den, q);
    mpf_div(ratio, num, den);

    mpf_set_d(e, 1.0);
    mpf_add(e, e, ratio);    

    //Limpando o cachê de memória
    mpz_clear(p); mpz_clear(q);
    mpf_clear(num); mpf_clear(den); mpf_clear(ratio);


};

//************************************************************************************************************************************
//FIM DO HEADER
#endif

