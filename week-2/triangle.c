#include <cs50.h>
#include <stdio.h>

int isTriangle(float a, float b, float c);

int main(void) {
    float side1 = get_float("Side 1 : ");
    float side2 = get_float("Side 2 : ");
    float side3 = get_float("Side 3 : ");

    isTriangle(side1, side2, side3);
}

int isTriangle(float a, float b, float c) {
    if (a + b > c) {
        printf("is a triangle!\n");
    } else if (b + c > a) {
        printf("is a triangle!\n");
    } else if (c + a > b) {
        printf("is a triangle!\n");
    } else {
        printf("that is not a triangle!\n");
    }
}
