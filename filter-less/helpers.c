#include "helpers.h"
#include <math.h>

// Convert image to grayscale
void grayscale(int height, int width, RGBTRIPLE image[height][width])
{
    // To store the average we need the variable
    int average = 0;
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            // Calculating and rounding the average
            average =
                round((image[i][j].rgbtGreen + image[i][j].rgbtRed + image[i][j].rgbtBlue) / 3.00);

            // Replacing values with grayscale values
            image[i][j].rgbtGreen = average;
            image[i][j].rgbtRed = average;
            image[i][j].rgbtBlue = average;
        }
    }
}

// Convert image to sepia
void sepia(int height, int width, RGBTRIPLE image[height][width])
{
    // Variables to store calculated values
    int sepiaRed, sepiaGreen, sepiaBlue, temp;
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            // Value for each rgbt is calculated and stored in the temp
            temp = round(.393 * image[i][j].rgbtRed + .769 * image[i][j].rgbtGreen +
                         .189 * image[i][j].rgbtBlue);

            // Checks if temp is greater than 255 if so then it makes the value 255 or else it
            // remains unchanged
            sepiaRed = temp > 255 ? 255 : temp;

            temp = round(.349 * image[i][j].rgbtRed + .686 * image[i][j].rgbtGreen +
                         .168 * image[i][j].rgbtBlue);
            sepiaGreen = temp > 255 ? 255 : temp;

            temp = round(.272 * image[i][j].rgbtRed + .534 * image[i][j].rgbtGreen +
                         .131 * image[i][j].rgbtBlue);
            sepiaBlue = temp > 255 ? 255 : temp;

            // Changing the values
            image[i][j].rgbtGreen = sepiaGreen;
            image[i][j].rgbtRed = sepiaRed;
            image[i][j].rgbtBlue = sepiaBlue;
        }
    }
}

// Reflect image horizontally
void reflect(int height, int width, RGBTRIPLE image[height][width])
{
    // Temporary variable temp to store value temporarily
    // end_index variable to calculate and keep the current end index
    int temp, end_index;
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width / 2; j++)
        {
            end_index = width - 1 - j;
            // For rgbtGreen
            temp = image[i][j].rgbtGreen;
            image[i][j].rgbtGreen = image[i][end_index].rgbtGreen;
            image[i][end_index].rgbtGreen = temp;

            // For rgbtRed
            temp = image[i][j].rgbtRed;
            image[i][j].rgbtRed = image[i][end_index].rgbtRed;
            image[i][end_index].rgbtRed = temp;

            // For rgbtBlue
            temp = image[i][j].rgbtBlue;
            image[i][j].rgbtBlue = image[i][end_index].rgbtBlue;
            image[i][end_index].rgbtBlue = temp;
        }
    }
}

// Get all the neighboring columns co-ordinates using the height
// width for targate row and columns (trow, tcol) and
// returns all those index on array pointers for all neighboring
// for row and columns (anri, anci)
int blur_helper(int height, int width, int trow, int tcol, int *anri, int *anci)
{
    // Declaring variables to store Neighboring Row (nrow)
    // Neigboring columns (ncol)
    // Total neighboring points
    int nrow, ncol, total = 0;

    // Iterating through -1 to 1 to get all neighbors
    for (int i = -1; i < 2; i++)
    {
        for (int j = -1; j < 2; j++)
        {
            nrow = trow + i;
            ncol = tcol + j;

            if (nrow > -1 && nrow < height && ncol > -1 && ncol < width)
            {
                anri[total] = nrow;
                anci[total] = ncol;
                total++;
            }
        }
    }
    return total;
}

// Blur image
void blur(int height, int width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE copy_image[height][width];

    // Copying the original image for future use
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            copy_image[i][j] = image[i][j];
        }
    }

    // Declaring variables to store averages
    int avgRed, avgBlue, avgGreen, total = 0;

    // All neighboring rows and columns (max 8)
    int anri[9], anci[9];

    // Blurring the image :)
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            avgRed = 0;
            avgBlue = 0;
            avgGreen = 0;
            total = blur_helper(height, width, i, j, anri, anci);
            for (int k = 0; k < total; k++)
            {
                // Getting all the neighboring elements and adding them together :)
                avgRed += copy_image[anri[k]][anci[k]].rgbtRed;
                avgBlue += copy_image[anri[k]][anci[k]].rgbtBlue;
                avgGreen += copy_image[anri[k]][anci[k]].rgbtGreen;
            }
            avgRed = round((float) avgRed / total);
            avgBlue = round((float) avgBlue / total);
            avgGreen = round((float) avgGreen / total);
            image[i][j].rgbtRed = avgRed;
            image[i][j].rgbtBlue = avgBlue;
            image[i][j].rgbtGreen = avgGreen;
        }
    }
}
