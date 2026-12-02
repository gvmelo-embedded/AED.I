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

TipoElem *BuscaAnteriorMenor(TipoElem* inicio, TipoElem* novo){
    TipoElem* maior;
    if(inicio==NULL){
        return NULL;
    }
    maior=inicio->prox;
    if(inicio->chave>=novo->chave){
        return inicio;
    }
    if(maior!=NULL){
        if(maior->chave>novo->chave){
            return inicio;
        }
        return BuscaAnteriorMenor(inicio->prox,novo);
    }
    return inicio;
}

TipoElem *InsereOrd(TipoElem *inicio, TipoElem* novo){
        TipoElem* Anterior= BuscaAnteriorMenor(inicio,novo);
        if(Anterior==NULL){
            return novo;
        }
        if (Anterior == Primeiro && Primeiro->chave >= Novo->chave){
            novo->prox=inicio;
            return novo;
        }
        novo->prox=Anterior->prox;
        Anterior->prox=novo;
        return inicio;
    }
