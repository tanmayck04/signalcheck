#include <stdio.h>

#define MAX 100

struct Sparse
{
    int row;
    int col;
    int value;
};

/* Read sparse matrix and create triplet representation */
int readSparse(struct Sparse s[])
{
    int rows, cols, i, j, value, k = 1;

    printf("Enter number of rows: ");
    scanf("%d", &rows);

    printf("Enter number of columns: ");
    scanf("%d", &cols);

    s[0].row = rows;
    s[0].col = cols;

    printf("Enter matrix elements:\n");

    for (i = 0; i < rows; i++)
    {
        for (j = 0; j < cols; j++)
        {
            scanf("%d", &value);

            if (value != 0)
            {
                s[k].row = i;
                s[k].col = j;
                s[k].value = value;
                k++;
            }
        }
    }

    s[0].value = k - 1;

    return k;
}

/* Display triplet representation */
void displayTriplet(struct Sparse s[])
{
    int i;

    printf("\nRow\tColumn\tValue\n");

    for (i = 0; i <= s[0].value; i++)
    {
        printf("%d\t%d\t%d\n",
               s[i].row,
               s[i].col,
               s[i].value);
    }
}

/* Display matrix */
void displayMatrix(struct Sparse s[])
{
    int i, j, k = 1;

    printf("\nMatrix:\n");

    for (i = 0; i < s[0].row; i++)
    {
        for (j = 0; j < s[0].col; j++)
        {
            if (k <= s[0].value &&
                s[k].row == i &&
                s[k].col == j)
            {
                printf("%d\t", s[k].value);
                k++;
            }
            else
            {
                printf("0\t");
            }
        }
        printf("\n");
    }
}

/* Add two sparse matrices */
int addSparse(struct Sparse a[],
              struct Sparse b[],
              struct Sparse result[])
{
    int i = 1, j = 1, k = 1;

    if (a[0].row != b[0].row ||
        a[0].col != b[0].col)
    {
        return 0;
    }

    result[0].row = a[0].row;
    result[0].col = a[0].col;

    while (i <= a[0].value && j <= b[0].value)
    {
        if (a[i].row == b[j].row &&
            a[i].col == b[j].col)
        {
            result[k].row = a[i].row;
            result[k].col = a[i].col;
            result[k].value = a[i].value + b[j].value;

            if (result[k].value != 0)
                k++;

            i++;
            j++;
        }
        else if (a[i].row < b[j].row ||
                (a[i].row == b[j].row &&
                 a[i].col < b[j].col))
        {
            result[k] = a[i];
            k++;
            i++;
        }
        else
        {
            result[k] = b[j];
            k++;
            j++;
        }
    }

    while (i <= a[0].value)
    {
        result[k] = a[i];
        k++;
        i++;
    }

    while (j <= b[0].value)
    {
        result[k] = b[j];
        k++;
        j++;
    }

    result[0].value = k - 1;

    return 1;
}

/* Transpose sparse matrix */
void transposeSparse(struct Sparse a[],
                     struct Sparse transpose[])
{
    int i, j, k = 1;

    transpose[0].row = a[0].col;
    transpose[0].col = a[0].row;
    transpose[0].value = a[0].value;

    for (i = 0; i < a[0].col; i++)
    {
        for (j = 1; j <= a[0].value; j++)
        {
            if (a[j].col == i)
            {
                transpose[k].row = a[j].col;
                transpose[k].col = a[j].row;
                transpose[k].value = a[j].value;
                k++;
            }
        }
    }
}

int main()
{
    struct Sparse A[MAX];
    struct Sparse B[MAX];
    struct Sparse SUM[MAX];
    struct Sparse TRANSPOSE[MAX];

    printf("Enter Matrix A:\n");
    readSparse(A);

    printf("\nEnter Matrix B:\n");
    readSparse(B);

    printf("\nMatrix A:");
    displayMatrix(A);

    printf("\nTriplet Representation of Matrix A:");
    displayTriplet(A);

    printf("\nMatrix B:");
    displayMatrix(B);

    printf("\nTriplet Representation of Matrix B:");
    displayTriplet(B);

    /* Addition */
    if (addSparse(A, B, SUM))
    {
        printf("\nAddition of Matrix A and Matrix B:");
        displayMatrix(SUM);

        printf("\nTriplet Representation of Sum:");
        displayTriplet(SUM);
    }
    else
    {
        printf("\nAddition is not possible.");
    }

    /* Transpose */
    transposeSparse(A, TRANSPOSE);

    printf("\nTranspose of Matrix A:");
    displayMatrix(TRANSPOSE);

    printf("\nTriplet Representation of Transpose:");
    displayTriplet(TRANSPOSE);

    return 0;
}
