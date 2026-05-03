// Prueba del traductor
#include <stdio.h>

int main() {
    int x = 10;
    int y = 20;
    int suma;
    
    if (x > y) {
        printf("x es mayor");
    } else {
        suma = x + y;
        printf("La suma es: %d", suma);
    }
    
    for (int i = 0; i < 5; i++) {
        printf("i = %d", i);
    }
    
    return 0;
}