
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "livros.h"
#include "usuarios.h"

int main()
{
    ListBook *books;
    ListUser *users;

    initListBook(&books);
    initListUser(&users);

    int opcao, opcaoCadastro, opcaoConsulta;
    int opcaoAtualizacao, opcaoExclusao;
    int code;

    char email[100];
    char name[100];
    char author[100];

    do
    {
        printf("\n========== SISTEMA BIBLIOTECA ==========\n"
               "1 - Cadastro\n"
               "2 - Consulta\n"
               "3 - Atualizacao\n"
               "4 - Exclusao\n"
               "5 - Emprestimo\n"
               "6 - Devolucao\n"
               "0 - Sair\n"
               "Escolha uma opcao: ");

        if (scanf("%d", &opcao) != 1)
        {
            printf("Entrada invalida!\n");
            break;
        }

        switch (opcao)
        {
            // ========== CADASTRO ==========
            case 1:
            {
                do
                {
                    printf("\n========== CADASTRO ==========\n"
                           "1 - Cadastrar livro\n"
                           "2 - Cadastrar usuario\n"
                           "0 - Voltar\n"
                           "Escolha uma opcao: ");

                    if (scanf("%d", &opcaoCadastro) != 1)
                    {
                        printf("Entrada invalida!\n");
                        opcaoCadastro = 0;
                        break;
                    }

                    switch (opcaoCadastro)
                    {
                        case 1:
                        {
                            Book book;

                            printf("Titulo do livro: ");
                            scanf(" %99[^\n]", book.title);

                            printf("Autor do livro: ");
                            scanf(" %99[^\n]", book.author);

                            printf("Ano de publicacao: ");
                            scanf("%d", &book.year);

                            printf("Codigo do livro: ");
                            scanf("%d", &book.code);

                            book.status = 0;
                            strcpy(book.email, "");

                            insertBook(&books, book);
                            ListBook *aux = books;

printf("\n===== ORDEM DOS LIVROS =====\n");

while (aux != NULL)
{
    printf("Codigo: %d | Titulo: %s\n",
           aux->info.code, aux->info.title);

    aux = aux->next;
}
                            break;
                        }

                        case 2:
                        {
                            User user;

                            printf("Nome do usuario: ");
                            scanf(" %99[^\n]", user.name);

                            printf("Email do usuario: ");
                            scanf("%99s", user.email);

                            insertUser(&users, user);
                            break;
                        }

                        case 0:
                            printf("Voltando ao menu principal...\n");
                            break;

                        default:
                            printf("Opcao invalida!\n");
                            break;
                    }

                } while (opcaoCadastro != 0);

                break;
            }

            // ========== CONSULTA ==========
            case 2:
            {
                do
                {
                    printf("\n========== CONSULTAS ==========\n"
                           "1 - Consultar livro por codigo\n"
                           "2 - Consultar livros por autor\n"
                           "3 - Consultar usuario por email\n"
                           "4 - Consultar usuarios por nome\n"
                           "5 - Consultar emprestimos por email\n"
                           "0 - Voltar\n"
                           "Escolha uma opcao: ");

                    if (scanf("%d", &opcaoConsulta) != 1)
                    {
                        printf("Entrada invalida!\n");
                        opcaoConsulta = 0;
                        break;
                    }

                    switch (opcaoConsulta)
                    {
                        case 1:
                            printf("Codigo do livro: ");
                            scanf("%d", &code);

                            consultBook(books, code);
                            break;

                        case 2:
                            printf("Autor do livro: ");
                            scanf(" %99[^\n]", author);

                            consultBookAuthor(books, author);
                            break;

                        case 3:
                            printf("Email do usuario: ");
                            scanf("%99s", email);

                            consultUserEmail(users, email);
                            break;

                        case 4:
                            printf("Nome do usuario: ");
                            scanf(" %99[^\n]", name);

                            consultUserName(users, name);
                            break;

                        case 5:
                            printf("Email do usuario: ");
                            scanf("%99s", email);

                            consultLoans(books, email);
                            break;

                        case 0:
                            printf("Voltando ao menu principal...\n");
                            break;

                        default:
                            printf("Opcao invalida!\n");
                            break;
                    }

                } while (opcaoConsulta != 0);

                break;
            }

            // ========== ATUALIZACAO ==========
            case 3:
            {
                do
                {
                    printf("\n========== ATUALIZACAO ==========\n"
                           "1 - Atualizar livro\n"
                           "2 - Atualizar usuario\n"
                           "0 - Voltar\n"
                           "Escolha uma opcao: ");

                    if (scanf("%d", &opcaoAtualizacao) != 1)
                    {
                        printf("Entrada invalida!\n");
                        opcaoAtualizacao = 0;
                        break;
                    }

                    switch (opcaoAtualizacao)
                    {
                        case 1:
                            printf("Codigo do livro: ");
                            scanf("%d", &code);

                            updateBook(books, code);
                            break;

                        case 2:
                            printf("Email do usuario: ");
                            scanf("%99s", email);

                            updateUser(users, email);
                            break;

                        case 0:
                            printf("Voltando ao menu principal...\n");
                            break;

                        default:
                            printf("Opcao invalida!\n");
                            break;
                    }

                } while (opcaoAtualizacao != 0);

                break;
            }

            // ========== EXCLUSAO ==========
            case 4:
            {
                do
                {
                    printf("\n========== EXCLUSAO ==========\n"
                           "1 - Excluir livro\n"
                           "2 - Excluir usuario\n"
                           "0 - Voltar\n"
                           "Escolha uma opcao: ");

                    if (scanf("%d", &opcaoExclusao) != 1)
                    {
                        printf("Entrada invalida!\n");
                        opcaoExclusao = 0;
                        break;
                    }

                    switch (opcaoExclusao)
                    {
                        case 1:
                            printf("Codigo do livro: ");
                            scanf("%d", &code);

                            removeBook(&books, code);
                            break;

                        case 2:
                            printf("Email do usuario: ");
                            scanf("%99s", email);

                            removeUser(&users, email);
                            break;

                        case 0:
                            printf("Voltando ao menu principal...\n");
                            break;

                        default:
                            printf("Opcao invalida!\n");
                            break;
                    }

                } while (opcaoExclusao != 0);

                break;
            }

            // ========== EMPRESTIMO ==========
            case 5:
            {
                printf("\n========== EMPRESTIMO ==========\n");

                printf("Codigo do livro: ");
                scanf("%d", &code);

                printf("Email do usuario: ");
                scanf("%99s", email);

                loanBook(books, users, code, email);
                break;
            }

            // ========== DEVOLUCAO ==========
            case 6:
            {
                printf("\n========== DEVOLUCAO ==========\n");

                printf("Codigo do livro: ");
                scanf("%d", &code);

                returnBook(books, code);
                break;
            }

            // ========== SAIR ==========
            case 0:
                printf("\nEncerrando o sistema...\n");
                break;

            default:
                printf("Opcao invalida!\n");
                break;
        }

    } while (opcao != 0);

    freeListBook(&books);
    freeListUser(&users);

    printf("Memoria liberada. Programa encerrado!\n");

    return 0;
}
