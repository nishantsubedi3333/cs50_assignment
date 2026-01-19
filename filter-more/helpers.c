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

// Detect edges
void edges(int height, int width, RGBTRIPLE image[height][width])
{
    int Gx[3][3] = {{-1, 0, 1}, {-2, 0, 2}, {-1, 0, 1}};
    int Gy[3][3] = {{-1, -2, -1}, {0, 0, 0}, {1, 2, 1}};

    RGBTRIPLE copy_image[height][width];

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            copy_image[i][j] = image[i][j];
        }
    }

    // Iterate through the image
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            // Initialize gradient sums for each color
            int Gx_Red = 0, Gy_Red = 0;
            int Gx_Green = 0, Gy_Green = 0;
            int Gx_Blue = 0, Gy_Blue = 0;

            // Iterating through the neighbor grid -1 to 1
            for (int r = -1; r <= 1; r++)
            {
                for (int c = -1; c <= 1; c++)
                {

                    int n_row = i + r; // Neighbor row index
                    int n_col = j + c; // Neighbor column index

                    if (n_row >= 0 && n_row < height && n_col >= 0 && n_col < width)
                    {

                        // valid neighbor use actual pixel color from copy_image
                        int pixel_red = copy_image[n_row][n_col].rgbtRed;
                        int pixel_green = copy_image[n_row][n_col].rgbtGreen;
                        int pixel_blue = copy_image[n_row][n_col].rgbtBlue;

                        // Get kernel values (k_r and k_c range from 0 to 2)
                        int k_r = r + 1;
                        int k_c = c + 1;

                        // summing all the values
                        Gx_Red += pixel_red * Gx[k_r][k_c];
                        Gy_Red += pixel_red * Gy[k_r][k_c];

                        Gx_Green += pixel_green * Gx[k_r][k_c];
                        Gy_Green += pixel_green * Gy[k_r][k_c];

                        Gx_Blue += pixel_blue * Gx[k_r][k_c];
                        Gy_Blue += pixel_blue * Gy[k_r][k_c];
                    }
                    // Invalid Neighbor the product is 0 * kernel_value, so we do nothing.
                }
            }

            // Calculate Final Magnitude for each color

            float val_red = sqrt((float) Gx_Red * Gx_Red + (float) Gy_Red * Gy_Red);
            int final_red = (int) round(val_red);

            float val_green = sqrt((float) Gx_Green * Gx_Green + (float) Gy_Green * Gy_Green);
            int final_green = (int) round(val_green);

            float val_blue = sqrt((float) Gx_Blue * Gx_Blue + (float) Gy_Blue * Gy_Blue);
            int final_blue = (int) round(val_blue);

            // 255 max for 8-bit capped
            image[i][j].rgbtRed = (final_red > 255) ? 255 : final_red;
            image[i][j].rgbtGreen = (final_green > 255) ? 255 : final_green;
            image[i][j].rgbtBlue = (final_blue > 255) ? 255 : final_blue;
        }
    }
}
