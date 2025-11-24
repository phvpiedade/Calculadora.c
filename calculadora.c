#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h> // Biblioteca utilizada para fazer as funções mais difíceis (log, cos, sen...)
#include <ctype.h> //Tive que pesquisar essa biblioteca pra conseguir ler o que é número e o que é símbolo
#include "calculadora.h"

// COloquei uma função no main para executar os testes de acordo com os do arquivo pdf guia do projeto.
// Compilei usando gcc calculadora.c main.c -o calculadora.exe -lm por causa da biblioteca .math

//COnstantes
#define TAM_MAX_PILHA 100
#define TAM_MAX_STRING 512
#define PI 3.14159265358979323846

typedef struct {
    float dados[TAM_MAX_PILHA];
    int topo;
} PilhaFloat;

typedef struct {
    char dados[TAM_MAX_PILHA][TAM_MAX_STRING];
    int prioridades[TAM_MAX_PILHA];
    int topo;
} PilhaString;

// Funções auxiliares

// Converte graus para radianos
float paraRadianos(float graus) {
    return graus * (PI / 180.0);
}

// Retorna a prioridade do operador (3=Alta, 1=Baixa)
int obterPrioridade(char *token) {
    if (strcmp(token, "^") == 0) return 3;
    if (strcmp(token, "*") == 0 || strcmp(token, "/") == 0 || strcmp(token, "%") == 0) return 2;
    if (strcmp(token, "+") == 0 || strcmp(token, "-") == 0) return 1;
    return 4; // Números e Funções têm prioridade máxima
}

void inicializarPilhaFloat(PilhaFloat *p) { p->topo = -1; }

void empilharFloat(PilhaFloat *p, float item) {
    if (p->topo < TAM_MAX_PILHA - 1) p->dados[++(p->topo)] = item;
}

float desempilharFloat(PilhaFloat *p) {
    if (p->topo >= 0) return p->dados[(p->topo)--];
    return 0.0;
}

void inicializarPilhaString(PilhaString *p) { p->topo = -1; }

void empilharString(PilhaString *p, char *str, int prioridade) {
    if (p->topo < TAM_MAX_PILHA - 1) {
        p->topo++;
        strcpy(p->dados[p->topo], str);
        p->prioridades[p->topo] = prioridade;
    }
}

char *desempilharString(PilhaString *p, int *prioridadeRetorno) {
    if (p->topo >= 0) {
        if (prioridadeRetorno) *prioridadeRetorno = p->prioridades[p->topo];
        return p->dados[(p->topo)--];
    }
    return NULL;
}

// Calcular valor da expressão

float getValorPosFixa (char *StrPosFixa) {
    PilhaFloat pilha;
    inicializarPilhaFloat(&pilha);
    
    char tempStr[TAM_MAX_STRING];
    if (!StrPosFixa) return 0.0;
    strcpy(tempStr, StrPosFixa); 

    char *token = strtok(tempStr, " \t");
    float op1, op2;

    while (token != NULL) {
        
        if (isdigit(token[0]) || (token[0] == '-' && isdigit(token[1])) || (token[0] == '.')) {
            empilharFloat(&pilha, atof(token));
        }
        else {
            
            if (strcmp(token, "+") == 0) {
                op2 = desempilharFloat(&pilha); op1 = desempilharFloat(&pilha); 
                empilharFloat(&pilha, op1 + op2);
            } else if (strcmp(token, "-") == 0) {
                op2 = desempilharFloat(&pilha); op1 = desempilharFloat(&pilha); 
                empilharFloat(&pilha, op1 - op2);
            } else if (strcmp(token, "*") == 0) {
                op2 = desempilharFloat(&pilha); op1 = desempilharFloat(&pilha); 
                empilharFloat(&pilha, op1 * op2);
            } else if (strcmp(token, "/") == 0) {
                op2 = desempilharFloat(&pilha); op1 = desempilharFloat(&pilha); 
                empilharFloat(&pilha, (op2 != 0) ? op1 / op2 : 0);
            } else if (strcmp(token, "^") == 0) {
                op2 = desempilharFloat(&pilha); op1 = desempilharFloat(&pilha); 
                empilharFloat(&pilha, pow(op1, op2));
            } else if (strcmp(token, "%") == 0) {
                op2 = desempilharFloat(&pilha); op1 = desempilharFloat(&pilha); 
                empilharFloat(&pilha, fmod(op1, op2));
            } 
            
            else if (strcmp(token, "raiz") == 0) empilharFloat(&pilha, sqrt(desempilharFloat(&pilha)));
            else if (strcmp(token, "sen") == 0) empilharFloat(&pilha, sin(paraRadianos(desempilharFloat(&pilha))));
            else if (strcmp(token, "cos") == 0) empilharFloat(&pilha, cos(paraRadianos(desempilharFloat(&pilha))));
            else if (strcmp(token, "tg") == 0) empilharFloat(&pilha, tan(paraRadianos(desempilharFloat(&pilha))));
            else if (strcmp(token, "log") == 0) empilharFloat(&pilha, log10(desempilharFloat(&pilha)));
        }
        token = strtok(NULL, " \t");
    }
    return desempilharFloat(&pilha);
}

//Converter de Pós-Fixa para infixa

char * getFormaInFixa (char *Str) {
    static char bufferResultado[TAM_MAX_STRING];
    PilhaString pilha;
    inicializarPilhaString(&pilha);

    char tempStr[TAM_MAX_STRING];
    char novoTermo[TAM_MAX_STRING];
    
    if (!Str) return NULL;
    strcpy(tempStr, Str);

    char *token = strtok(tempStr, " \t");
    char *strOp2, *strOp1; 
    int prio1, prio2, prioAtual;

    while (token != NULL) {
        
        if (isdigit(token[0]) || (token[0] == '-' && isdigit(token[1])) || (token[0] == '.')) {
            empilharString(&pilha, token, 4); 
        } 
        else {
            prioAtual = obterPrioridade(token);
            
            if (prioAtual <= 3) { 
                strOp2 = desempilharString(&pilha, &prio2);
                strOp1 = desempilharString(&pilha, &prio1); 
                
                char bufferOp1[TAM_MAX_STRING], bufferOp2[TAM_MAX_STRING];
                strcpy(bufferOp1, strOp1 ? strOp1 : "");
                strcpy(bufferOp2, strOp2 ? strOp2 : "");

                //colocar parênteses só quando precisa
                char finalOp1[TAM_MAX_STRING];
                if (prio1 < prioAtual) sprintf(finalOp1, "(%s)", bufferOp1);
                else strcpy(finalOp1, bufferOp1);

                char finalOp2[TAM_MAX_STRING];
                if (prio2 < prioAtual || (prio2 == prioAtual && (strcmp(token, "-") == 0 || strcmp(token, "/") == 0))) {
                     sprintf(finalOp2, "(%s)", bufferOp2);
                } else {
                    strcpy(finalOp2, bufferOp2);
                }

                sprintf(novoTermo, "%s%s%s", finalOp1, token, finalOp2);
                empilharString(&pilha, novoTermo, prioAtual);
            }
            // Se for sen, cos, log...
            else {
                strOp1 = desempilharString(&pilha, &prio1);
                char bufferOp1[TAM_MAX_STRING];
                strcpy(bufferOp1, strOp1 ? strOp1 : "");
                sprintf(novoTermo, "%s(%s)", token, bufferOp1);
                empilharString(&pilha, novoTermo, 4); 
            }
        }
        token = strtok(NULL, " \t");
    }

    char *final = desempilharString(&pilha, NULL);
    if (final) {
        strcpy(bufferResultado, final);
        return bufferResultado;
    }
    return NULL;
}

// Converter infixa para Pós-Fixa 
// Essa função foi declarada no main, Não está no .h, mas o PDF pede no texto.
// Como ela não está no expressao.h oficial, precisa declarar no main para funcionar.:)
char * getFormaPosFixa (char *StrInfixa) {
    static char posFixa[TAM_MAX_STRING];
    posFixa[0] = '\0';
    
    PilhaString pilha;
    inicializarPilhaString(&pilha);

    char tempStr[TAM_MAX_STRING];
    if (!StrInfixa) return NULL;
    
    
    int j = 0;
    for (int i = 0; StrInfixa[i] != '\0'; i++) {
        if (strchr("()+-*/^%", StrInfixa[i])) {
            tempStr[j++] = ' '; tempStr[j++] = StrInfixa[i]; tempStr[j++] = ' ';
        } else tempStr[j++] = StrInfixa[i];
    }
    tempStr[j] = '\0';

    char *token = strtok(tempStr, " \t");
    char *topo;
    
    while (token != NULL) {
        if (isdigit(token[0]) || (token[0] == '-' && isdigit(token[1])) || (token[0] == '.')) {
            strcat(posFixa, token); strcat(posFixa, " ");
        }
        else if (strcmp(token, "(") == 0) empilharString(&pilha, token, 0);
        else if (strcmp(token, ")") == 0) {
            while ((topo = desempilharString(&pilha, NULL)) && strcmp(topo, "(") != 0) {
                strcat(posFixa, topo); strcat(posFixa, " ");
            }
        }
        else {
            int prioAtual = obterPrioridade(token);
            while (pilha.topo >= 0) {
                char *strTopo = pilha.dados[pilha.topo];
                int prioTopo = pilha.prioridades[pilha.topo];
                if (strcmp(strTopo, "(") == 0) break;
                if (prioTopo >= prioAtual) {
                    strcat(posFixa, desempilharString(&pilha, NULL)); strcat(posFixa, " ");
                } else break;
            }
            empilharString(&pilha, token, prioAtual);
        }
        token = strtok(NULL, " \t");
    }
    while ((topo = desempilharString(&pilha, NULL)) != NULL) {
        strcat(posFixa, topo); strcat(posFixa, " ");
    }
    return posFixa;
}