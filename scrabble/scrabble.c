#include <cs50.h>
#include <stdio.h>
#include <string.h>

int calcScore(string player, int pointsChart[]);

int main(void)
{

    // points start from ASCII 65-90 || 97-122
    int points[] = {1, 3, 3, 2, 1, 4, 2, 4, 1, 8, 5, 1, 3, 1, 1, 3, 10, 1, 1, 1, 1, 4, 4, 8, 4, 10};

    // ask for input words
    string player1 = get_string("Player 1: ");
    string player2 = get_string("Player 2: ");

    // initialise players scores
    int p1Score = 0;
    int p2Score = 0;

    // calculate score
    p1Score = calcScore(player1, points);
    p2Score = calcScore(player2, points);

    // printf("1: %s 2: %s \n", player1, player2);
    // printf("1: %i 2: %i \n", p1Score, p2Score);

    // show result
    if (p1Score > p2Score)
    {
        printf("Player 1 wins! \n");
    }
    else if (p2Score > p1Score)
    {
        printf("Player 2 wins! \n");
    }
    else
    {
        printf("Ties! \n");
    }
}

int calcScore(string player, int pointsChart[])
{
    int score = 0;
    int upperA = 65; // ASCII 'A' position
    int lowerA = 97; // ASCII 'a' position

    for (int i = 0, n = strlen(player); i < n; i++)
    {
        // check if is a upper or lower letter
        if (player[i] >= 'a' && player[i] <= 'z')
        {
            // add correspondent score subtracting lowerA from the char => results the letter position in the points array
            score = score + pointsChart[(player[i] - lowerA)];
        } else if (player[i] >= 'A' && player[i] <= 'Z')
        {
            // add score in the same way as above but in case of upper letter then subtracting upperA
            score = score + pointsChart[(player[i] - upperA)];
        }
    }
    return score;
}
