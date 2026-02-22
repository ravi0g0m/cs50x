#include "helpers.h"
#include <math.h>

// Convert image to grayscale
void grayscale(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            RGBTRIPLE temp = image[i][j];
            float avg = (temp.rgbtBlue + temp.rgbtGreen + temp.rgbtRed) / 3.0;
            temp.rgbtBlue = round(avg);
            temp.rgbtGreen = round(avg);
            temp.rgbtRed = round(avg);
            image[i][j] = temp;
        }
    }
    return;
}

// Convert image to sepia
void sepia(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            RGBTRIPLE temp = image[i][j];
            BYTE originalBlue = temp.rgbtBlue;
            BYTE originalGreen = temp.rgbtGreen;
            BYTE originalRed = temp.rgbtRed;
            WORD red = round((.393 * originalRed) + (.769 * originalGreen) + (.189 * originalBlue));
            if (red > 255)
            {
                red = 255;
            }
            WORD green = round(.349 * originalRed + .686 * originalGreen + .168 * originalBlue);
            if (green > 255)
            {
                green = 255;
            }
            WORD blue = round(.272 * originalRed + .534 * originalGreen + .131 * originalBlue);
            if (blue > 255)
            {
                blue = 255;
            }
            temp.rgbtBlue = (BYTE) blue;
            temp.rgbtGreen = (BYTE) green;
            temp.rgbtRed = (BYTE) red;
            image[i][j] = temp;
        }
    }
    return;
}

// Reflect image horizontally
void reflect(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        RGBTRIPLE row[width];
        for (int j = 0; j < width; j++)
        {
            row[j] = image[i][j];
        }
        // n is the index of the last element in the row.
        for (int j = 0, n = width - 1; j < width; j++)
        {
            image[i][j] = row[n - j];
        }
    }
    return;
}

// Blur image
void blur(int height, int width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE image_copy[height][width];
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            image_copy[i][j] = image[i][j];
        }
    }
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            int top_index = i - 1;
            int bottom_index = i + 1;
            int left_index = j - 1;
            int right_index = j + 1;
            if (i == 0)
            {
                top_index = i;
            }
            else if (i == height - 1)
            {
                bottom_index = i;
            }

            if (j == 0)
            {
                left_index = j;
            }
            else if (j == width - 1)
            {
                right_index = j;
            }
            int sumRed = 0;
            int sumGreen = 0;
            int sumBlue = 0;
            int count = 0;
            for (int k = top_index; k <= bottom_index; k++)
            {
                for (int l = left_index; l <= right_index; l++)
                {
                    RGBTRIPLE temp = image_copy[k][l];
                    sumRed += temp.rgbtRed;
                    sumGreen += temp.rgbtGreen;
                    sumBlue += temp.rgbtBlue;
                    count++;
                }
            }
            image[i][j].rgbtRed = round(sumRed / (float) count);
            image[i][j].rgbtGreen = round(sumGreen / (float) count);
            image[i][j].rgbtBlue = round(sumBlue / (float) count);
        }
    }
    return;
}
