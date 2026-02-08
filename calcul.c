#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>


//Node struct for the tree
typedef struct node{
    int isNum;
    float value;
    char operation;
    struct node *leftExpr;
    struct node *rightExpr;
}node;


//Function headers
float computenode(node* p);
void addnode(node *p, char *inputExpr, int inputExprSize);
void freememory(node *p);



//Functions
int main(int argc, char *argv){
    //Getting the input expression
    char expr[100];
    printf("Expression: ");
    scanf("%s", expr);
    int exprSize = strlen(expr);
    
    //Build tree
    node *header = (node*)malloc(sizeof(node));
    if (header == NULL){
        printf("Memory allocation failed");
        exit(1);
    }
    addnode(header, expr, exprSize);

    //Resolve tree
    float result = computenode(header);

    //Display result
    printf("%s = %f\n\n", expr, result);

    //Free memory
    freememory(header);
    return 0;
}



float computenode(node* p){
    //Computes the value of the expression
    //If number, value = number
    if (p->isNum){
        return p->value;
    }
    //If not, compute the value with the expressions
    float a = computenode(p->leftExpr);
    float b = computenode(p->rightExpr);
    switch (p->operation){
        case '+':
            return  (a+b);
        case '-':
            return (a-b);
        case '*':
            return (a*b);
        case '/':
            if (abs(b)<0.0000001){
                printf("Error: Division by 0");
                exit(1);
            } else {
                return (a/b);
            }
        case '^':
            return pow(a,b);
        }
}

//Creates the tree
void addnode(node *p, char *inputExpr, int inputExprSize){
    //Removing outer parenthesis
    char *expr = inputExpr;
    int exprSize = inputExprSize;
    while (expr[0] == '(' && expr[exprSize-1] == ')'){
        expr++;
        exprSize -= 2;
    }
    //Checking if number or still expression
    int isNum=1;
    for (int i=1; i<exprSize; i++){
        if (!(isdigit(expr[i]) || expr[i] == '.')){
            isNum = 0;
            break;
        }
    }

    //If number, add next node as a number node
    if (isNum){
        p->isNum = 1;
        p->value = strtod(expr, NULL);
        return;
    }

    //Or add as an expression node
    //Find the operation to be performed last 
    char nextOp;
    int nextOpIndex = -1;
    int i = exprSize - 1;
    char *ops = "+-*/^";
    int opsi = 0;
    int parCounter = 0;
    while (nextOpIndex == -1){
        if (expr[i] == ')'){
            parCounter++;
        } else if (expr[i] == '('){
            parCounter--;
        } else if ((!parCounter) && expr[i] == ops[opsi]){
            nextOp = expr[i];
            nextOpIndex = i;
        }
        i--;
        if (i == 0){
            i = exprSize - 1;
            opsi++;
            parCounter = 0;
        }
    }

    //Add the operation node with the expressions to be performed before
    p->isNum = 0;
    p->operation = nextOp;
    p->leftExpr = (node*)malloc(sizeof(node));
    if (p == NULL){
        printf("Memory allocation failed");
        exit(1);
    }
    addnode(p->leftExpr, expr, nextOpIndex);
    p->rightExpr = (node*)malloc(sizeof(node));
    if (p == NULL){
        printf("Memory allocation failed");
        exit(1);
    }
    addnode(p->rightExpr, expr+nextOpIndex+1,exprSize-nextOpIndex-1);
}

//Erase the tree from memory
void freememory(node *p){
    if (p->isNum){
        free(p);
        return;
    }
    freememory(p->leftExpr);
    freememory(p->rightExpr);
    free(p);
    return;
}
