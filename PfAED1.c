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


// Lista Duplamente Encadeada
TipoElem* BuscaVizinho(TipoElem* Atual, int ChaveBusca){
    if(Atual==NULL){
        return NULL;
    }
    if(Atual->prox==NULL){
        return Atual;
    }
    if(ChaveBusca<=Atual->chave){
        return Atual;
    }
    return BuscaVizinho(Atual->prox,ChaveBusca);
}

TipoElem* Insere(TipoElem *Primeiro, TipoElem* Novo){
    TipoElem* Vizinho;
    Vizinho=BuscaVizinho(Primeiro,Novo->chave);
    if(Vizinho==NULL){
        Novo->prox=NULL;
        Novo->ant=NULL;
        return Novo;
    }
    if(Novo->chave<=Vizinho->chave){
        Novo->prox=Vizinho;
        if(Vizinho->ant!=NULL){
            Novo->ant=Vizinho->ant;
            Vizinho->ant->prox=Novo;
            Vizinho->ant=Novo;
            return Primeiro;
        }
        if(Vizinho->ant==NULL){
            Vizinho->ant=Novo;
            return Novo;
        }
    }
    if(Novo->chave>Vizinho->chave){
        Novo->ant=Vizinho;
        Novo->prox=Vizinho->prox;
        Vizinho->prox=Novo;
        return Primeiro;
    }
    return Primeiro;
}

TipoElem* Remove(TipoElem* Primeiro,int ChaveBuscada){
    TipoElem* Vizinho;
    TipoElem* Eliminado;
    Vizinho=BuscaVizinho(Primeiro,ChaveBuscada);
    if(Vizinho==NULL){ //lista vazia, ninguem eliminado
        return Primeiro;
    }

    if (Vizinho->chave != ChaveBuscada) {
        return Primeiro;
    }

    if(Vizinho==Primeiro/*Vizinho->ant==NULL*/){ //primeiro sera eliminado
        if(Vizinho->chave==ChaveBuscada){ //o elemento e o vizinho
            Eliminado=Vizinho;
            Primeiro=Vizinho->prox;
            Primeiro->ant=NULL;
            if (Primeiro != NULL) { // Só ajusta o 'ant' se sobrou algum elemento na lista
                Primeiro->ant = NULL;
        }
            free(Eliminado);
            return Primeiro;
        }
    }
    else if(Vizinho->prox==NULL){//o elemento e o ultimo
        Eliminado=Vizinho;
        Vizinho->ant->prox=NULL;
        free(Eliminado);
        return Primeiro;
    }
    else{ //removendo o elemento no meio da lista  
        Eliminado=Vizinho;
        Vizinho->ant->prox=Vizinho->prox;
        Vizinho->prox->ant=Vizinho->ant;
        free(Eliminado);
        return Primeiro;
    }
}

//passei com 10 na prova final