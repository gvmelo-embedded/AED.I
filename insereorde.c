#include <stdio.h>
#include <stdlib.h>

typedef struct TipoElem {
    int chave;
    struct TipoElem *prox;
} TipoElem;

TipoElem *cabeca=NULL; //Ponteiro do primeiro elemento 
TipoElem *outro=NULL; //Ponteiro de outro elemento 
TipoElem *ultimo=NULL; //Ponteiro do último elemento
TipoElem *Anterior=NULL; //Ponteiro do elemento anterior

TipoElem *BuscaMenorQue(TipoElem* inicio, TipoElem* novo){
    TipoElem* maior;
    if(inicio==NULL){
        return NULL;
    }
    maior=inicio->prox;
    if(inicio->chave>novo->chave){
        return NULL;
    }
    if(maior!=NULL){
        if(maior->chave>novo->chave){
            return inicio;
        }
        return BuscaMenorQue(inicio->prox,novo);
    }
    return inicio;
}

TipoElem *InsereOrd(TipoElem *inicio, TipoElem* novo){
    if(inicio==NULL){
        inicio=novo;
        return novo;
    }
    else{
        TipoElem* Anterior= BuscaMenorQue(inicio,novo);
        if(Anterior==NULL){
            novo->prox=inicio;
            inicio=novo;
            return inicio;
        }
        if(Anterior->chave>novo->chave){
            novo->prox=Anterior->prox;
            Anterior->prox=novo;
            return inicio;
        }
        Anterior->prox=inicio;
        return inicio;
    }
}