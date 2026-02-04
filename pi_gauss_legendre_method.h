//VAMOS CRIAR UM PROGRAMA PARA COMPUTAR O NÚMERO π USANDO O ALGORITO DE GAUSS-LEGENDRE

/*

O ALGORITMO DE GAUSS-LEGENDRE ENVOLVEO FATO QUE AS SEQUÊNCIAS DEFINIDAS PELAS RELAÇÕES RECURSIVAS DEFINIDAS PELAS IDENTIDADES
a(n+1)=[a(n)+b(n)]/2 E b(n+1)=√[a(n)b(n)] CONVERGEM PARA n-> ∞. PARA VALORES APROPRIADOS DE a(0) E b(0), AS SEQUÊNCIAS EM
QUESTÃO CONVERGEM PARA VALORES ESPEFÍCOS DAS FUNÇÕES INTEGRAIS ELIPTÍCAS DO PRIMEIRO E SEGUNDO TIPO.

O MÉTODO DE GAUSS-LEGENDRE APESAR DE CONVERGIR RAPIDAMENTE PARA π (QUADRÁTICO, COM OS DÍGITOS CORRETOS DUPLICANDO A CADA
ITERAÇÃO), NÃO É MUITO USADO NA PRÁTICA DEVIDO AO ALTO ESPAÇO NECESSÁRIO.


PARA MAIORES INFORMAÇÕES: https://en.wikipedia.org/wiki/Gauss–Legendre_algorithm
                          Experimental Number Theory by Fernando Rodriguez Villegas

*/



//*******************************************************************************************************************************
//CABEÇALHO
#ifndef PI_GAUSS_LEGENDRE_METHOD_H
#define PI_GAUSS_LEGENDRE_METHOD_H
#include<stdio.h>
#include<stdlib.h>
#include<stdint.h>
#include<math.h>
#include<gmp.h>


//*******************************************************************************************************************************
//DECLARAÇÃO DE FUNÇÕES
void pi_legendre_gauss_algorithm(mpf_t, int);


//*******************************************************************************************************************************
//FUNÇÕES
//Função que compputa o número π usando o algortimo de Gauss-Legendre
void pi_legendre_gauss_algorithm(mpf_t pi, int iter){

  //Variáveis locais
  mpf_t one, two, root2;
  mpf_t a0, a1, b0, b1;
  mpf_t t0, t1, p0, p1;
  mpf_t v0, v1, v2, v3;

  //Inicialização de variáveis GMP
  mpf_init2(one, 32368); mpf_init2(two, 32368); mpf_init2(root2, 32368);
  mpf_init2(a0, 32368); mpf_init2(a1, 32368); mpf_init2(b0, 32368); mpf_init2(b1, 32368);
  mpf_init2(t0, 32368); mpf_init2(t1, 32368); mpf_init2(p0, 32368); mpf_init2(p1, 32368);
  mpf_init2(v0, 32368); mpf_init2(v1, 32368); mpf_init2(v2, 32368); mpf_init2(v3, 32368);


  //Procedimentos
    //Ajuste de variáveis
    mpf_set_d(one, 1.0);  mpf_set_d(two, 2.0); mpf_sqrt(root2, two);
    mpf_set(a0, one); mpf_div(b0, root2, two); mpf_set(p0, one);
    mpf_set(v0, one); mpf_div(v1, v0, two); mpf_div(t0, v1, two);
    

    //Loop principal: atualizando variáveis
    for(int i=0; i<iter; ++i){

      mpf_add(v0, a0, b0); mpf_div(a1, v0, two);//a(n+1)=[a(n)+b(n)]/2
      mpf_mul(v0, a0, b0); mpf_sqrt(b1, v0);//b(n+1)=√[a(n)b(n)] 
      mpf_mul(p1, p0, two);//p(n+1)=2p(n)
      mpf_sub(v0, a1, a0); mpf_mul(v1, v0, v0); mpf_mul(v2, p0, v1); mpf_sub(t1, t0, v2);//t(n+1)=t(n)-p(n)[a(n+1)-a(n)]²
 
      //Atualizando variáveis para a próxima iteração
      mpf_set(a0, a1); mpf_set(b0, b1);   
      mpf_set(t0, t1); mpf_set(p0, p1);
  
    }
    

    //Computando o  valor de π=[a(n+1)+b(n+1)]²/[4t(n+1)]
    mpf_add(v0, a1, b1); mpf_mul(v1, v0, v0);
    mpf_mul(v2, two, t1); mpf_mul(v3, two, v2);
    mpf_div(pi, v1, v3);
  

    //Limpando o cachê de memória
    mpf_clear(one); mpf_clear(two); mpf_clear(root2);
    mpf_clear(a0); mpf_clear(a1); mpf_clear(b0); mpf_clear(b1); 
    mpf_clear(t0); mpf_clear(t1); mpf_clear(p0); mpf_clear(p1);
    mpf_clear(v0); mpf_clear(v1); mpf_clear(v2); mpf_clear(v3);


};


//*******************************************************************************************************************************
//FIM DO HEADER
#endif
