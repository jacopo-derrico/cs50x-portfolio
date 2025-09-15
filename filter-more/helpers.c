#include "helpers.h"
#include <math.h>

int capColor(int value);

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

// Reflect image horizontally
void reflect(int height, int width, RGBTRIPLE image[height][width])
{
    // loop pixels on half width, ignoring eventual middle pixels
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
            int pixelCount = 0; //number of actual pixels

            // loop again to check pixels around the target
            for (int k = i-1; k <= i+1; k++)
            {
                for (int l = j-1; l <= j+1; l++)
                {
                    // check if pixel actually exist
                    if(0 <= k && k <= height-1 && 0 <= l && l <= width-1)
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
            int roundNewR = round((float)newR / pixelCount);
            int roundNewG = round((float)newG / pixelCount);
            int roundNewB = round((float)newB / pixelCount);

            // apply new RGB to target pixel in original image
            image[i][j].rgbtRed = roundNewR;
            image[i][j].rgbtGreen = roundNewG;
            image[i][j].rgbtBlue = roundNewB;
        }
    }
    return;
}

// Detect edges
void edges(int height, int width, RGBTRIPLE image[height][width])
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

            // sum color channels for Gx matrix
            int GxR =  0;
            int GxG =  0;
            int GxB =  0;

            // sum color channels for Gy matrix
            int GyR =  0;
            int GyG =  0;
            int GyB =  0;

            // loop again to check pixels for Gx matrix
            for (int k = i-1; k <= i+1; k++)
            {
                for (int l = j-1; l < j+1; l++)
                {
                    // check if pixel actually exist
                    if(k >= 0 && k < height-1 && l >= 0 && l < width-1)
                    {
                        // FIRST VERTICAL LINE multiply colors for correct matrix and add them to summ variable
                        if(k == i-1 && l == j-1)
                        {
                            GxR += copy[k][l].rgbtRed * (-1);
                            GxG += copy[k][l].rgbtGreen * (-1);
                            GxB += copy[k][l].rgbtBlue * (-1);
                        } else if(k == i-1 && l == j)
                        {
                            GxR += copy[k][l].rgbtRed * (-2);
                            GxG += copy[k][l].rgbtGreen * (-2);
                            GxB += copy[k][l].rgbtBlue * (-2);
                        } else if(k == i-1 && l == j+1)
                        {
                            GxR += copy[k][l].rgbtRed * (-1);
                            GxG += copy[k][l].rgbtGreen * (-1);
                            GxB += copy[k][l].rgbtBlue * (-1);
                        }

                        // SECOND VERTICAL LINE multiply colors for correct matrix and add them to summ variable
                        if(k == i)
                        {
                            GxR += copy[k][l].rgbtRed * (0);
                            GxG += copy[k][l].rgbtGreen * (0);
                            GxB += copy[k][l].rgbtBlue * (0);

                            GxR += copy[k][l].rgbtRed * (0);
                            GxG += copy[k][l].rgbtGreen * (0);
                            GxB += copy[k][l].rgbtBlue * (0);

                            GxR += copy[k][l].rgbtRed * (0);
                            GxG += copy[k][l].rgbtGreen * (0);
                            GxB += copy[k][l].rgbtBlue * (0);
                        }

                        // THIRD VERTICAL LINE multiply colors for correct matrix and add them to summ variable
                        if(k == i+1 && l == j-1)
                        {
                            GxR += copy[k][l].rgbtRed * 1;
                            GxG += copy[k][l].rgbtGreen * 1;
                            GxB += copy[k][l].rgbtBlue * 1;
                        } else if(k == i+1 && l == j)
                        {
                            GxR += copy[k][l].rgbtRed * 2;
                            GxG += copy[k][l].rgbtGreen * 2;
                            GxB += copy[k][l].rgbtBlue * 2;
                        } else if(k == i+1 && l == j+1)
                        {
                            GxR += copy[k][l].rgbtRed * 1;
                            GxG += copy[k][l].rgbtGreen * 1;
                            GxB += copy[k][l].rgbtBlue * 1;
                        }

                    }
                }
            }

            // loop again to check pixels for Gy matrix
            for (int k = i-1; k <= i+1; k++)
            {
                for (int l = j-1; l < j+1; l++)
                {
                    // check if pixel actually exist
                    if(k >= 0 && k < height && l >= 0 && l < width)
                    {
                        // FIRST HORIZONTAL LINE multiply colors for correct matrix and add them to summ variable
                        if(k == i-1 && l == j-1)
                        {
                            GyR += copy[k][l].rgbtRed * (-1);
                            GyG += copy[k][l].rgbtGreen * (-1);
                            GyB += copy[k][l].rgbtBlue * (-1);
                        } else if(k == i && l == j-1)
                        {
                            GyR += copy[k][l].rgbtRed * (-2);
                            GyG += copy[k][l].rgbtGreen * (-2);
                            GyB += copy[k][l].rgbtBlue * (-2);
                        } else if(k == i+1 && l == j-1)
                        {
                            GyR += copy[k][l].rgbtRed * (-1);
                            GyG += copy[k][l].rgbtGreen * (-1);
                            GyB += copy[k][l].rgbtBlue * (-1);
                        }

                        // SECOND HORIZONTAL LINE multiply colors for correct matrix and add them to summ variable
                        if(l == j)
                        {
                            GyR += copy[k][l].rgbtRed * (0);
                            GyG += copy[k][l].rgbtGreen * (0);
                            GyB += copy[k][l].rgbtBlue * (0);

                            GyR += copy[k][l].rgbtRed * (0);
                            GyG += copy[k][l].rgbtGreen * (0);
                            GyB += copy[k][l].rgbtBlue * (0);

                            GyR += copy[k][l].rgbtRed * (0);
                            GyG += copy[k][l].rgbtGreen * (0);
                            GyB += copy[k][l].rgbtBlue * (0);
                        }

                        // THIRD HORIZONTAL LINE multiply colors for correct matrix and add them to summ variable
                        if(k == i-1 && l == j+1)
                        {
                            GyR += copy[k][l].rgbtRed * 1;
                            GyG += copy[k][l].rgbtGreen * 1;
                            GyB += copy[k][l].rgbtBlue * 1;
                        } else if(k == i && l == j+1)
                        {
                            GyR += copy[k][l].rgbtRed * 2;
                            GyG += copy[k][l].rgbtGreen * 2;
                            GyB += copy[k][l].rgbtBlue * 2;
                        } else if(k == i+1 && l == j+1)
                        {
                            GyR += copy[k][l].rgbtRed * 1;
                            GyG += copy[k][l].rgbtGreen * 1;
                            GyB += copy[k][l].rgbtBlue * 1;
                        }

                    }
                }
            }

            // apply formula to pixel's colour channels
            int newR = capColor(sqrt(GxR*GxR + GyR*GyR));
            int newG = capColor(sqrt(GxG*GxG + GyG*GyG));
            int newB = capColor(sqrt(GxB*GxB + GyB*GyB));

            image[i][j].rgbtRed = newR;
            image[i][j].rgbtGreen = newG;
            image[i][j].rgbtBlue = newB;
        }
    }

    return;
}


// cap color integer to 255 if exceed
int capColor(int value)
{
    if(value >255)
    {
        return value = 255;
    }
    return value;
}
