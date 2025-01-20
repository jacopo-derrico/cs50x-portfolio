#include <cs50.h>
#include <stdio.h>

void print_blocks(int blocks);
void print_space(int space);

int main(void)
{
    // prompt for height
    int height;
    // never allow 0 or less as a prompt
    do
    {
        height = get_int("Height: ");
    }
    while (height <= 0);
    // initialize i
    int i = 1;

    // print rows
    do
    {
        print_space(height - i);
        print_blocks(i);
        printf("  ");
        print_blocks(i);
        printf("\n");
        i++;
    }
    while (i <= height);
}

// function to print blocks '#'
void print_blocks(int blocks)
{
    for (int col = 0; col < blocks; col++)
    {
        printf("#");
    }
}

// function to create empty spaces ' '
void print_space(int space)
{
    for (int col = 0; col < space; col++)
    {
        printf(" ");
    }
}
