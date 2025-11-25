#include "expressao.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <ctype.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif
#define DEG_TO_RAD(x) ((x) * M_PI / 180.0)

#define MAX_STACK 512

// ---------- Pilha de float ----------
typedef struct {
    float data[MAX_STACK];
    int top;
} FloatStack;

static void initFloatStack(FloatStack *s) { s->top = -1; }
static void pushFloat(FloatStack *s, float v) { if (s->top < MAX_STACK-1) s->data[++(s->top)] = v; }
static float popFloat(FloatStack *s) { return (s->top>=0)? s->data[(s->top)--] : 0.0f; }

// ---------- Pilha de Expressao ----------
typedef struct {
    char texto[512];
    int prioridade;
} ExprNode;

typedef struct {
    ExprNode data[MAX_STACK];
    int top;
} ExprStack;

static void initExprStack(ExprStack *s) { s->top = -1; }
static void pushExpr(ExprStack *s, ExprNode n) { if (s->top<MAX_STACK-1) s->data[++(s->top)] = n; }
static ExprNode popExpr(ExprStack *s) { ExprNode vazio={"",0}; return (s->top>=0)? s->data[(s->top)--] : vazio; }

// ---------- Utilitarios ----------
static int ehNumero(char *token) {
    return isdigit(token[0]) || (token[0]=='-' && isdigit(token[1])) || (token[0]=='.');
}

static int prioridade(char op) {
    switch(op){
        case '+': case '-': return 1;
        case '*': case '/': case '%': return 2;
        case '^': return 3;
        default: return 0;
    }
}

// ---------- Avaliacao de pos-fixa ----------
float getValorPosFixa(char *StrPosFixa) {
    if(!StrPosFixa) return 0.0;
    FloatStack pilha; initFloatStack(&pilha);
    char copia[512]; strncpy(copia,StrPosFixa,511); copia[511]='\0';
    char *token = strtok(copia," ");
    
    while(token) {
        if(ehNumero(token)) {
            pushFloat(&pilha,strtof(token,NULL));
        } else if(strcmp(token,"sen")==0 || strcmp(token,"cos")==0 || strcmp(token,"tg")==0 ||
                  strcmp(token,"log")==0 || strcmp(token,"raiz")==0) {
            float v = popFloat(&pilha), r=0;
            if(strcmp(token,"sen")==0) r=sin(DEG_TO_RAD(v));
            else if(strcmp(token,"cos")==0) r=cos(DEG_TO_RAD(v));
            else if(strcmp(token,"tg")==0) r=tan(DEG_TO_RAD(v));
            else if(strcmp(token,"log")==0) r=log10(v);
            else if(strcmp(token,"raiz")==0) r=sqrt(v);
            pushFloat(&pilha,r);
        } else {
            float b=popFloat(&pilha), a=popFloat(&pilha), r=0;
            switch(token[0]){
                case '+': r=a+b; break;
                case '-': r=a-b; break;
                case '*': r=a*b; break;
                case '/': r=a/b; break;
                case '%': r=fmod(a,b); break;
                case '^': r=pow(a,b); break;
            }
            pushFloat(&pilha,r);
        }
        token=strtok(NULL," ");
    }
    return popFloat(&pilha);
}

// ---------- Conversao para infixa ----------
char *getFormaInFixa(char *Str) {
    if(!Str) return NULL;
    ExprStack pilha; initExprStack(&pilha);
    char copia[512]; strncpy(copia,Str,511); copia[511]='\0';
    char *token=strtok(copia," ");
    
    while(token) {
        if(ehNumero(token)) {
            ExprNode n; strcpy(n.texto,token); n.prioridade=10; pushExpr(&pilha,n);
        } else if(strcmp(token,"sen")==0 || strcmp(token,"cos")==0 || strcmp(token,"tg")==0 ||
                  strcmp(token,"log")==0 || strcmp(token,"raiz")==0) {
            ExprNode a = popExpr(&pilha), n;
            snprintf(n.texto,512,"%s(%s)",token,a.texto);
            n.prioridade=10; pushExpr(&pilha,n);
        } else {
            ExprNode b=popExpr(&pilha), a=popExpr(&pilha), n;
            int pOp=prioridade(token[0]);
            char esq[256], dir[256];
            if(a.prioridade<pOp) snprintf(esq,256,"(%s)",a.texto); else strcpy(esq,a.texto);
            if(b.prioridade<pOp || (b.prioridade==pOp && (token[0]=='-'||token[0]=='/'||token[0]=='^')))
                snprintf(dir,256,"(%s)",b.texto);
            else strcpy(dir,b.texto);
            snprintf(n.texto,512,"%s%s%s",esq,token,dir);
            n.prioridade=pOp; pushExpr(&pilha,n);
        }
        token=strtok(NULL," ");
    }

    ExprNode res=popExpr(&pilha);
    char *saida = (char*) malloc(sizeof(char)*512);
    if(saida) strcpy(saida,res.texto);
    return saida;
}
