#include <cs50.h>
#include <stdio.h>

int main(void)
{
    // prompt cashier for change owed
    int change;
    // never allow 0 or less as a prompt
    do
    {
        change = get_int("Change owed: ");
    }
    while (change <= 0);

    int coins = 0;

    while (change != 0)
    {
        // subtract quarter and add coin
        if (change - 25 >= 0)
        {
            change = change - 25;
            coins++;
        }
        // subtract dime and add coin
        else if (change - 10 >= 0)
        {
            change = change - 10;
            coins++;
        }
        // subtract nickel and add coin
        else if (change - 5 >= 0)
        {
            change = change - 5;
            coins++;
        }
        // subtract penny and add coin
        else
        {
            change = change - 1;
            coins++;
        }
    }

    // show result
    if (change == 0)
    {
        printf("%i\n", coins);
    }
}
