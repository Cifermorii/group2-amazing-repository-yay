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
    float **product;
}MATRICES; 
//struct for multiple matrices, you can use this as a parameter for the functions
// added float **product to store the product of matrix operations. how to use: just point to m->product[i][j].




//function declarations 
void create_matrix(MATRICES *m); //creates a matrix
void free_matrices(MATRICES *m); //deletes ALL existing matrix
void display_matrices(MATRICES *m); //displays ALL created matrices
void input_data(MATRICES *m); //inputs data into a matrix (y'all probably wont need this since nacall na sa create_matrix)
void create_productmatrix(MATRICES *m, int rows, int cols); // allocates memory for product matrix, mandatory before saving values to  **product.
void scalar_multiplication(MATRICES *m); // function for scalar multiplication.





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


void create_productmatrix(MATRICES *m, int rows, int cols){
    m->product = NULL;
    m->product = malloc(rows * sizeof(float *));
    if (m->product == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }
    for (int j = 0; j < rows; j++) {
        m->product[j] = malloc(cols * sizeof(float));
        if (m->product[j] == NULL) {
            for (int k = 0; k < j; k++) {
                free(m->product[k]);
            }
            free(m->product);
            m->product = NULL;
            printf("Memory allocation failed!\n");
            return;
        }
    }
}


void scalar_multiplication(MATRICES *m){
    float scalarnum = 0.0;
    system("cls");
    printf("\n======= SCALAR MULTIPLICATION ========\n");
    create_matrix(m);

    // mtx = matrix a                  mtxrow = matrix a row size 
    // mtxcol = maatix a col size
    int mtx = m->count-1 , productmtx = m->count;
    int mtxrow = m->matrix[mtx].rows, mtxcol = m->matrix[mtx].columns;

    printf("Enter scalar number: ");
    scanf("%f", &scalarnum);
    
    create_productmatrix(m, mtxrow, mtxcol); // please allocate memory to **product first before using!!!!

    // calculation
    for(int i = 0; i < mtxrow; i++){
        for (int j = 0; j < mtxcol; j++){
            m->product[i][j] = (float)(scalarnum * m->matrix[mtx].data[i][j]);
        }
    }

    //output
    system("cls");
    printf("\n========= RESULT ============\n");
    printf(" \n========= MATRIX A ===========\n");
    for (int i = 0; i < mtxrow; i++){
        for(int j = 0; j < mtxcol; j++){
            printf("%10.2f", m->matrix[mtx].data[i][j]);
        }
        printf("\n");
    }
    printf("\n\nScalar: %g\n\n", scalarnum);

    printf(" ====== SCALAR MULTIPLE =======\n");
    for (int i = 0; i < mtxrow; i++){
        for(int j = 0; j < mtxcol; j++){
            printf("%10.2f", m->product[i][j]);
        }
        printf("\n");
    }   
    getchar();
    printf("\n\nPress any key to continue. ");
    getchar();
    system("cls");

}





int menu_UI(){
    int choice;

    printf("\n==========MATRIX CALCULATOR==========\n");
    printf("[1]Scalar Multiplication\n"); //not working yet (delete this comment if finished)
    printf("[2]Matrix Addition\n"); //not working yet (delete this comment if finished)
    printf("[3]Matrix Subtraction\n"); //not working yet (delete this comment if finished)
    printf("[4]Matrix Multiplication\n"); //not working yet (delete this comment if finished)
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
                    scalar_multiplication(m);
                    break;

            case 2:
                    break;

            case 3: 
                    break;

            case 4: 
                    break;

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
