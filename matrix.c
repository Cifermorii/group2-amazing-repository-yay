#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX 10 // can only create maximum of 10 matrices (makes it easier for us but if you want a dynamic array of structs feel free to modify)
#define INPUT_SIZE 200 // storage size of the matrix elements input
typedef struct
{
    int rows;
    int columns;
    float **data;
} MATRIX;
// struct for a single matrix


typedef struct
{
    MATRIX matrix[MAX];
    size_t count;
    float **resultant;
    //added to free resultant dimensions
    int resultRows;
    int resultCols;
} MATRICES;
// struct for multiple matrices, you can use this as a parameter for the functions
// added float **resultant to store the resultant matrix of matrix operations. how to use: just point to m->resultant[i][j].


enum matrix_type
{
    ORIGINAL,
    RESULTANT
};
// you can use this when calling display_matrices function
// how to use: display resultant matrix - display_matrices(m, RESULTANT, row, col), display original matrices - display_matrices(m, ORIGINAL, 0, 0)


// FUNCTION DECLARATIONS
// core functions
void scalar_multiplication(MATRICES *m); // function for scalar multiplication.
void matrix_addition(MATRICES *m);           // function for matrix addition.
void matrix_subtraction(MATRICES *m);        // function for matrix subtraction.
void matrix_multiplication(MATRICES *m);     // function for matrix addition.
void matrix_subtraction(MATRICES *m);        // function for matrix addition.
void matrix_multiplication(MATRICES *m);     // function for matrix addition.

// helper functions
void free_matrices(MATRICES *m); // deletes ALL existing matrix
void create_matrix(MATRICES *m); // creates a matrix
void input_data(MATRICES *m);    // inputs data into a matrix (y'all probably wont need this since nacall na sa create_matrix)
int isNumericElements(const char *str);    // validates if the element input is numeric
int hasEmptyElements(const char *input);   // detect empty elements between delimeters

void create_resultantmatrix(MATRICES *m, int rows, int cols); // allocates memory for resultant matrix, mandatory before saving values to **resultant.

void display_matrices(MATRICES *m, int mtxType, int rows, int cols); // displays created original or resultant matrices
char numToAlpha(int num);                                            // for printing Matrix name
void go_back_to_menu();                                              // clears the screen and returns to main menu
void clear_input_buffer(void);                                       // clears left newline characters.



void free_matrices(MATRICES *m)
{
    //updated to free original matrices
    for(int i = 0; i < m->count; i++){
        if(m->matrix[i].data != NULL){
            for(int j = 0; j < m->matrix[i].rows; j++){
                free(m->matrix[i].data[j]);
            }

            free(m->matrix[i].data);
            m->matrix[i].data = NULL;
        }
    }

    m->count = 0;

    //frees resultant matrix
    if (m->resultant != NULL){
        for(int i = 0; i < m->resultRows; i++){
            free(m->resultant[i]);
        }
        free(m->resultant);
        m->resultant = NULL;
    }
    
    m->resultRows = 0;
    m->resultCols = 0;
}




void create_matrix(MATRICES *m)
{

    if (m->count >= MAX)
    {
        printf("Maximum number of matrices reached!\n");
        return;
    }

    int i = m->count;

    printf("Enter number of rows: ");
    scanf("%d", &m->matrix[i].rows);

    printf("Enter number of columns: ");
    scanf("%d", &m->matrix[i].columns);
    clear_input_buffer();

    if (m->matrix[i].rows <= 0 || m->matrix[i].columns <= 0)
    {
        printf("Invalid matrix dimensions!\n");
        return;
    }

    m->matrix[i].data = NULL;

    m->matrix[i].data = malloc(
        m->matrix[i].rows * sizeof(float *));

    if (m->matrix[i].data == NULL)
    {
        printf("Memory allocation failed!\n");
        return;
    }

    for (int j = 0; j < m->matrix[i].rows; j++)
    {

        m->matrix[i].data[j] = malloc(
            m->matrix[i].columns * sizeof(float));

        if (m->matrix[i].data[j] == NULL)
        {

            for (int k = 0; k < j; k++)
            {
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

void input_data(MATRICES *m)
{
    int i = m->count - 1;

    int rows = m->matrix[i].rows;
    int columns = m->matrix[i].columns;

    printf("\nEnter elements for Matrix %c:\n", numToAlpha(m->count - 1));
    printf("Example:\n");
    printf("Row [1]: 1,2,3,4\n\n");

    int validRows = 0;

    while (validRows < rows)
    {
        float valueHolder[columns]; // temporary holder of the elements before assigning to the actual matrix

        int inputCounter = 0;
        bool validRowInput = true;

        char input[INPUT_SIZE];

        printf("Row [%d]: ", validRows + 1);

        if (fgets(input, sizeof(input), stdin) == NULL)
        {
            printf("Input error.\n");
            return;
        }

        // Remove newline character
        input[strcspn(input, "\n")] = '\0';

        // Reject empty elements
        if (hasEmptyElements(input))
        {
            printf("\nInvalid input.\n");
            printf("Empty elements are not allowed.\n\n");
            continue;
        }

        // Extract elements
        char *token = strtok(input, ",");

        while (token != NULL)
        {
            inputCounter++;

            if (inputCounter > columns)
            {
                validRowInput = false;
                break;
            }

            if (isNumericElements(token))
            {
                float value = strtof(token, NULL);
                valueHolder[inputCounter - 1] = value;
            }
            else
            {
                validRowInput = false;
                break;
            }

            token = strtok(NULL, ",");
        }

        // Validate exact number of elements
        if (inputCounter != columns)
        {
            validRowInput = false;
        }

        if (!validRowInput)
        {
            printf("\nInvalid input.\n");
            printf("Enter exactly %d numeric elements.\n\n",
                   columns);
            continue;
        }

        // Store validated row in the matrix
        for (int col = 0; col < columns; col++)
        {
            m->matrix[i].data[validRows][col] =
                valueHolder[col];
        }

        validRows++;
    }
}




int isNumericElements(const char *str)
{
    char *endptr;

    // Skip leading whitespace
    while (isspace((unsigned char)*str))
    {
        str++;
    }

    // Convert string to float (whitespace already skipped)
    strtof(str, &endptr);

    // No conversion occurred, no numeric elemnt
    if (endptr == str)
    {
        return 0;
    }

    // Skip trailing whitespace
    while (isspace((unsigned char)*endptr))
    {
        endptr++;
    }

    // Reject remaining characters
    return *endptr == '\0';
}




int hasEmptyElements(const char *input)
{
    const char *start = input;

    while (1)
    {
        const char *end = strchr(start, ',');

        if (end == NULL)
        {
            end = start + strlen(start);
        }

        // Skip whitespace
        const char *p = start;

        while (p < end && isspace((unsigned char)*p))
        {
            p++;
        }

        // Empty or whitespace-only element
        if (p == end)
        {
            return 1;
        }

        if (*end == '\0')
        {
            break;
        }

        start = end + 1;
    }

    return 0;
}




void create_resultantmatrix(MATRICES *m, int rows, int cols)
{

    m->resultant = malloc(rows * sizeof(float *));

    if (m->resultant == NULL)
    {
        printf("Memory allocation failed!\n");
        return;
    }

    m->resultRows = rows;
    m->resultCols = cols;

    for (int j = 0; j < rows; j++)
    {
        m->resultant[j] = malloc(cols * sizeof(float));

        if (m->resultant[j] == NULL)
        {
            for (int k = 0; k < j; k++)
            {
                free(m->resultant[k]);
            }
            free(m->resultant);
            m->resultant = NULL;
            m->resultRows = 0;
            m->resultCols = 0;
            printf("Memory allocation failed!\n");
            return;
        }
    }
}




void display_matrices(MATRICES *m, int mtxType, int rows, int cols)
{
    if (!mtxType)
    {

        for (int n = 0; n < m->count; n++)
        {
            printf("\n==========MATRIX %c==========\n", numToAlpha(n));

            for (int i = 0; i < m->matrix[n].rows; i++)
            {
                for (int j = 0; j < m->matrix[n].columns; j++)
                {
                    if (!j)
                        printf("|");
                    printf("%10.2f", m->matrix[n].data[i][j]);
                    if (j == m->matrix[n].columns - 1)
                        printf("|");
                }

                printf("\n");
            }
        }
    }
    else
    {
        for (int i = 0; i < rows; i++)
        {
            for (int j = 0; j < cols; j++)
            {
                if (!j)
                    printf("|");
                printf("%10.2f", m->resultant[i][j]);
                if (j == cols - 1)
                    printf("|");
            }
            printf("\n");
        }
    }
}




char numToAlpha(int num)
{
    if (num >= 0 && num <= 25)
    {
        return 'A' + num;
    }
}




void go_back_to_menu()
{
    getchar();
    printf("\n\nPress any key to continue. ");
    getchar();
    system("cls");
}




void clear_input_buffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}




void scalar_multiplication(MATRICES *m)
{
    float scalarnum = 0.0;
    system("cls");
    printf("\n======= SCALAR MULTIPLICATION ========\n");
    create_matrix(m);

    // mtx = matrix a                  mtxrow = matrix a row size
    // mtxcol = maatix a col size
    int mtx = m->count - 1;
    int mtxrow = m->matrix[mtx].rows, mtxcol = m->matrix[mtx].columns;

    printf("Enter scalar number: ");
    scanf("%f", &scalarnum);

    create_resultantmatrix(m, mtxrow, mtxcol); // please allocate memory to **resultant first before using!!!!

    // calculation
    for (int i = 0; i < mtxrow; i++)
    {
        for (int j = 0; j < mtxcol; j++)
        {
            m->resultant[i][j] = (float)(scalarnum * m->matrix[mtx].data[i][j]);
        }
    }

    // output
    system("cls");
    printf("\n========= RESULT ============\n");
    
    display_matrices(m, ORIGINAL, 0, 0); // displays the original vector/s
    
    printf("\n\nScalar: %g\n\n", scalarnum);
    
    printf(" ====== SCALAR MULTIPLE =======\n");
    display_matrices(m, RESULTANT, mtxrow, mtxcol); // displays the resultant vector
    
    go_back_to_menu();
}




void matrix_addition(MATRICES *m){
    system("cls");

    printf("\n======= MATRIX ADDITION ========\n");

    int numMatrices;

    printf("How many matrices do you want to add? ");
    scanf("%d", &numMatrices);

    if (numMatrices < 2 || numMatrices > MAX){
        printf("Invalid number of matrices! Enter 2 to %d.\n", MAX);
        go_back_to_menu();
        return;
    }

    for (int i = 0; i < numMatrices; i++){
        printf("\nCreating Matrix %c:\n", numToAlpha(i));

        create_matrix(m);

        if (m->count != i + 1){
            printf("Failed to create matrix.\n");
            free_matrices(m);
            go_back_to_menu();
            return;
        }

        if (i > 0){
            if (m->matrix[i].rows != m->matrix[0].rows ||
                m->matrix[i].columns != m->matrix[0].columns){
                printf("\nMatrix dimensions do not match!\n");
                printf("Matrix addition is not possible.\n");

                free_matrices(m);
                go_back_to_menu();
                return;
            }
        }
    }

    int rows = m->matrix[0].rows;
    int cols = m->matrix[0].columns;

    create_resultantmatrix(m, rows, cols);

    if (m->resultant == NULL){
        free_matrices(m);
        go_back_to_menu();
        return;
    }

    // initialize resultant to zero
    for (int i = 0; i < rows; i++){
        for (int j = 0; j < cols; j++){
            m->resultant[i][j] = 0.0;
        }
    }

    // matrix addition
    for (int n = 0; n < numMatrices; n++)
    {
        for (int i = 0; i < rows; i++)
        {
            for (int j = 0; j < cols; j++)
            {
                m->resultant[i][j] += m->matrix[n].data[i][j];
            }
        }
    }

    // display
    system("cls");

    printf("\n========= ADDITION RESULT ============\n");

    display_matrices(m, ORIGINAL, 0, 0);

    printf("\n======= SUM OF MATRICES =======\n");

    display_matrices(m, RESULTANT, rows, cols);

    go_back_to_menu();
}




void matrix_subtraction(MATRICES *m){
     
    system("cls");


    printf("\n======= MATRIX SUBTRACTION ========\n");

    int numMatrices;
    printf("How many matrices do you want to subtract? " );
    scanf("%d", &numMatrices);

    if (numMatrices < 2 || numMatrices > MAX){
        printf("Invalid number of matrices! Enter 2 to %d.\n", MAX);
        go_back_to_menu();
        return;
    }

    for (int i = 0; i < numMatrices; i++){
        printf("\nCreating Matrix %c:\n", numToAlpha(i));
        create_matrix(m);

        if (m->count != i + 1){
            printf("Failed to create matrix.\n");
            free_matrices(m);
            go_back_to_menu();
            return;
        }

        if (i > 0){
            if (m->matrix[i].rows != m->matrix[0].rows ||
                m->matrix[i].columns != m->matrix[0].columns){
                    printf("\nMatrix dimensions do not match!\n");
                    printf("Matrix subtraction is not possible.\n");

                    free_matrices(m);
                    go_back_to_menu();
                    return;
                }
        }
    }

    int rows = m->matrix[0].rows;
    int cols = m->matrix[0].columns;

    create_resultantmatrix(m, rows, cols);

    if (m->resultant == NULL){
        free_matrices(m);
        go_back_to_menu();
        return;
    }

    for (int i = 0; i < rows; i++){
        for (int j = 0; j < cols; j++){
            m->resultant[i][j] = m->matrix[0].data[i][j];      
         }
    }

    for (int n = 1; n < numMatrices; n++){
        for (int i = 0; i < rows; i++){
            for (int j = 0; j < cols; j++){
                m->resultant[i][j] -= m->matrix[n].data[i][j];
            }
        }
    }

    system("cls");

    printf("\n========= SUBTRACTION RESULT ============\n");

    display_matrices(m, ORIGINAL, 0, 0);

    printf("\n======= DIFFERENCE OF MATRICES =======\n");

    display_matrices(m, RESULTANT, rows, cols);

    go_back_to_menu();

}




void matrix_multiplication(MATRICES *m)
{
    system("cls");

    printf("\n======= MATRIX MULTIPLICATION ========\n");

    printf("\nCreating Matrix A:\n"); //first matrix
    create_matrix(m);

    if (m->count != 1) {
        printf("Failed to create Matrix A.\n");
        free_matrices(m);
        go_back_to_menu();
        return;
    }

    printf("\nCreating Matrix B:\n"); //second matrix
    create_matrix(m);

    if (m->count != 2) {
        printf("Failed to create Matrix B.\n");
        free_matrices(m);
        go_back_to_menu();
        return;
    }

    int rowA = m->matrix[0].rows;
    int colA = m->matrix[0].columns;

    int rowB = m->matrix[1].rows;
    int colB = m->matrix[1].columns;

    // VALIDATION
    if (colA != rowB) {
        printf("\nMatrix multiplication is not possible!\n");
        printf("Columns of A must equal rows of B.\n");

        free_matrices(m);
        go_back_to_menu();
        return;
    }

    // Initialize resultant matrix 
    create_resultantmatrix(m, rowA, colB);

    if (m->resultant == NULL) {
        free_matrices(m);
        go_back_to_menu();
        return;
    }

    for (int i = 0; i < rowA; i++) {
        for (int j = 0; j < colB; j++) {
            m->resultant[i][j] = 0.0;
        }
    }

    // calculation
    for (int i = 0; i < m->matrix[0].rows; i++)
    {
        for (int j = 0; j < m->matrix[1].columns; j++)
        {
            m->resultant[i][j] = 0;
            for (int k = 0; k < m->matrix[0].columns; k++)
            {
                m->resultant[i][j] += m->matrix[0].data[i][k] * m->matrix[1].data[k][j];
            }
        }
    }

    system("cls");
    printf("=====MATRIX MULTIPLICATION RESULT=====\n");

    printf("ORIGINAL MATRICES:\n");
    display_matrices(m, ORIGINAL, 0, 0);

    printf("\n\nRESULTANT MATRIX:\n");
    display_matrices(m, RESULTANT, m->matrix[0].rows, m->matrix[1].columns);

    go_back_to_menu();
}




int menu_UI()
{
    int choice;

    printf("\n==========MATRIX CALCULATOR==========\n");
    printf("[1]Scalar Multiplication\n");
    printf("[2]Matrix Addition\n"); 
    printf("[3]Matrix Subtraction\n");
    printf("[4]Matrix Multiplication\n");
    printf("[0]Exit\n");

    printf("Your choice: ");
    scanf("%d", &choice);
    printf("\n====================================\n");

    return choice;
}




void menu_process(MATRICES *m)
{
    int menu;

    while (1)
    {
        menu = menu_UI();

        switch (menu)
        {

        case 0:
            printf("\nExiting Program...\n");
            return;

        case 1:
            free_matrices(m);
            scalar_multiplication(m);
            break;

        case 2:
            free_matrices(m);
            matrix_addition(m);
            break;

        case 3:
            free_matrices(m);
            matrix_subtraction(m);
            break;

        case 4:
            free_matrices(m);
            matrix_multiplication(m);
            break;

        default:
            printf("Invalid Input.\n");
        }
    }
}




int main()
{
    MATRICES m = {0};

    menu_process(&m);

    free_matrices(&m);

    return 0;
}