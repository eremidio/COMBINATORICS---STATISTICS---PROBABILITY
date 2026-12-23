//VAMOS CRIAR UM PROGRAMA QUE COMPUTA A CONSTANTE DE EULER-MASCHERONI γ

/*

A CONSTANTE DE EULER-MASCHERONI γ É UMA DAS CONSTANTES MAIS IMPORTANTES EM MATEMÁTICA SENDO RECORRENTE EM VÁRIAS FÓRMULAS
MATEMÁTICAS PRINCIPALMENTE EM ANÁLISE E TEORIA DOS NÚMEROS. MATEMATICAMENTE ESTA CONSTANTE É DEFINIDA COMO O LIMITE DA
DIFERENÇA DA n-ÉSIMA SOMA PARCIAL DA SÉRIE HARMÔNICA E ln(n): γ=Σ(1/n)-ln(n) COM n -> ∞.

VÁRIAS REPRESENTAÇÕES VIA SOMA PARCIAIS DE SÉRIES PODEM SER USADAS PARA APROXIMAR ESSA CONSTANTE. A IRRACIONALIDADE E A
TRANSCENDÊNCIA DE γ PERMANECEM UM PROBLEMA EM ABERTO (REFERENTE AO ANO DE 2026).

PARA MAIORES INFORMAÇÕES: https://pmc.ncbi.nlm.nih.gov/articles/PMC5602063/
                          https://en.wikipedia.org/wiki/Euler%27s_constant#Series_expansions


*/


//***********************************************************************************************************************
//CABEÇALHO
#ifndef EULER_MASCHERONI_CONSTANT_H
#define EULER_MASCHERONI_CONSTANT_H
#include<stdint.h>
#include<stdlib.h>
#include<gmp.h>
#include<mpfr.h>


//***********************************************************************************************************************
//DECLARAÇÃO DE FUNÇÕES
void compute_euler_mascheroni_constant(mpf_t, uint64_t);


//***********************************************************************************************************************
//FUNÇÕES
//Função que computa a constante de Euler-Mascheroni usando uma série finita com precisão O(2^{-n}) devido a Karatsuba
void compute_euler_mascheroni_constant(mpf_t euler_mascheroni, uint64_t n){

  //Variáveis locais
  mpfr_t v1, v2, v3, v4, log, gamma, one;
  uint64_t bound=(12*n+1);


  //Inicializando as variáveis locais
  mpfr_init2(v1, 262144); mpfr_init2(v2, 262144); mpfr_init2(v3, 262144); mpfr_init2(v4, 262144); 
  mpfr_init2(log, 262144); mpfr_init2(gamma, 262144); mpfr_init2(one, 262144);

  //Procedimento
    //Ajuste de variáveis
    mpfr_set_d(gamma, 1.0, MPFR_RNDN);
    mpfr_set_d(one, 1.0, MPFR_RNDN);
    mpfr_log_ui(log, n, MPFR_RNDN);//ln(n)
    mpfr_set_ui(v2, n, MPFR_RNDN);//v2=n^(i+1)
    mpfr_set_ui(v3, 1, MPFR_RNDN);//v3=(i-1)!


    //Loop principal
    for(uint64_t i=1; i<=bound; ++i){
      mpfr_div_ui(v1, one, (i+1), MPFR_RNDN);//v1=1/(i+1)
      mpfr_sub(v1, log, v1, MPFR_RNDN);//v1=ln(n)-{1/(i+1)}
      mpfr_mul_ui(v2, v2, n, MPFR_RNDN);//v2=n^(i+1)
      mpfr_set_ui(v4, (i+1), MPFR_RNDN);//v4=(i+1)

      mpfr_mul(v1, v1, v2, MPFR_RNDN);
      mpfr_div(v1, v1, v3, MPFR_RNDN);
      mpfr_div(v1, v1, v4, MPFR_RNDN);


      if((i-1)&1) mpfr_add(gamma, gamma, v1, MPFR_RNDN);
      else  mpfr_sub(gamma, gamma, v1, MPFR_RNDN);


      //Atualizando variáveis para o próximo loop
      mpfr_mul_ui(v3, v3, i, MPFR_RNDN);//v3=(i-1)!


    }


  //Resultado
  mpfr_get_f(euler_mascheroni, gamma, MPFR_RNDN);


  //Limpando o cachê de meómria  
  mpfr_clear(v1); mpfr_clear(v2); mpfr_clear(v3); mpfr_clear(v4); 
  mpfr_clear(log); mpfr_clear(gamma); mpfr_clear(one); 
    

};


//***********************************************************************************************************************
//FIM DO HEADER
#endif
