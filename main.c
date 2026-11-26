#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "livros.h"
#include "usuarios.h"

/*
 * Utilizacao de LLM (ChatGPT):
 * Utilizada como apoio na implementacao dos menus
 * e testes realizados durante a execução.
 */

int livroDisponivel(ListBook *list, int code)
{
    ListBook *aux = list;

    while (aux != NULL)
    {
        if (aux->info.code == code)
        {
            if (aux->info.status == 1)
            {
                printf("Livro ja esta emprestado!\n");
                return 0;
            }

            return 1;
        }

        aux = aux->next;
    }

    printf("Livro nao encontrado!\n");
    return 0;
}

int main()
{
    ListBook *books;
    ListUser *users;

    initListBook(&books);
    initListUser(&users);

    int opcao, opcaoCadastro, opcaoConsulta;
    int opcaoConsultaLivro, opcaoConsultaUsuario;
    int opcaoAtualizacao, opcaoExclusao, opcaoEstatistica;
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
               "7 - Estatisticas\n"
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
                        break;
                    }

                    switch (opcaoCadastro)
                    {
                        case 1:
                        {
                            Book book;

                            printf("Titulo do livro: ");
                            if (scanf(" %99[^\n]", book.title) != 1)
                                break;

                            printf("Autor do livro: ");
                            if (scanf(" %99[^\n]", book.author) != 1)
                                break;

                            printf("Ano de publicacao: ");
                            if (scanf("%d", &book.year) != 1)
                                break;

                            printf("Codigo do livro: ");
                            if (scanf("%d", &book.code) != 1)
                                break;

                            book.status = 0;
                            book.emp = 0;
                            strcpy(book.email, "");

                            insertBook(&books, book);
                            break;
                        }

                        case 2:
                        {
                            User user;

                            printf("Nome do usuario: ");
                            if (scanf(" %99[^\n]", user.name) != 1)
                                break;

                            printf("Email do usuario: ");
                            if (scanf("%99s", user.email) != 1)
                                break;

                            user.emp = 0;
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
                           "1 - Livros\n"
                           "2 - Usuarios\n"
                           "3 - Emprestimos\n"
                           "0 - Voltar\n"
                           "Escolha uma opcao: ");

                    if (scanf("%d", &opcaoConsulta) != 1)
                    {
                        printf("Entrada invalida!\n");
                        break;
                    }

                    switch (opcaoConsulta)
                    {
                        // Consulta de livros
                        case 1:
                        {
                            do
                            {
                                printf("\n========== CONSULTA DE LIVROS ==========\n"
                                       "1 - Consultar por codigo\n"
                                       "2 - Consultar por autor\n"
                                       "0 - Voltar\n"
                                       "Escolha uma opcao: ");

                                if (scanf("%d", &opcaoConsultaLivro) != 1)
                                {
                                    printf("Entrada invalida!\n");
                                    break;
                                }

                                switch (opcaoConsultaLivro)
                                {
                                    case 1:
                                        printf("Codigo do livro: ");

                                        if (scanf("%d", &code) != 1)
                                            break;

                                        consultBook(books, code);
                                        break;

                                    case 2:
                                        printf("Autor do livro: ");

                                        if (scanf(" %99[^\n]", author) != 1)
                                            break;

                                        consultBookAuthor(books, author);
                                        break;

                                    case 0:
                                        printf("Voltando...\n");
                                        break;

                                    default:
                                        printf("Opcao invalida!\n");
                                        break;
                                }

                            } while (opcaoConsultaLivro != 0);

                            break;
                        }

                        // Consulta de usuarios
                        case 2:
                        {
                            do
                            {
                                printf("\n========== CONSULTA DE USUARIOS ==========\n"
                                       "1 - Consultar por email\n"
                                       "2 - Consultar por nome\n"
                                       "0 - Voltar\n"
                                       "Escolha uma opcao: ");

                                if (scanf("%d", &opcaoConsultaUsuario) != 1)
                                {
                                    printf("Entrada invalida!\n");
                                    break;
                                }

                                switch (opcaoConsultaUsuario)
                                {
                                    case 1:
                                        printf("Email do usuario: ");

                                        if (scanf("%99s", email) != 1)
                                            break;

                                        consultUserEmail(users, email);
                                        break;

                                    case 2:
                                        printf("Nome do usuario: ");

                                        if (scanf(" %99[^\n]", name) != 1)
                                            break;

                                        consultUserName(users, name);
                                        break;

                                    case 0:
                                        printf("Voltando...\n");
                                        break;

                                    default:
                                        printf("Opcao invalida!\n");
                                        break;
                                }

                            } while (opcaoConsultaUsuario != 0);

                            break;
                        }

                        // Consulta de emprestimos
                        case 3:
                        {
                            printf("Email do usuario: ");

                            if (scanf("%99s", email) != 1)
                                break;

                            consultLoans(books, email);
                            break;
                        }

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
                        break;
                    }

                    switch (opcaoAtualizacao)
                    {
                        case 1:
                            printf("Codigo do livro: ");

                            if (scanf("%d", &code) != 1)
                                break;

                            updateBook(books, code);
                            break;

                        case 2:
                            printf("Email do usuario: ");

                            if (scanf("%99s", email) != 1)
                                break;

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
                        break;
                    }

                    switch (opcaoExclusao)
                    {
                        case 1:
                            printf("Codigo do livro: ");

                            if (scanf("%d", &code) != 1)
                                break;

                            removeBook(&books, code);
                            break;

                        case 2:
                            printf("Email do usuario: ");

                            if (scanf("%99s", email) != 1)
                                break;

                            // Verifica se existem emprestimos ativos
                            if (hasLoans(books, email) == 1)
                            {
                                printf("Esse usuario tem pendencias. "
                                       "Nao pode ser excluido.\n");
                            }
                            else
                            {
                                removeUser(&users, email);
                            }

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

                if (scanf("%d", &code) != 1)
                    break;

                // Solicita o email somente se o livro
                // existir e estiver disponivel
                if (livroDisponivel(books, code) == 1)
                {
                    printf("Email do usuario: ");

                    if (scanf("%99s", email) != 1)
                        break;

                    loanBook(books, users, code, email);
                }

                break;
            }

            // ========== DEVOLUCAO ==========
            case 6:
            {
                printf("\n========== DEVOLUCAO ==========\n");

                printf("Codigo do livro: ");

                if (scanf("%d", &code) != 1)
                    break;

                returnBook(books, users, code);
                break;
            }

            // ========== ESTATISTICAS ==========
            case 7:
            {
                do
                {
                    printf("\n========== ESTATISTICAS ==========\n"
                           "1 - Livro mais emprestado\n"
                           "2 - Usuario com mais emprestimos ativos\n"
                           "0 - Voltar\n"
                           "Escolha uma opcao: ");

                    if (scanf("%d", &opcaoEstatistica) != 1)
                    {
                        printf("Entrada invalida!\n");
                        break;
                    }

                    switch (opcaoEstatistica)
                    {
                        case 1:
                            mostBorrowedBook(books);
                            break;

                        case 2:
                            mostActiveUser(users);
                            break;

                        case 0:
                            printf("Voltando ao menu principal...\n");
                            break;

                        default:
                            printf("Opcao invalida!\n");
                            break;
                    }

                } while (opcaoEstatistica != 0);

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