#ifndef LIVROS_H
#define LIVROS_H
#include "usuarios.h"

struct book
{
    char title[100];
    char author[100];
    int year;
    int code;
    int status; // 0 está disponível e 1 está emprestado
    char email[100];
    int emp; //qnt de emprestimos realizado
};
typedef struct book Book;

struct listBook
{
    Book info;
    struct listBook *next;
};
typedef struct listBook ListBook;

void initListBook(ListBook **);
void insertBook(ListBook **, Book);
void consultBook(ListBook *, int);
void consultBookAuthor(ListBook *, char []);
void updateBook(ListBook *, int);
void removeBook(ListBook **, int);
int hasLoans(ListBook *, char []);
void loanBook(ListBook *, ListUser *, int, char []);
void returnBook(ListBook *, ListUser*, int);
void consultLoans(ListBook *, char []);
void freeListBook(ListBook **);
void mostBorrowedBook(ListBook *);

#endif