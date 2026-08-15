// write a program to convert a system of linear equatoin into an augmented matrix and reduce 
// it to row echelon form using Gaussian elimation method and also display xyz
//-----------------------------------------------------------------------------------------------------------
#include <stdio.h>

int main() {

    // ---------- variables to store the 3 equations as strings ----------
    char eq1[100], eq2[100], eq3[100];

    // matrix[row][col] -> col 0=x, col 1=y, col 2=z, col 3=constant
    int matrix[3][4];

    // ---------- take equations as input ----------
    printf("Enter the first equation: ");
    scanf("%s", eq1);

    printf("Enter the second equation: ");
    scanf("%s", eq2);

    printf("Enter the third equation: ");
    scanf("%s", eq3);

    printf("The equations are \n%s \n%s \n%s\n", eq1, eq2, eq3);


    // ===================================================================
    // PARSE EQUATION 1 into matrix[0]
    // ===================================================================
    int sign = 1, num = 0, hasDigits = 0, i = 0;
    matrix[0][0] = matrix[0][1] = matrix[0][2] = matrix[0][3] = 0;

    while (eq1[i] != '\0') {
        char c = eq1[i];

        if (c == '+') sign = 1;
        else if (c == '-') sign = -1;
        else if (c >= '0' && c <= '9') {
            num = num * 10 + (c - '0');
            hasDigits = 1;
        }
        else if (c == 'x' || c == 'y' || c == 'z') {
            int coeff = hasDigits ? num : 1;
            coeff *= sign;
            if (c == 'x') matrix[0][0] = coeff;
            if (c == 'y') matrix[0][1] = coeff;
            if (c == 'z') matrix[0][2] = coeff;
            num = 0; hasDigits = 0; sign = 1;
        }
        else if (c == '=') {
            num = 0; hasDigits = 0; sign = 1;
            i++;
            if (eq1[i] == '-') { sign = -1; i++; }
            while (eq1[i] >= '0' && eq1[i] <= '9') {
                num = num * 10 + (eq1[i] - '0');
                i++;
            }
            matrix[0][3] = num * sign;
            break;
        }
        i++;
    }


    // ===================================================================
    // PARSE EQUATION 2 into matrix[1]
    // ===================================================================
    sign = 1; num = 0; hasDigits = 0; i = 0;
    matrix[1][0] = matrix[1][1] = matrix[1][2] = matrix[1][3] = 0;

    while (eq2[i] != '\0') {
        char c = eq2[i];

        if (c == '+') sign = 1;
        else if (c == '-') sign = -1;
        else if (c >= '0' && c <= '9') {
            num = num * 10 + (c - '0');
            hasDigits = 1;
        }
        else if (c == 'x' || c == 'y' || c == 'z') {
            int coeff = hasDigits ? num : 1;
            coeff *= sign;
            if (c == 'x') matrix[1][0] = coeff;
            if (c == 'y') matrix[1][1] = coeff;
            if (c == 'z') matrix[1][2] = coeff;
            num = 0; hasDigits = 0; sign = 1;
        }
        else if (c == '=') {
            num = 0; hasDigits = 0; sign = 1;
            i++;
            if (eq2[i] == '-') { sign = -1; i++; }
            while (eq2[i] >= '0' && eq2[i] <= '9') {
                num = num * 10 + (eq2[i] - '0');
                i++;
            }
            matrix[1][3] = num * sign;
            break;
        }
        i++;
    }


    // ===================================================================
    // PARSE EQUATION 3 into matrix[2]
    // ===================================================================
    sign = 1; num = 0; hasDigits = 0; i = 0;
    matrix[2][0] = matrix[2][1] = matrix[2][2] = matrix[2][3] = 0;

    while (eq3[i] != '\0') {
        char c = eq3[i];

        if (c == '+') sign = 1;
        else if (c == '-') sign = -1;
        else if (c >= '0' && c <= '9') {
            num = num * 10 + (c - '0');
            hasDigits = 1;
        }
        else if (c == 'x' || c == 'y' || c == 'z') {
            int coeff = hasDigits ? num : 1;
            coeff *= sign;
            if (c == 'x') matrix[2][0] = coeff;
            if (c == 'y') matrix[2][1] = coeff;
            if (c == 'z') matrix[2][2] = coeff;
            num = 0; hasDigits = 0; sign = 1;
        }
        else if (c == '=') {
            num = 0; hasDigits = 0; sign = 1;
            i++;
            if (eq3[i] == '-') { sign = -1; i++; }
            while (eq3[i] >= '0' && eq3[i] <= '9') {
                num = num * 10 + (eq3[i] - '0');
                i++;
            }
            matrix[2][3] = num * sign;
            break;
        }
        i++;
    }


    // ===================================================================
    // PRINT THE ORIGINAL MATRIX
    // ===================================================================
    printf("\nOriginal augmented matrix:\n");
    for (int r = 0; r < 3; r++) {
        printf("[ %d  %d  %d | %d ]\n", matrix[r][0], matrix[r][1], matrix[r][2], matrix[r][3]);
    }


    // ===================================================================
    // SWAP ROWS IF LEADING COEFFICIENT OF ROW 0 IS ZERO
    // ===================================================================
    int temp;

    if (matrix[0][0] == 0) {
        for (int c = 0; c < 4; c++) {
            temp = matrix[0][c];
            matrix[0][c] = matrix[1][c];
            matrix[1][c] = temp;
        }

        if (matrix[0][0] == 0) {
            for (int c = 0; c < 4; c++) {
                temp = matrix[0][c];
                matrix[0][c] = matrix[2][c];
                matrix[2][c] = temp;
            }
        }
    }


    // ===================================================================
    // ROW ECHELON FORM (Gaussian elimination) -- INTEGER VERSION
    // Uses cross-multiplication instead of division to stay in int
    // ===================================================================

    // eliminate x-column from row 1, using row 0 as pivot
    for (int c = 0; c < 4; c++) {
        matrix[1][c] = matrix[0][0] * matrix[1][c] - matrix[1][0] * matrix[0][c];
    }

    // eliminate x-column from row 2, using row 0 as pivot
    for (int c = 0; c < 4; c++) {
        matrix[2][c] = matrix[0][0] * matrix[2][c] - matrix[2][0] * matrix[0][c];
    }

    // eliminate y-column from row 2, using row 1 as pivot
    for (int c = 0; c < 4; c++) {
        matrix[2][c] = matrix[1][1] * matrix[2][c] - matrix[2][1] * matrix[1][c];
    }


    // ===================================================================
    // PRINT ROW ECHELON FORM
    // ===================================================================
    printf("\nRow Echelon Form:\n");
    for (int r = 0; r < 3; r++) {
        printf("[ %d  %d  %d | %d ]\n", matrix[r][0], matrix[r][1], matrix[r][2], matrix[r][3]);
    }


    // ===================================================================
    // BACK SUBSTITUTION -- solve for z, then y, then x
    // ===================================================================
    float x, y, z;

    // last row looks like: [0  0  matrix[2][2] | matrix[2][3]]
    // so: matrix[2][2] * z = matrix[2][3]  ->  z = matrix[2][3] / matrix[2][2]
    z = (float) matrix[2][3] / matrix[2][2];

    // second row looks like: [0  matrix[1][1]  matrix[1][2] | matrix[1][3]]
    // so: matrix[1][1]*y + matrix[1][2]*z = matrix[1][3]
    // ->  y = (matrix[1][3] - matrix[1][2]*z) / matrix[1][1]
    y = (matrix[1][3] - matrix[1][2] * z) / matrix[1][1];

    // first row looks like: [matrix[0][0]  matrix[0][1]  matrix[0][2] | matrix[0][3]]
    // so: matrix[0][0]*x + matrix[0][1]*y + matrix[0][2]*z = matrix[0][3]
    // ->  x = (matrix[0][3] - matrix[0][1]*y - matrix[0][2]*z) / matrix[0][0]
    x = (matrix[0][3] - matrix[0][1] * y - matrix[0][2] * z) / matrix[0][0];


    // ===================================================================
    // DISPLAY THE SOLUTION
    // ===================================================================
    printf("\nSolution:\n");
    printf("x = %.2f\n", x);
    printf("y = %.2f\n", y);
    printf("z = %.2f\n", z);

    return 0;
}