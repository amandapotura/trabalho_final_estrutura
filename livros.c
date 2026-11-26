#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "livros.h"
#include "usuarios.h"

void initListBook(ListBook **list) // apenas nulifica o ponteiro para iniciar a lista
{
    *list = NULL;
}

void insertBook(ListBook **list, Book book) // vai inserir começar a juntar um nó no outro
{
    ListBook *newBook;
    newBook = (ListBook *)malloc(sizeof(ListBook));

    if (newBook == NULL)
    {
        printf("Erro ao alocar memoria!\n");
        return;
    }

    newBook->info = book;
    newBook->next = NULL;

    if (*list==NULL) //confere se a lista esta vazia
    {
        *list=newBook;
        return;
    }

    if (book.code < (*list)->info.code) //confere se o novo codigo é menor que o primeiro da lista
    {
        newBook->next= *list;
        *list=newBook; 
        return;
    }

    if (book.code == (*list)->info.code) //confere se o primeiro codigo da lista é igual
    {
        printf("ERROR. O código já está cadastrado.\n");
        free(newBook);
        return;
    }

    ListBook *aux = *list;

    while(aux->next!=NULL && aux->next->info.code < book.code) //insere na posição certa
    {
        aux=aux->next;
    }

    if (aux->next != NULL && aux->next->info.code == book.code) //confere se os outros codigos são iguais aos já inseridos
    {
        printf("ERROR. O código já está cadastrado.\n");
        free(newBook);
        return;
    }
    
    newBook->next=aux->next;
    aux->next=newBook;
    
}

void consultBook(ListBook *list, int code)
{
    ListBook *aux = list;

    while(aux != NULL)
    {
        if (aux->info.code == code)
        {
            printf("Título: %s\n", aux->info.title);
            printf("Código: %d\n", aux->info.code);
            printf("Autor: %s\n", aux->info.author);
            printf("Ano de publicação: %d\n", aux->info.year);
            printf("Status: %d\n", aux->info.status);
            return;
        }
        aux=aux->next;
    }
    printf("Livro nao encontrado!\n");
}

void consultBookAuthor(ListBook *list, char author[])
{
    ListBook *aux = list;
    int encontrou = 0;

    while(aux != NULL)
    {
        if (strcmp(aux->info.author, author)==0)
        {
            printf("Título: %s\n", aux->info.title);
            printf("Código: %d\n", aux->info.code);
            printf("Autor: %s\n", aux->info.author);
            printf("Ano de publicação: %d\n", aux->info.year);
            printf("Status: %d\n", aux->info.status);
            encontrou ++;
        }
        aux=aux->next;
    }
    if(encontrou==0)
    printf("Livro nao encontrado!\n");
}

void updateBook(ListBook *list, int code)
{
    ListBook *aux = list;
    int opcao;

    while(aux!=NULL)
    {
        if(aux->info.code == code)
        {
            printf("1 - Alterar titulo\n");
            printf("2 - Alterar autor\n");
            printf("3 - Alterar ano\n");
            scanf("%d", &opcao);      
            
            if (opcao == 1)
            {
                printf("Digite o titulo atualizado: \n");
                scanf(" %99[^\n]", aux->info.title);
            }   

            if (opcao == 2)
            {
                printf("Digite o autor atualizado: \n");
                scanf(" %99[^\n]", aux->info.author);        
            }

            if (opcao == 3)
            {
                printf("Digite o ano atualizado: \n");
                scanf("%d", &aux->info.year);
            }

            if (opcao < 1 || opcao > 3)
            {
                printf("Opcao invalida!\n");
            }
        
            return;
        }

        aux=aux->next;
    }
    printf("Livro não encontrado.");
}

void removeBook(ListBook **list, int code)
{
    if (*list==NULL)
    {
        printf("Lista vazia!\n");
        return;
    }

    ListBook *aux = *list;
    ListBook *ant = NULL;

    
    if(aux->info.code == code) //remove o primeiro livro da lista
    {
        if(aux->info.status == 1)
        {
            printf("Nao é possivel excluir um livro emprestado.\n");
            return;
        }
        *list = aux->next;
        free(aux);
        printf("Livro excluido com sucesso!\n");
        return;
    }

    while (aux != NULL && aux->info.code != code)
    {
        ant = aux;
        aux = aux->next;
    }

    if (aux == NULL)
    {
        printf("Livro nao encontrado!\n");
        return;
    }
    
    if(aux->info.status == 1)
    {
        printf("Nao é possivel excluir um livro emprestado.\n");
        return;
    }

    ant->next=aux->next;
    free(aux);
    printf("Livro excluido com sucesso!\n");

}

//EMPRÉSTIMO 
void loanBook(ListBook *books, ListUser *users, int code, char email[])
{
    ListBook *auxBook = books;
    ListUser *auxUser = users;

    while(auxBook != NULL)
    {
        if(auxBook->info.code == code)
        {
            if(auxBook->info.status == 1)
            {
                printf("Livro ja esta emprestado!\n");
                return;
            }

            while(auxUser != NULL)
            {
                if(strcmp(auxUser->info.email, email)==0)
                {
                    auxBook->info.status = 1;
                    strcpy(auxBook->info.email, email);
                    auxBook->info.emp++; // Total de emprestimos do livro
                    auxUser->info.emp++; //Emprestimos ativos do usuario

                    printf("Sucesso! Livro %s emprestado para %s\n", auxBook->info.title, auxUser->info.email);
                    return;
                }
                auxUser=auxUser->next;
            }
            printf("Usuario nao cadastrado.\n");
            return;
        }

        auxBook=auxBook->next;
        
    }
    printf("Livro nao encontrado.\n");
}

int hasLoans(ListBook *list, char email[])
{
    ListBook *aux=list;

    while(aux != NULL)
    {
        if(aux->info.status==1 && strcmp(aux->info.email,email)==0)
        {
            return 1;
        }
        aux=aux->next;
    }
    return 0;
}

void returnBook(ListBook *list, ListUser *user, int code)
{
    ListBook *auxBook = list;
    ListUser *auxUser = user;

    while(auxBook!=NULL)
    {
        if(auxBook->info.code==code)
        {
            if(auxBook->info.status==0)
            {
                printf("Este livro nao esta emprestado.\n");
                return;
            }
            if(auxBook->info.status==1)
            {
                while(auxUser != NULL){
                    if(strcmp(auxBook->info.email,auxUser->info.email)==0)
                    {
                        auxUser->info.emp--; // Reduz os emprestimos ativos
                        break; 
                    }
                    auxUser = auxUser->next;
                }
                auxBook->info.status=0;
                strcpy(auxBook->info.email,"");
                printf("Livro devolvido com sucesso.\n");
                return;
            }
        }

        auxBook=auxBook->next;
    }
    printf("Livro nao encontrado!\n");
}

void consultLoans(ListBook *list, char email[])
{
    ListBook *aux = list;
    int encontrou = 0;

    while(aux != NULL)
    {
        if(aux->info.status==1 && strcmp(aux->info.email,email)==0)
        {
            printf("Titulo: %s\nCodigo:%d\n", aux->info.title, aux->info.code);
            encontrou++;
        }
        aux=aux->next;
    }
    if(encontrou==0)
    {
        printf("Nenhum emprestimo encontrado para este usuario!\n");
    }
}

void freeListBook(ListBook **list)
{
    ListBook *aux = *list;
    ListBook *prox;

    while(aux!=NULL)
    {
        prox=aux->next;
        free(aux);
        aux=prox;
    }
    *list=NULL;
}

void mostBorrowedBook(ListBook *list)
{
    ListBook *aux = list;
    ListBook *maior = list;

    if(aux == NULL)
    {
        printf("Nenhum livro cadastrado!\n");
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

    if(maior->info.emp == 0)
    {
        printf("Nenhum livro foi emprestado.\n");
        return;
    }

    printf("Livro mais emprestado: %s\n"
            "Quantidade de emprestimos: %d\n", 
            maior->info.title, maior->info.emp);
}
