#include <stdio.h>

int main(){
    int matrix[10][10];
    int rows, cols;

    printf("Enter how many rows: ");
    scanf("%d", &rows);

    printf("Enter how many columns: ");
    scanf("%d", &cols);

    return 0;
}

void inputMatrix(int matrix[10][10], int rows, int cols){
    for(int i = 0; i < rows; i++){
        for(int j = 0; j < cols; j++){
            printf("Enter element [%d][%d]", i+1, j+1);
        }
    }
}