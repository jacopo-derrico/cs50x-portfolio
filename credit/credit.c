#include <cs50.h>
#include <stdio.h>

int main(void)
{
    // get card number
    long cardNumber = get_long("Number: ");

    // check sum:
    // duplicate number
    long firstStep = cardNumber;
    int checkSum;
    long divider = 10;

    // divide by 10 and again get the remain of 10 with % -> until finished
    for(int i = 0; i < 8; i++)
    {
        int checkNumber = (firstStep / divider) % 10;

    // double number
    // check if it has 1 or 2 char
        if((checkNumber * 2) > 10)
        {
            // sum to firstStum
            checkSum = checkSum + (checkNumber * 2 % 10) + checkNumber * 2 /10;

        } else
        {
            // sum to firstStum
            checkSum = checkSum + checkNumber * 2;
        }
        divider = divider * 100;
        // printf("%i %i", checkNumber, firstSum);
        // printf("\n");
    };

    // reset divider
    divider = 1;

    // divide original number and get the remain with % then divide by 10 -> until finished
    for(int i = 0; i < 8; i++)
    {
        // sum to checkSum
        checkSum = checkSum + (firstStep / divider) % 10;

        divider = divider * 100;
        // printf("%i", checkSum);
        // printf("\n");
    };

    // divide checkSum by 10 with % and if remain is 0 set to 'valid'
    bool isValid = false;
    if(checkSum % 10 == 0)
    {
        isValid = true;
    }

    // check the type of card

    if(isValid && (cardNumber / 10000000000000) % 100 == 37) // -----------------AMEX
    {
        printf("AMEX\n");
    } else if(isValid && (cardNumber / 10000000000000) % 100 == 34)
    {
        printf("AMEX\n");
    } else if(isValid && (cardNumber / 100000000000000) % 100 == 51) // ---------MASTERCARD
    {
        printf("MASTERCARD\n");
    } else if(isValid && (cardNumber / 100000000000000) % 100 == 52)
    {
        printf("MASTERCARD\n");
    } else if(isValid && (cardNumber / 100000000000000) % 100 == 53)
    {
        printf("MASTERCARD\n");
    } else if(isValid && (cardNumber / 100000000000000) % 100 == 54)
    {
        printf("MASTERCARD\n");
    } else if(isValid && (cardNumber / 100000000000000) % 100 == 55)
    {
        printf("MASTERCARD\n");
    } else if(isValid && cardNumber % 100000000000000 == 4) // ------------------VISA
    {
        printf("VISA\n");
    } else if(isValid && cardNumber  % 100000000000000000 == 4)
    {
        printf("VISA\n");
    } else // -------------------------------------------------------------------INVALID
    {
        printf("INVALID\n");
    }

}
