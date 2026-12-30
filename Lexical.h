#ifndef LEXICAL_H
#define LEXICAL_H
#define RESET   "\x1b[0m"
#define BOLD    "\x1b[1m"
#define RED     "\x1b[31m"
#define GREEN   "\x1b[32m"
#define YELLOW  "\x1b[33m"
#define BLUE    "\x1b[34m"
#define MAGENTA "\x1b[35m"
#define CYAN    "\x1b[36m"

#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<limits.h>
#include<ctype.h>
// #define SUCCESS 1
// #define FAILURE 0
typedef enum{
    FAILURE,
    SUCCESS
}status;

void print_header(const char *filename);
void print_footer(void);
status do_analysis(char *argv);
void classify_lexeme(char *str);
void read_literal(FILE *fp,int c);
void read_directive(FILE *fp);


#endif