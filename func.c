#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum {
    VAR,
    FUN,
    CALL
} Expr_Type;

typedef struct Expr Expr;

struct Expr {
    Expr_Type type;
    union {
        const char *name;
        struct {
            const char *arg;
            Expr *body;
        } fun;
        struct {
            Expr *car;
            Expr *cdr;
        } call;
    };
};

Expr *make_var(const char *stuff) {
    Expr *var = malloc(sizeof(Expr));
    
    var->type = VAR;
    var->name = stuff;

    return var;
}

Expr *make_fun(const char *arg, Expr *body) {
    Expr *fun = malloc(sizeof(Expr));

    fun->type = FUN;
    fun->fun.arg = arg;
    fun->fun.body = body;

    return fun;
}

Expr *make_call(Expr *car, Expr *cdr) {
    Expr *call = malloc(sizeof(Expr));

    call->type = CALL;
    call->call.car = car;
    call->call.cdr = cdr;

    return call;
}


void print_expr(Expr* expr) {
    switch (expr->type) {
        case VAR:  printf("%s", expr->name);
                   break;
        case FUN:  printf("(lambda %s ", expr->fun.arg);
                   print_expr(expr->fun.body);
                       printf(")");
                   break;
        case CALL: printf("(");
                   print_expr(expr->call.car);
                       printf(" ");
                   print_expr(expr->call.cdr);
                       printf(")");
                   break;
        default:   printf("cant print this expression!\n");
    }
}

Expr *replace(const char *og, Expr *body, Expr *var) {
    
    switch(body->type) {
        case VAR: 
            if (strcmp(body->name, og) == 0) {
                return var;
            }
            else return body;
            break;
        case FUN:
            //((lambda x (lambda y y)) z)
            return make_fun(body->fun.arg, replace(og, body->fun.body, var));
        case CALL:
            //-> 
            return make_call(replace(og, body->call.car, var), replace(og, body->call.cdr, var));
    }
}

Expr *eval2(Expr* fun, Expr* var) {
    Expr *ans = replace(fun->fun.arg, fun->fun.body, var);
    return ans;
}

Expr *eval1(Expr *expr) {
    
    switch (expr->type) {
        case VAR:
        case FUN:  return expr;
                   break;
        case CALL: 
            Expr *lhs = eval1(expr->call.car);
            /*printf("bonjour, je suis lhs et je est ");
            print_expr(lhs);
            printf("\n");*/
            //((lambda x x) y) -> y
            if (lhs == expr->call.car) {
                //((lambda x (+ x 2)) ((lambda z (+ z 2)) y)) -> ((lambda x (+ x 2)) (+ y 2)) -> (+ (+ y 2) 2)
                //((lambda x ((lambda y (+ y 2)) x)) z) -> (+ z 2)
                Expr *rhs = eval1(expr->call.cdr);
                /*printf("bonjour, je suis rhs et je est ");
                print_expr(rhs);
                printf("\n");*/
                if (rhs == expr->call.cdr) {
                    Expr *solved = eval2(lhs, rhs);
                    /*printf("bonjour, je suis solved et je est ");
                    print_expr(solved);
                    printf("\n");*/
                    return solved;
                }
                else return make_call(lhs, rhs);
            }
            else return make_call(lhs, expr->call.cdr);
            break;
        default: printf("cant evaluate this expression\n");
    }

}

int main() {
    Expr *square = make_fun("x", make_fun("y", make_var("x*y"))); 
    
    //((lambda a ((lambda c c) b)) x)
    //((lambda x x) y)
    Expr *expr2 = make_call(make_fun("a", make_call(make_fun("c", make_var("c")), make_var("b"))), make_var("x"));
    
    Expr *expr = make_call(make_fun("x", make_var("x")), make_var("y"));
    Expr *expr1 = eval1(expr2);
    
    print_expr(expr);
    printf("\n");
    print_expr(expr2);
    printf(":\n");
    print_expr(expr1);
    printf("\n");
    while(expr1 != eval1(expr1)) {
        
        expr1 = eval1(expr1);
        print_expr(expr1);
    }

    Expr *apply = make_call(square, make_var("y"));
    
    //print_expr(square);
    
    //LESS GOOOOOOOOOOOOO!!!!!!!!!!!
}
