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

// Detect edges
void edges(int height, int width, RGBTRIPLE image[height][width])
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
            // multiplication factors
            const int Gx[3][3] = {{-1, 0, 1}, {-2, 0, 2}, {-1, 0, 1}};
            const int Gy[3][3] = {{-1, -2, -1}, {0, 0, 0}, {1, 2, 1}};
            // edge value shoule be black.
            // the c matrix has the elements have value of all the surounding pixels with the
            // current pixel at the center.
            RGBTRIPLE c[3][3];
            // initilize all the pixel of c matrix to black.
            for (int k = 0; k < 3; k++)
            {
                for (int l = 0; l < 3; l++)
                {
                    c[k][l].rgbtRed = 0;
                    c[k][l].rgbtGreen = 0;
                    c[k][l].rgbtBlue = 0;
                }
            }
            // setting the index for edge cases
            // the corrspoinding elements of the c-matrix will remain zero.
            int top_index = 0;
            int bottom_index = 2;
            int left_index = 0;
            int right_index = 2;
            if (i == 0)
            {
                top_index = 1;
            }
            else if (i == height - 1)
            {
                bottom_index = 1;
            }

            if (j == 0)
            {
                left_index = 1;
            }
            else if (j == width - 1)
            {
                right_index = 1;
            }
            // populate the c matrix
            for (int k = top_index; k <= bottom_index; k++)
            {
                for (int l = left_index; l <= right_index; l++)
                {
                    c[k][l] = image_copy[(i - 1) + k][(j - 1) + l];
                }
            }
            // creat Cx and Cy by multiplying Gx and Gy to c seperately.
            RGBTRIPLE Cx[3][3];
            RGBTRIPLE Cy[3][3];
            int xSumRed = 0;
            int xSumGreen = 0;
            int xSumBlue = 0;
            int ySumRed = 0;
            int ySumGreen = 0;
            int ySumBlue = 0;
            for (int k = 0; k < 3; k++)
            {
                for (int l = 0; l < 3; l++)
                {
                    int gx = Gx[k][l];
                    int gy = Gy[k][l];
                    RGBTRIPLE curr = c[k][l];

                    xSumRed += curr.rgbtRed * gx;
                    xSumGreen += curr.rgbtGreen * gx;
                    xSumBlue += curr.rgbtBlue * gx;

                    ySumRed += curr.rgbtRed * gy;
                    ySumGreen += curr.rgbtGreen * gy;
                    ySumBlue += curr.rgbtBlue * gy;
                }
            }
            int red = round(sqrt(pow(xSumRed, 2) + pow(ySumRed, 2)));
            int green = round(sqrt(pow(xSumGreen, 2) + pow(ySumGreen, 2)));
            int blue = round(sqrt(pow(xSumBlue, 2) + pow(ySumBlue, 2)));
            RGBTRIPLE result;
            if (red > 255)
            {
                result.rgbtRed = 255;
            }
            else if (red < 0)
            {
                result.rgbtRed = 0;
            }
            else
            {
                result.rgbtRed = red;
            }

            if (green > 255)
            {
                result.rgbtGreen = 255;
            }
            else if (green < 0)
            {
                result.rgbtGreen = 0;
            }
            else
            {
                result.rgbtGreen = green;
            }

            if (blue > 255)
            {
                result.rgbtBlue = 255;
            }
            else if (blue < 0)
            {
                result.rgbtBlue = 0;
            }
            else
            {
                result.rgbtBlue = blue;
            }
            image[i][j] = result;
        }
    }
    return;
}
