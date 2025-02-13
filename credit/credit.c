#include <cs50.h>
#include <stdio.h>

int main(void)
{
    // get card number
    long cardNumber = get_long("Number: ");

    // check sum:
    // duplicate number
    long firstStep = cardNumber;
    int checkSum = 0;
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
            checkSum = checkSum + (checkNumber * 2 / 10) + checkNumber * 2 / 10;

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
        printf("valid\n");
    } else // -------------------------------------------------------------------INVALID
    {
        printf("INVALID\n");
    }

    // check the type of card
    bool isVisa = false;
    bool isAmex = false;
    bool isMaster = false;

    // ------------------AMEX length check
    if(cardNumber >= 10000000000000 && cardNumber <= 100000000000000)
    {
        isAmex = true;
    }

    // ------------------VISA length check
    if(cardNumber >= 1000000000000 && cardNumber <= 10000000000000)
    {
        isVisa = true;
    }
    if(cardNumber >= 1000000000000000 && cardNumber <= 10000000000000000)
    {
        isVisa = true;
    }

    // ------------------MASTERCARD length check
    if(cardNumber >= 1000000000000000 && cardNumber <= 10000000000000000)
    {
        isMaster = true;
    }

    if(isValid && isAmex && (cardNumber / 1000000000000 == 37 || cardNumber / 1000000000000 == 34) ) // -----------------AMEX
    {
        printf("AMEX\n");
    } else if(isValid && isMaster && (cardNumber / 100000000000000 == 51 || cardNumber / 100000000000000 == 52 || cardNumber / 100000000000000 == 53 || cardNumber / 100000000000000 == 54 || cardNumber / 100000000000000 == 55) ) // ---------MASTERCARD
    {
        printf("MASTERCARD\n");
    } else if(isValid && isVisa && (cardNumber / 1000000000000 == 4 || cardNumber  / 1000000000000000 == 4) ) // ------------------VISA
    {
        printf("VISA\n");
    }

}
