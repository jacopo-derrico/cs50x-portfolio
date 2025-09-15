#include "helpers.h"
#include <stdio.h>
#include <math.h>

int capSepia(int value);

// Convert image to grayscale
void grayscale(int height, int width, RGBTRIPLE image[height][width])
{
    // loop pixels then check average and set them all to that value
    // round them - must be integer

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            // check this: (float)(image[i][j].rgbtBlue + image[i][j].rgbtGreen + image[i][j].rgbtRed) / 3
            float average = ((float)image[i][j].rgbtBlue + image[i][j].rgbtGreen + image[i][j].rgbtRed) / 3;
            average = round(average);
            image[i][j].rgbtBlue = average;
            image[i][j].rgbtGreen = average;
            image[i][j].rgbtRed = average;
        }
    }
    return;
}

// Convert image to sepia
void sepia(int height, int width, RGBTRIPLE image[height][width])
{
    // use sepia formula for each color, round it and cap to 255
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            int sepiaRed = (0.393 * image[i][j].rgbtRed) + (0.769 * image[i][j].rgbtGreen) + (0.189 * image[i][j].rgbtBlue);
            int sepiaGreen = (0.349 * image[i][j].rgbtRed) + (0.686 * image[i][j].rgbtGreen) + (0.168 * image[i][j].rgbtBlue);
            int sepiaBlue = (0.272 * image[i][j].rgbtRed) + (0.534 * image[i][j].rgbtGreen) + (0.131 * image[i][j].rgbtBlue);


            image[i][j].rgbtRed = capSepia( round(sepiaRed) );
            image[i][j].rgbtGreen = capSepia( round(sepiaGreen) );
            image[i][j].rgbtBlue = capSepia( round(sepiaBlue) );
        }
    }
    return;
}

// Reflect image horizontally
void reflect(int height, int width, RGBTRIPLE image[height][width])
{
    // loop pixels on half width, ignnoring eventual middle pixels
    // use image width to determine position on corresponding pixel on other side
    // swap pixels with temporary variable
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < (width / 2); j++)
        {
            RGBTRIPLE tempPixel = image[i][j];
            image[i][j] = image[i][width - j - 1];
            image[i][width - j - 1] = tempPixel;
        }
    }
    return;
}

// Blur image
void blur(int height, int width, RGBTRIPLE image[height][width])
{
    // Create a copy of image
    RGBTRIPLE copy[height][width];
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            copy[i][j] = image[i][j];
        }
    }

    // loop through pixels
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            int newR = 0;
            int newG = 0;
            int newB = 0;
            int pixelCount = 0; //numbeer of actuall pixels aroung the target one

            // loop again to check pixels around the target
            for (int k = i-1; k <= i+1; k++)
            {
                for (int l = j-1; l < j+1; l++)
                {
                    // check if pixel actually exist
                    if(k >= 0 <= width && l >= 0 <= height)
                    {
                        // check coloors from copy
                        newR += copy[k][l].rgbtRed;
                        newG += copy[k][l].rgbtGreen;
                        newB += copy[k][l].rgbtBlue;

                        pixelCount++;
                    }
                }
            }

            // average numbers
            newR = newR / pixelCount;
            newG = newG / pixelCount;
            newB = newB / pixelCount;

            // apply new RGB to target pixel in original image
            image[i][j].rgbtRed = round(newR);
            image[i][j].rgbtGreen = round(newG);
            image[i][j].rgbtBlue = round(newB);
        }
    }
    return;
}

// cap color integer to 255 if exceed
int capSepia(int value)
{
    if(value >255)
    {
        return value = 255;
    }
    return value;
}
