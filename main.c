#include <stdarg.h>
#include <stdio.h>

// %[flags][width][.precision][length]conversion

void print(int n, ...){
    va_list args;
    va_start(args, n);
    (void)n;
    int a = va_arg(args, int);
    int b = va_arg(args, int);

    va_end(args);

    printf("%.3d, %d\n", a, b);

}

int main(){
    
    print(2, 1, 2);
}


