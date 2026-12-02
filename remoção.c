#include <stdio.h>
#include <stdlib.h>

typedef struct TipoElem {
    int chave;
    struct TipoElem *prox;
} TipoElem;

TipoElem *cabeca=NULL; //Ponteiro do primeiro elemento 
TipoElem *outro=NULL; //Ponteiro de outro elemento 
TipoElem *ultimo=NULL; //Ponteiro do último elemento


/*Remoção de Fila e Pilha são iguais, pois removemos o topo. 
Mas na Pilha, removemos o ultimo elemento adicionado
Na Fila, removemos o primeiro elemento adicionado*/

//remoção para filas e pilhas
TipoElem* RemoveTopo(TipoElem* Topo){
    TipoElem* aux;
    if(Topo==NULL){
        return Topo;
    }
    if(Topo->prox==NULL){
        free(Topo);
        return NULL;
    }
    aux=Topo;
    Topo=Topo->prox;
    free(aux);
    return Topo;
}

//Função auxiliar para remoção de elemento na lista encadeada
TipoElem* BuscaAnterior(TipoElem* atual, int dado){
    if(atual==NULL){
        return NULL;
    }
    if (atual->chave==dado){
        return atual;
    }
    if(atual->prox==NULL){
        return NULL;
    }
    if(atual->prox->chave==dado){
        return atual;
    }
    return BuscaAnterior(atual->prox,dado)
}


//Função para remoção de elemento na lista encadeada 
TipoEle *RemoveDaLista(TipoElem* Topo, int dado){
    TipoElem* anterior;
    TipoElem* aux;
    if(Topo==NULL){
        return Topo;
    }
    anterior=BuscaAnterior(Topo,dado)
    if(anterior==Topo && Topo->chave==dado){
        return RemoveTopo(Topo);
    }
    if(anterior==NULL){
        return Topo;
    }
    aux=anterior->prox;
    anterior->prox=aux->prox;
    free(aux);
    return Topo;
}