#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "lexer.h"

const char *token_names[] = {
    "ID",
    "PROGRAM","VAR","INTEGER","REAL","BEGIN","END",
    "IF","THEN","ELSE","WHILE","DO",
    "NUM_INT","NUM_REAL",
    "OP_EQ","OP_GE","OP_MUL","OP_NE","OP_LE","OP_DIV","OP_GT","OP_AD","OP_ASS","OP_LT","OP_MIN",
    "SMB_OBC","SMB_COM","SMB_CBC","SMB_SEM","SMB_OPA","SMB_CPA","DOT",
    "UNKNOWN","EOF"
};

Sym *symbol_table[HASH_SIZE];

unsigned hash(const char *s) {
    unsigned h=0;
    while(*s){ h=(h*31)+(unsigned char)tolower(*s); s++; }
    return h%HASH_SIZE;
}

Sym* sym_lookup(const char *nome) {
    unsigned h = hash(nome);
    for(Sym *p=symbol_table[h]; p; p=p->next)
        if(strcasecmp(p->nome,nome)==0) return p;
    return NULL;
}

void sym_insert(const char *nome, const char *lexema) {
    if(sym_lookup(nome)) return;
    unsigned h = hash(nome);
    Sym *n = malloc(sizeof(Sym));
    n->nome=strdup(nome); n->lexema=strdup(lexema);
    n->next=symbol_table[h]; symbol_table[h]=n;
}

int is_keyword(const char *s, TokenType *out){
    if(strcasecmp(s,"program")==0){*out=TOK_PROGRAM; return 1;}
    if(strcasecmp(s,"var")==0){*out=TOK_VAR; return 1;}
    if(strcasecmp(s,"integer")==0){*out=TOK_INTEGER; return 1;}
    if(strcasecmp(s,"real")==0){*out=TOK_REAL; return 1;}
    if(strcasecmp(s,"begin")==0){*out=TOK_BEGIN; return 1;}
    if(strcasecmp(s,"end")==0){*out=TOK_END; return 1;}
    if(strcasecmp(s,"if")==0){*out=TOK_IF; return 1;}
    if(strcasecmp(s,"then")==0){*out=TOK_THEN; return 1;}
    if(strcasecmp(s,"else")==0){*out=TOK_ELSE; return 1;}
    if(strcasecmp(s,"while")==0){*out=TOK_WHILE; return 1;}
    if(strcasecmp(s,"do")==0){*out=TOK_DO; return 1;}
    return 0;
}

int c, linha=1, coluna=0;
FILE *infile;

int next_char(){ c=fgetc(infile); if(c=='\n'){linha++; coluna=0;} else if(c!=EOF) coluna++; return c; }
void unget_char(){ if(c==EOF) return; ungetc(c,infile); if(c!='\n') coluna--; else linha--; }

Token get_token() {
    Token tk; tk.type=TOK_EOF; tk.lexema[0]='\0'; tk.linha=linha; tk.coluna=coluna+1;
    while(isspace(c)) next_char();
    tk.linha=linha; tk.coluna=coluna+1;
    if(isalpha(c)){
        int i=0; while((isalpha(c)||isdigit(c))&&i<MAX_LEXEMA-1){ tk.lexema[i++]=tolower(c); next_char(); }
        tk.lexema[i]='\0'; unget_char();
        TokenType kw; if(is_keyword(tk.lexema,&kw)){ tk.type=kw; } else { tk.type=TOK_ID; sym_insert(tk.lexema,tk.lexema);}
        next_char(); return tk;
    }
    if(isdigit(c)){
        char buf[MAX_LEXEMA]; int i=0;
        while(isdigit(c)&&i<MAX_LEXEMA-1){ buf[i++]=c; next_char(); }
        if(c=='.'){ buf[i++]=c; next_char(); while(isdigit(c)&&i<MAX_LEXEMA-1){buf[i++]=c; next_char();} }
        if(c=='E'||c=='e'){ buf[i++]=c; next_char(); if(c=='+'||c=='-'){buf[i++]=c; next_char();} while(isdigit(c)&&i<MAX_LEXEMA-1){buf[i++]=c; next_char();}}
        buf[i]='\0'; strncpy(tk.lexema,buf,MAX_LEXEMA); tk.type=(strchr(buf,'.')||strchr(buf,'E')||strchr(buf,'e'))?TOK_NUM_REAL:TOK_NUM_INT;
        unget_char(); next_char(); return tk;
    }
    switch(c){
        case ':': next_char(); if(c=='='){strcpy(tk.lexema,":="); tk.type=OP_ASS; next_char();} else {strcpy(tk.lexema,":"); tk.type=TOK_UNKNOWN;} return tk;
        case '<': next_char(); if(c=='>'){strcpy(tk.lexema,"<>"); tk.type=OP_NE; next_char();} else if(c=='='){strcpy(tk.lexema,"<="); tk.type=OP_LE; next_char();} else{unget_char(); strcpy(tk.lexema,"<"); tk.type=OP_LT; next_char();} return tk;
        case '>': next_char(); if(c=='='){strcpy(tk.lexema,">="); tk.type=OP_GE; next_char();} else{unget_char(); strcpy(tk.lexema,">"); tk.type=OP_GT; next_char();} return tk;
        case '=': strcpy(tk.lexema,"="); tk.type=OP_EQ; next_char(); return tk;
        case '+': strcpy(tk.lexema,"+"); tk.type=OP_AD; next_char(); return tk;
        case '-': strcpy(tk.lexema,"-"); tk.type=OP_MIN; next_char(); return tk;
        case '*': strcpy(tk.lexema,"*"); tk.type=OP_MUL; next_char(); return tk;
        case '/': strcpy(tk.lexema,"/"); tk.type=OP_DIV; next_char(); return tk;
        case '{': strcpy(tk.lexema,"{"); tk.type=SMB_OBC; next_char(); return tk;
        case '}': strcpy(tk.lexema,"}"); tk.type=SMB_CBC; next_char(); return tk;
        case ',': strcpy(tk.lexema,","); tk.type=SMB_COM; next_char(); return tk;
        case ';': strcpy(tk.lexema,";"); tk.type=SMB_SEM; next_char(); return tk;
        case '(': strcpy(tk.lexema,"("); tk.type=SMB_OPA; next_char(); return tk;
        case ')': strcpy(tk.lexema,")"); tk.type=SMB_CPA; next_char(); return tk;
        case '.': strcpy(tk.lexema,"."); tk.type=TOK_DOT; next_char(); return tk;
        case EOF: tk.type=TOK_EOF; return tk;
        default: snprintf(tk.lexema,MAX_LEXEMA,"CHAR_UNKNOWN(%c)",(char)c); tk.type=TOK_UNKNOWN; next_char(); return tk;
    }
}

void print_token(FILE *out, Token t){ fprintf(out,"<%s,%s> (linha %d, coluna %d)\n", token_names[t.type], t.lexema, t.linha, t.coluna); }

void print_symbol_table(FILE *out){
    fprintf(out,"\n--- TABELA DE SIMBOLOS ---\n");
    for(int i=0;i<HASH_SIZE;i++)
        for(Sym *p=symbol_table[i];p;p=p->next) fprintf(out,"<%s,%s>\n",p->nome,p->lexema);
}

int main(int argc,char **argv){
    if(argc<2){fprintf(stderr,"Uso: %s arquivo_entrada\n",argv[0]); return 1;}
    infile=fopen(argv[1],"r"); if(!infile){perror("Erro ao abrir arquivo"); return 1;}
    next_char();
    FILE *out=stdout;
    while(1){ Token t=get_token(); if(t.type==TOK_EOF) break;
        if(t.type==TOK_UNKNOWN){fprintf(stderr,"Erro lexico: %s (linha %d, coluna %d)\n",t.lexema,t.linha,t.coluna);
        fprintf(out,"<%s,%s> (linha %d, coluna %d)\n","ERR",t.lexema,t.linha,t.coluna); continue;}
        print_token(out,t);
    }
    print_symbol_table(out);
    fclose(infile);
    return 0;
}
