#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <assert.h>

typedef enum {
    NIL, PAIR, ATOM
} expr_type;

typedef struct expr expr;

struct expr {
    expr_type type;

    union {
        const char *symbol;
        struct {
            expr *left;
            expr *right;
        } pair;
    };
};

expr *make_atom(const char *name) {
    expr *atom = malloc(sizeof(expr));
    
    atom->type = ATOM;
    atom->symbol = name;
    
    return atom;
}

expr *make_pair(expr *left,expr *right) {
    expr *pair= malloc(sizeof(expr));

    pair->type = PAIR;
    pair->pair.left = left;
    pair->pair.right = right;

    return pair;
}

expr *make_end() {
    expr *nil = malloc(sizeof(expr));

    nil->type = NIL;

    return nil;
}

expr *make_lat(expr *first,...) {
    va_list arg;
    
    expr *lat = malloc(sizeof(expr));
    
    va_start(arg,first);

    va_end(arg);

    return lat;
}

expr *cdr(expr *lat) {
    return lat->pair.right;
}

expr *car(expr *lat) {
    return lat->pair.left;
}

void print_lat(expr *lat,int depth) {
    assert(car(lat)->type == ATOM);
    printf("(%s ",car(lat)->symbol);
    
    depth += 1; 
    
    if ((cdr(lat))->type == NIL) {
        for (int i=0;i<depth;i++) {
            printf(")");
        }    
    }
    
    else print_lat(cdr(lat),depth);
}

int main() {
    expr *a = make_atom("apple");
    
    expr *lat = make_pair(make_atom("apple"),
                            make_pair(make_atom("tuna"),
                                make_pair(make_atom("ham"),
                                    make_pair(make_atom("sandwich"),
                                        make_end()))));

    /* (apple (tuna (ham (sandwich)))) */

    /*(apple tuna ham sandwich) = (apple (tuna (ham (sandwich))))
                                     1     1     1      1      */
   
    print_lat(lat,0);
    printf("\n");

    //printf("atom: %s\n",a->symbol);
}
