#include "tponto.h"

typedef struct {
    double x;
    double y;
} Tponto;

int main(){
    Tponto* novo = Tponto_create(2.5, 3.5);
    Tponto_print(novo);
    return 0;
}