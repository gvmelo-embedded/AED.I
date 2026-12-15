#include <stdio.h>
#include <stdlib.h>

typedef struct elemento{
    int chave;
    struct elemento* ant;
    struct elemento* prox;
} TipoElem;

//criacao da funcao buscaanterior
//Lista Circular
TipoElem* BuscaAnterior(TipoElem* atual, TipoElem* ultimo, int NovaChave){
    if(atual==NULL){ //caso da lista ser vazia
        return NULL;
    }
    if(atual==ultimo){ //caso de um unico elemento, logo o anterior aponta pra ele mesmo
        return ultimo;
    }
    if(NovaChave<atul->chave){ //caso da nova chave ser menor que o primeiro elemento
        return ultimo;
    }
    if(NovaChave<atual->prox->chave){ //caso da nova chave ser menor que o anterior ponto proximo 
        return atual;
    }
    return BuscaAnterior(atual->prox,ultimo,NovaChave);

}

//Funcao insere para listas circulares, utilizando passagem por referencia
void Insere(TipoElem** Primeiro, TipoElem** Ultimo,TipoElem* Novo){
    TipoElem* Anterior; //ponteiro local
    Anterior=BuscaAnterior(*Primeiro,*Ultimo,Novo->chave);
    if(Anterior==NULL){
        Novo->prox=Novo;
        *Primeiro=Novo;
        *Ultimo=Novo;
    }
    if(Anterior!=NULL){
        if(Anterior==*Ultimo){
            if(Novo->chave<Anterior->chave){ //inserindo no comeco da lista
                Novo->prox=*Primeiro;
                (*Ultimo)->prox=Novo;
                *Primeiro=Novo;
            }
            if(Novo->chave>Anterior->chave){ //inserindo no fim da lista
                Novo->prox=*Primeiro;
                (*Ultimo)->prox=Novo;
                *Ultimo=Novo;
            }
        }
        if(Anterior!=*Ultimo){ //inserindo no meio da lista
            Novo->prox=Anterior->prox;
            Anterior->prox=Novo; 
        }
    }
}

void Remove(TipoElem** Primeiro, TipoElem** Ultimo, int ChaveDeBusca){
    TipoElem* Anterior;
    TipoElem* Eliminado;
    Anterior=BuscaAnterior(*Primeiro,*Ultimo,ChaveDeBusca);
    if(Anterior!=NULL){
        if(Anterior==*Ultimo){
            if(ChaveDeBusca == (*Primeiro)->chave){
                if(*Ultimo==*Primeiro){
                    free(Anterior);
                    *Ultimo=NULL;
                    *Primeiro=NULL;
                }
                else if(*Ultimo!=*Primeiro){
                    (*Ultimo)->prox=(*Primeiro)->prox;
                    free(*Primeiro);
                    *Primeiro=(*Ultimo)->prox;
                }
            }
        }
        if(Anterior!=*Ultimo){
            if(Anterior->prox!=NULL && Anterior->prox->chave == ChaveDeBusca){
                if(Anterior->prox==*Ultimo){
                    *Ultimo=Anterior;
                    Eliminado=Anterior->prox;
                    Anterior->prox=Eliminado->prox;
                    free(Eliminado);
                }
                else if(Anterior->prox!=*Ultimo){
                    Eliminado=Anterior->prox;
                    Anterior->prox=Eliminado->prox;
                    free(Eliminado);
                }
            }
            
        }
    }
}
