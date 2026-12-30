#include"Lexical.h"



int line = 1;
void print_header(const char *filename)
{
    printf("==============================================================\n");
    printf(CYAN BOLD "            LEXICAL ANALYZER FOR C LANGUAGE\n" RESET);
    printf("==============================================================\n");
    printf("Source file : %s\n", filename);
    printf("--------------------------------------------------------------\n");
    printf(BOLD "%-5s%-15s %s\n" RESET, "LINE", "LEXEME", "TOKEN TYPE");
    printf("--------------------------------------------------------------\n");
}




void print_footer(void)
{
    printf("--------------------------------------------------------------\n");
    printf(CYAN BOLD "                    ANALYSIS COMPLETE\n" RESET);
    printf("==============================================================\n");
}
const char *operators[] = {
    // Arithmetic & Assignment
    "+", "-", "*", "/", "%", "=", "+=", "-=", "*=", "/=", "%=",
    // Increment & Decrement
    "++", "--",
    // Relational
    "==", "!=", "<", ">", "<=", ">=",
    // Logical
    "&&", "||", "!",
    // Bitwise
    "&", "|", "^", "~", "<<", ">>", "&=", "|=", "^=", "<<=", ">>=",
    // Member access & Ternary
    ".", "->", "?", ":"
};
#include <string.h>

const char* operator_type(const char *str) {
    // Arithmetic & Assignment
    if (strcmp(str, "+") == 0)   return "Addition operator";
    if (strcmp(str, "-") == 0)   return "Subtraction operator";
    if (strcmp(str, "*") == 0)   return "Multiplication operator";
    if (strcmp(str, "/") == 0)   return "Division operator";
    if (strcmp(str, "%") == 0)   return "Modulus operator";
    if (strcmp(str, "=") == 0)   return "Assignment operator";
    if (strcmp(str, "+=") == 0)  return "Addition assignment operator";
    if (strcmp(str, "-=") == 0)  return "Subtraction assignment operator";
    if (strcmp(str, "*=") == 0)  return "Multiplication assignment operator";
    if (strcmp(str, "/=") == 0)  return "Division assignment operator";
    if (strcmp(str, "%=") == 0)  return "Modulus assignment operator";

    // Increment & Decrement
    if (strcmp(str, "++") == 0)  return "Increment operator";
    if (strcmp(str, "--") == 0)  return "Decrement operator";

    // Relational
    if (strcmp(str, "==") == 0)  return "Equal to operator";
    if (strcmp(str, "!=") == 0)  return "Not equal to operator";
    if (strcmp(str, "<") == 0)   return "Less than operator";
    if (strcmp(str, ">") == 0)   return "Greater than operator";
    if (strcmp(str, "<=") == 0)  return "Less than or equal to operator";
    if (strcmp(str, ">=") == 0)  return "Greater than or equal to operator";

    // Logical
    if (strcmp(str, "&&") == 0)  return "Logical AND operator";
    if (strcmp(str, "||") == 0)  return "Logical OR operator";
    if (strcmp(str, "!") == 0)   return "Logical NOT operator";

    // Bitwise
    if (strcmp(str, "&") == 0)   return "Bitwise AND operator";
    if (strcmp(str, "|") == 0)   return "Bitwise OR operator";
    if (strcmp(str, "^") == 0)   return "Bitwise XOR operator";
    if (strcmp(str, "~") == 0)   return "Bitwise NOT operator";
    if (strcmp(str, "<<") == 0)  return "Left shift operator";
    if (strcmp(str, ">>") == 0)  return "Right shift operator";
    if (strcmp(str, "&=") == 0)  return "Bitwise AND assignment operator";
    if (strcmp(str, "|=") == 0)  return "Bitwise OR assignment operator";
    if (strcmp(str, "^=") == 0)  return "Bitwise XOR assignment operator";
    if (strcmp(str, "<<=") == 0) return "Left shift assignment operator";
    if (strcmp(str, ">>=") == 0) return "Right shift assignment operator";

    // Member access & Ternary
    if (strcmp(str, ".") == 0)   return "Member access operator";
    if (strcmp(str, "->") == 0)  return "Structure pointer operator";
    if (strcmp(str, "?") == 0)   return "Ternary conditional operator";
    if (strcmp(str, ":") == 0)   return "Ternary colon operator";

    return "Unknown operator";
}


const char *reserved_keywords[] = {
    "auto", "break", "case", "char", "const", "continue", "default", "do",
    "double", "else", "enum", "extern", "float", "for", "goto", "if",
    "int", "long", "register", "return", "short", "signed", "sizeof", "static",
    "struct", "switch", "typedef", "union", "unsigned", "void", "volatile", "while"
};
const char *single_operators[] = {
    // Arithmetic & Assignment
    "+", "-", "*", "/", "%", "=",
    // Relational
    "<", ">",
    // Logical
    "!",
    // Bitwise
    "&", "|", "^", "~",
    // Member access & Ternary
    ".","?", ":"
};

// 2. All C punctuators / special symbols
const char *symbols[] = {
    "(", ")", "{", "}", "[", "]", ";", ",", "#"
};
const char* symbol_type(int ch) {
    switch (ch) {
        case '(': return "Left Parenthesis";
        case ')': return "Right Parenthesis";
        case '{': return "Left Brace";
        case '}': return "Right Brace";
        case '[': return "Left Bracket";
        case ']': return "Right Bracket";
        case ';': return "Semicolon";
        case ',': return "Comma";
        case '#': return "Preprocessor Directive"; // Or "Hash"
        default:  return "Unknown";
    }
}

const char *directives[] = {
    "include", "define", "undef", "if", "ifdef", "ifndef",
    "elif", "else", "endif", "error", "pragma", "line"
};

int is_directive(const char *s)
{
    for(int i = 0; i < sizeof(directives)/sizeof(directives[0]); i++)
        if(strcmp(directives[i], s) == 0)
            return 1;
    return 0;
}
void read_directive(FILE *fp)
{
    char firstname[8],restname[256];
    int ch,i=0,j=0;
    int start_line=line;
    while((ch=fgetc(fp))==' ' || ch=='\t'); //if any space in starting then ignoring
    
    while(isalpha(ch) && i < 9) 
    { 
         firstname[i++] = ch;
         ch = fgetc(fp); 
    }
    firstname[i] = '\0';
    int count_comment=0,x=0,in_string=0;
    while(ch==' ' || ch=='\t') ch = fgetc(fp);       // spaces before the restname ignore
    while(ch != EOF && ch != '\n' && ch != '\r')                      // rest of the line
    {
        if(ch=='"' || ch=='<' || ch=='>')
        in_string=!in_string;
       
        if(ch=='/' && in_string==0 )
        {
            ungetc(ch,fp);
            break;
        }

        if(ch == '\\')                                 // for multiline MACRO 
        {                                               
            int nx = fgetc(fp);                           
            if(nx == '\r') nx = fgetc(fp);                 
            if(nx == '\n') { line++; ch = fgetc(fp); continue; }
            ungetc(nx, fp);
        }
        restname[j++] = ch;
        ch = fgetc(fp);

    }
    if(ch == '\n') ungetc(ch, fp);    //line count will be distrub  // main() counts the line
    
    //space after restname deleting
    while(j > 0 && (restname[j-1]==' ' || restname[j-1]=='\t')) j--;   // trim end
    restname[j]='\0';
    
    
    printf("%-5d", start_line);
    if(!is_directive(firstname))
        printf(RED "#%-14s INVALID DIRECTIVE\n" RESET, firstname);
    else if(strcmp(firstname, "include") == 0)
    {
        if(j >= 2 && restname[0]=='<' && restname[j-1]=='>')
            printf(GREEN BOLD "#%-14s Directive, system header %s\n" RESET, firstname, restname);
        else if(j >= 2 && restname[0]=='"' && restname[j-1]=='"')
            printf(GREEN BOLD "#%-14s Directive, user header %s\n"RESET, firstname, restname);
        else
            printf("#%-14s INVALID include\n", firstname);
    }


    else
        printf(GREEN BOLD "#%-14s Preprocessor directive %s\n" RESET, firstname, restname);
}
int is_valid_char(const char *s)    // s includes both quotes
{
    int len = strlen(s);
    if(s[1] != '\\')                          // normal: 'a', '1', ' '
        return len == 3 && s[1] != '\'';

    if(s[2] == 'x')                           // hex: '\x41'
    {
        int j = 3;
        while(isxdigit((unsigned char)s[j])) j++;
        return j > 3 && j == len-1;
    }
    if(s[2] >= '0' && s[2] <= '7')            // octal: '\0', '\012'
    {
        int j = 2;
        while(j < 5 && s[j] >= '0' && s[j] <= '7') j++;
        return j == len-1;
    }
    return len == 4 && strchr("abfnrtv\\'\"?", s[2]) != NULL;  // '\n'
}
void read_literal(FILE *fp,int c) 
{
    int capacity=100;
    char *buffer=malloc(sizeof(char)*capacity);
    int i=0;
    buffer[i++]=c;

    int quote,closed=0,escaped=0;  //quote means " 0r ' 
    while((quote=fgetc(fp))!=EOF && quote!='\n' && quote!='\r') // window some move nextline
    {                                                           // \r\n
        
        buffer[i++]=quote;
        if(i>=(capacity-1))
        {
            capacity=capacity*2;
            char *tmp = realloc(buffer, capacity);
            if(tmp==NULL){ free(buffer); return; }
            buffer = tmp;
        }
        if(escaped)            // previous char was a backslash
            escaped = 0;       // so this one is ordinary
        else if(quote=='\\' )        // this is a backslash
            escaped = 1;           //"say \"hi\""
        else if(quote==c )        // this is the closing quote
        {
            closed = 1;
            break;
        }
       
    }
    if(quote=='\n' || quote=='\r') ungetc(quote,fp); //putting back so it will not affect line count
    buffer[i]='\0';
    printf("%-5d", line);
    if(closed==0)
    printf(RED "%-15s INVALID TOKEN (unterminated)\n" RESET, buffer);
    else if(quote == '"')
        printf("%-15s String literal\n", buffer);
    else
        printf("%-15s %s\n", buffer, is_valid_char(buffer) ? "Character constant" : "INVALID TOKEN");

    free(buffer);
    

}
int is_keyword(char* str)
{
    for(int i = 0; i < sizeof(reserved_keywords)/sizeof(reserved_keywords[0]); i++) //32
    {
        if(strcmp(reserved_keywords[i],str)==0)
        return 1;
    }
    return 0;
}
int is_symbol(int ch)
{

    for(int i = 0; i < 9; i++)
    {
        if(ch == symbols[i][0])
            return 1;
    }
    return 0;
}

int is_single_operator(int ch)
{
    for(int i=0;i<16;i++)
    {
        if(strchr(single_operators[i],ch)!=NULL)
        return 1;
    }
    return 0;
}

int is_operator(char * str)
{
    int len=sizeof(operators)/sizeof(operators[0]);// using this we can get total element 
    for(int i=0;i<len;i++)
    {
        if(strcmp(operators[i],str)==0)
        return 1;
    }
    return 0;
}
int is_constant_integral(char *s)
{
    if(s[0] == '\0')
        return 0;

    for(int i = 0; s[i] != '\0'; i++)
    {
        if(!isdigit((unsigned char)s[i]))
            return 0;
    }

    return 1;
}
int is_float_integral(const char *s)
{
    int dot = 0;
    int digit = 0;

    for(int i = 0; s[i] != '\0'; i++)
    {
       
        if(isdigit((unsigned char)s[i]))
            digit = 1;

        else if(s[i] == '.' && dot == 0) // means 20. is invalid
            dot = 1;

        else
            return 0;
    }

    return dot && digit;
}
int is_identifier(const char *s)
{
    if(!isalpha((unsigned char)s[0]) && s[0] != '_')
        return 0;

    for(int i = 1; s[i] != '\0'; i++)
    {
        if(!isalnum((unsigned char)s[i]) && s[i] != '_')
            return 0;
    }

    return 1;
}
void classify_lexeme(char *str)
{
    printf("%-5d", line); //printing line 
    //printf("%-15s", str);  //then token

    if(is_keyword(str))
    printf(BLUE "%-15s KEYWORD\n" RESET, str);
    else if(is_constant_integral(str))
    printf(YELLOW "%-15s CONSTANT\n" RESET, str);
    else if(is_identifier(str))
    printf(CYAN "%-15s IDENTIFIER\n" RESET, str);
    else if(is_float_integral(str))
    printf(YELLOW "%-15s FLOAT value\n" RESET, str);
    else
    printf(RED "%-15s INVALID TOKEN\n" RESET, str);
}
status do_analysis(char *argv)
{
    FILE *fp=fopen(argv,"r");
    if(fp==NULL)
    {
        printf("ERROR in file opening");
        return FAILURE;
    }
    int c;
    int capacity=16;
    char *str=malloc(sizeof(char)*capacity);// making enough memory for characters
    int i=0;
    while((c=fgetc(fp))!=EOF)
    {
        
        if(isalnum(c) || c=='_' || (c=='.' && i>0 && isdigit((unsigned char)str[0]))){
           
        str[i]=c;
        i++;
            if(i>=capacity)
            {
                capacity=capacity*2;
                char *new=realloc(str,sizeof(char)*capacity);
                if(new==NULL)
                {
                    free(str);
                    printf("\nMemory allocation failed");
                    return FAILURE;
                }
                str=new;
            }
       // str=realloc(str,i+1); // i can do this also but why to realloc every time so
        }                      //better do above code for safe side
        else{
            if(i>=1)
            {
                str[i]='\0';
                classify_lexeme(str);
                i=0;
            }
            if(c=='\n') line++;

            if(c=='#')
                read_directive(fp);
            else if(is_symbol(c))
            {
                
                printf("%-5d" GREEN "%-15c Symbol: %s\n" RESET, line, c, symbol_type(c));
            }
            else if(c=='.') // here float is also managed
            {
                int next = fgetc(fp);
                if(isdigit(next))
                    str[i++] = '.';      // start of a float like .5 // which missed in starting
                else{
                     printf("%-5d", line);
                     printf("%-15c %s\n", c, "Single DOT Operator");
                }
                   
                ungetc(next, fp); //may be digit or alphabet put back lexeme will handle
            }
            else if(is_single_operator(c))
            {
                int next = fgetc(fp);
                
                if(c=='/' && next=='/')          // single line comment
                {
                    while((c=fgetc(fp))!=EOF && c!='\n');
                    if(c=='\n') ungetc(c,fp);
                }
                else if(c=='/' && next=='*')     // multiline  comment
                {
                    int prev = 0;
                    while((c=fgetc(fp))!=EOF && !(prev=='*' && c=='/'))
                    {
                        if(c=='\n') line++; // may be multiline possible
                        prev = c;
                    }
                        
                    if(c==EOF){
                         printf("%-5d", line);
                         printf(RED"ERROR: unterminated comment\n"RED);
                    }
                       
                }
                else                             // operator checking
                {
                    char op[4] = {c, next, '\0', '\0'}; //this is maximal munch approach

                    if(is_operator(op))          // 2 characters matched, try 3
                    {
                        int third = fgetc(fp);
                        op[2] = third;
                        if(!is_operator(op))
                        {
                            op[2] = '\0';
                            ungetc(third, fp);
                        }
                    }
                    else                         // only 1 character
                    {
                        op[1] = '\0';
                        ungetc(next, fp);
                    }
                    //printf("%-5d", line);
                    printf("%-5d" MAGENTA "%-15s Operator: %s\n" RESET, line, op, operator_type(op));
                }
            }else if(c=='\'' || c=='"') // cheking constant and string literals
            {
                read_literal(fp, c);
            }
            else if(c!=' '&& c!='\n' && c!='\t' && c!='\r'){
                printf("%-5d", line);
                printf("%-15c %s\n", c, "INVALID TOKEN");
            }

            
        }
        
    }
    if(c==-1){
        printf("%-5d", line);
        printf("%-15s %s\n", "-1", "EOF");
    }
    if(i>0) // any left character
    {
        str[i]='\0';
        classify_lexeme(str);  
    }
    free(str);
    fclose(fp);
    
    return SUCCESS;
}
/*Read character

IF character is alphanumeric or underscore:
    Store character in array
    Increment index

ELSE:
    IF array is not empty:
        Add null character
        Print lexeme
        Reset index

    IF character is an operator or special symbol:
        Print character

After EOF:
    Print any remaining lexeme*/