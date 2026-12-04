#include <stdio.h>
#include <stdlib.h>
#ifndef Tponto_H
#define Tponto_H

struct _ponto {
    float x;
    float y;
};

typedef struct _ponto TPonto;

TPonto* Tponto_create(float x, float y){
    TPonto *novo = (TPonto*)malloc(sizeof(TPonto));
    if(novo!=NULL){
        novo->x = x;
        novo->y = y;   
    }
    return novo;
}

void Tponto_print(TPonto* ponto){
    if (ponto != NULL){
        printf("(%0.2f, %0.2f)\n", ponto->x, ponto->y);
    }
}

#endif