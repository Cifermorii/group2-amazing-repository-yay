#include <stdio.h>
#include <stdlib.h>

#define MAX 10  //can only create maximum of 10 matrices (makes it easier for us but if you want a dynamic array of structs feel free to modify)

typedef struct{
    int rows;
    int columns;
    float **data;
}MATRIX;
//struct for a single matrix



typedef struct{
    MATRIX matrix[MAX];
    size_t count;
}MATRICES; 
//struct for multiple matrices, you can use this as a parameter for the functions





//function declarations 
void create_matrix(MATRICES *m); //creates a matrix
void free_matrices(MATRICES *m); //deletes ALL existing matrix
void display_matrices(MATRICES *m); //displays ALL created matrices
void input_data(MATRICES *m); //inputs data into a matrix (y'all probably wont need this since nacall na sa create_matrix)
//void scalar_multiplication(MATRICES *m); 





void create_matrix(MATRICES *m){

    if (m->count >= MAX) {
        printf("Maximum number of matrices reached!\n");
        return;
    }

    int i = m->count;

    printf("Enter number of rows: ");
    scanf("%d", &m->matrix[i].rows);

    printf("Enter number of columns: ");
    scanf("%d", &m->matrix[i].columns);

    if (m->matrix[i].rows <= 0 || m->matrix[i].columns <= 0) {
        printf("Invalid matrix dimensions!\n");
        return;
    }

    m->matrix[i].data = NULL;

    m->matrix[i].data = malloc(
        m->matrix[i].rows * sizeof(float *)
    );

    if (m->matrix[i].data == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }

    for (int j = 0; j < m->matrix[i].rows; j++) {

        m->matrix[i].data[j] = malloc(
            m->matrix[i].columns * sizeof(float)
        );

        if (m->matrix[i].data[j] == NULL) {

            for (int k = 0; k < j; k++) {
                free(m->matrix[i].data[k]);
            }

            free(m->matrix[i].data);
            m->matrix[i].data = NULL;

            printf("Memory allocation failed!\n");
            return;
        }
    }

    m->count++;

    input_data(m);

    printf("\nMatrix created successfully!\n");
}


void input_data(MATRICES *m){

    int i = m->count - 1; //newly created matrix index number

    printf("\nEnter elements for Matrix %d:\n", m->count);

    for (int j = 0; j < m->matrix[i].rows; j++) {

        for (int k = 0; k < m->matrix[i].columns; k++) {

            printf("Element [%d][%d]: ", j, k);
            scanf("%f", &m->matrix[i].data[j][k]);

        }
    }
}








void free_matrices(MATRICES *m){

    if(m->count == 0){
        return;
    }

    for (int i = 0; i < m->count; i++) {

        for (int j = 0; j < m->matrix[i].rows; j++) {
            free(m->matrix[i].data[j]);
        }

        free(m->matrix[i].data);

        m->matrix[i].data = NULL;
    }

    m->count = 0;
}








void display_matrices(MATRICES *m){
    for(int n = 0; n < m->count; n++){
        printf("\n==========MATRIX %d==========\n", n+1);

        for(int i = 0; i < m->matrix[n].rows; i++){
            for(int j = 0; j < m->matrix[n].columns; j++){
                printf("%10.2f", m->matrix[n].data[i][j]);
            }

            printf("\n");
        }
    }

}




/*void scalar_multiplication(MATRICES *m){
    float scalar = 0;

    printf("\n==========SCALAR MULTIPLICATION==========\n");

    create_matrix(m);

    printf("Enter Scalar: ");
    scanf("%f", &scalar);

    int n = m->count - 1; //created matrix index number

    display_matrices(m);

    printf("\nSCALAR: %.2f\n", scalar);

    printf("\nRESULT:\n");

    printf("\n====================\n");

    for(int i = 0; i < m->matrix[n].rows; i++){
        for(int j = 0; j < m->matrix[n].columns; j++){
            printf("%10.2f\t",
                m->matrix[n].data[i][j] * scalar);
        }
        printf("\n");
    }
    printf("\n====================\n");

} */





int menu_UI(){
    int choice;

    printf("\n==========MATRIX CALCULATOR==========\n");
    printf("[1]Scalar Multiplication\n"); //not working yet (delete this comment if finished)
    printf("[2]Matrix Addition\n"); //not working yet (delete this comment if finished)
    printf("[3]Matrix Subtraction\n"); //not working yet (delete this comment if finished)
    printf("[4]Matrix Multiplication\n"); //not working yet (delete this comment if finished)
    //printf("[5]Create Matrix\n"); //test
    //printf("[6]Display Matrices\n"); //test
    printf("[0]Exit\n");

    printf("Your choice: ");
    scanf("%d", &choice);
    printf("\n====================================\n");

    return choice;
}

void menu_process(MATRICES *m){
    int menu;

    while(1){
        menu = menu_UI();

        switch(menu){

            case 0: printf("\nExiting Program...\n");
                    return;

            case 1: free_matrices(m); //free all matrices first before doing another calculation
                    //scalar_multiplication(m);
                    break;

            case 2:
                    break;

            case 3: 
                    break;

            case 4: 
                    break;

/*            case 5: create_matrix(m);
                    break;

            case 6: display_matrices(m);
                    break;  // test */

            default: printf("Invalid Input.\n");

        }
    }
}

/*Yung magiging flow ng program natin everytime na magpapalit yung user ng mode ng calculator madedelete lahat ng existing matrices
para hindi siya makasagabal sa ibang calculation*/





int main(){
    MATRICES m = {0};

    menu_process(&m);

    free_matrices(&m);

    return 0;
}


























/* #include <stdio.h>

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
} */