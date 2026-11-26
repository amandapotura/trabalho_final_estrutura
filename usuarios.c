#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "usuarios.h"

void initListUser(ListUser **list)
{
    *list = NULL;
}

void insertUser(ListUser **list, User user)
{
    ListUser *newUser;
    newUser = (ListUser *)malloc(sizeof(ListUser));
    
    ListUser *aux = *list;

    if(newUser==NULL)
    {
        printf("Erro ao alocar memoria!\n");
        return;
    }

    newUser->info=user;
    newUser->next=NULL;

    while (aux!=NULL)
    {
        if (strcmp(aux->info.email, user.email)==0)
       {
            printf("Email ja cadastrado.\n");
            free(newUser);
            return;
        }
        
        aux=aux->next;
    }

    newUser->next = *list;
    *list = newUser;
}

void consultUserEmail(ListUser *list, char email[])
{
    ListUser *aux = list;

    while(aux != NULL)
    {
        if (strcmp(aux->info.email, email)==0)
        {
            printf("Nome: %s\n", aux->info.name);
            printf("Email: %s\n", aux->info.email);
            return;
        }
        aux=aux->next;
    }
    printf("Usuario nao cadastrado!\n");
}

void consultUserName(ListUser *list, char name[])
{
    ListUser *aux = list;
    int encontrou = 0;

    while(aux != NULL)
    {
        if (strcmp(aux->info.name, name)==0)
        {
            printf("Nome: %s\n", aux->info.name);
            printf("Email: %s\n", aux->info.email);
            encontrou ++;
        }
        aux=aux->next;
    }
    if(encontrou==0)
    printf("Usuario nao cadastrado!\n");
}

void updateUser(ListUser *list, char email[])
{
    ListUser *aux = list;

    while(aux!=NULL)
    {
        if(strcmp(aux->info.email,email)==0)
        {
            printf("Digite o nome atualizado: \n");
            scanf(" %99[^\n]", aux->info.name);
            return;
        }      
        
        aux=aux->next;
    }
    printf("Usuario nao encontrado");
}

void removeUser(ListUser **list, char email[]) 
{ 
    if (*list==NULL)
    {
        printf("Lista vazia!\n");
        return;
    }

    ListUser *aux = *list;
    ListUser *ant = NULL;
    
    if(strcmp(aux->info.email, email)==0) //remove o primeiro usuario da lista
    {
        *list = aux->next;
        free(aux);
        printf("Usuario excluido com sucesso!\n");
        return;
    }

    while (aux != NULL && strcmp(aux->info.email, email)!=0)
    {
        ant = aux;
        aux = aux->next;
    }

    if (aux == NULL)
    {
        printf("Usuario nao encontrado!\n");
        return;
    }
    
    ant->next=aux->next;
    free(aux);
    printf("Usuario excluido com sucesso!\n");
}

void freeListUser(ListUser **list)
{
    ListUser *aux = *list, *prox;

    while(aux!=NULL)
    {
        prox=aux->next;
        free(aux);
        aux=prox;
    }
    *list=NULL;
}

void mostActiveUser(ListUser *list)
{
    ListUser *aux = list;
    ListUser *maior = list;

    if(aux == NULL)
    {
        printf("A lista está vazia.\n");
        return;
    }

    while(aux != NULL)
    {
        if(aux->info.emp > maior->info.emp)
        {
            maior = aux;
        } 
        aux = aux->next;
    }

    if (maior->info.emp == 0)
    {
        printf("Nenhum emprestimo ativo.\n");
        return;
    }

    printf("Nome do usuario: %s\n"
            "Quantidade de emprestimos: %d\n", 
            maior->info.name, maior->info.emp);
}