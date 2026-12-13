#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX 10         // can only create maximum of 10 matrices (makes it easier for us but if you want a dynamic array of structs feel free to modify)
#define INPUT_SIZE 200 // storage size of the matrix elements input
#define HEADER_WIDTH 138
#define SEPARATOR_WIDTH 50

// ===== GLOBAL COLOR VARIABLES =====

const char *CURRENT_COLOR = "\033[36m";

const char *RESET = "\033[0m";

const char *RED = "\033[31m";
const char *GREEN = "\033[32m";
const char *YELLOW = "\033[33m";
const char *BLUE = "\033[34m";
const char *MAGENTA = "\033[35m";
const char *CYAN = "\033[36m";
const char *WHITE = "\033[37m";

const char *BOLD = "\033[1m";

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
    // added to free resultant dimensions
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

// ===== CORE OPERATIONS =====

void scalar_multiplication(MATRICES *m); // function for scalar multiplication.
void matrix_addition(MATRICES *m);       // function for matrix addition.
void matrix_subtraction(MATRICES *m);    // function for matrix subtraction.
void matrix_multiplication(MATRICES *m); // function for matrix addition.
void matrix_subtraction(MATRICES *m);    // function for matrix addition.
void matrix_multiplication(MATRICES *m); // function for matrix addition.

// ===== MEMORY MANAGEMENT =====

void create_resultantmatrix(MATRICES *m, int rows, int cols); // allocates memory for resultant matrix, mandatory before saving values to **resultant.
void free_matrices(MATRICES *m);                              // deletes ALL existing matrix

// ===== MATRIX CREATION/INPUT =====

void create_matrix(MATRICES *m); // creates a matrix
void input_data(MATRICES *m);    // inputs data into a matrix (y'all probably wont need this since nacall na sa create_matrix)

// ===== INPUT VALIDATION =====

int isNumericElements(const char *str);  // validates if the element input is numeric
int hasEmptyElements(const char *input); // detect empty elements between delimeters
void clear_input_buffer(void);           // clears left newline characters.

// ===== MATRIX DISPLAY =====

void display_matrices(MATRICES *m, int mtxType, int rows, int cols); // displays created original or resultant matrices
char numToAlpha(int num);                                            // for printing Matrix name

// ===== UI =====

void print_header(const char *title, const char *color);
void print_separator(const char *title, const char *color);
void print_matrix_separator(const char *title);
void print_success(const char *message);
void print_error(const char *message);

// ===== NAVIGATION =====

void go_back_to_menu(); // clears the screen and returns to main menu

void print_header(const char *title, const char *color)
{
    int title_length = strlen(title);
    int padding = (HEADER_WIDTH - title_length) / 2;

    if (padding < 0)
        padding = 0;

    printf("\n");
    printf("==========================================================================================================================================\n");

    printf("%s%s%*s%s%s\n", BOLD, color, padding, "", title, RESET);

    printf("==========================================================================================================================================\n");
}


void print_separator(const char *title, const char *color)
{
    int title_length = strlen(title);
    int padding = (HEADER_WIDTH - title_length) / 2;

    if (padding < 0)
        padding = 0;

    printf("\n");

    printf("%*s", (HEADER_WIDTH - SEPARATOR_WIDTH) / 2, "");
    printf("%s\n", "--------------------------------------------------");

    printf("%s%*s%s%s%s\n",
           BOLD, padding, "", CURRENT_COLOR, title, RESET);

    printf("%*s", (HEADER_WIDTH - SEPARATOR_WIDTH) / 2, "");
    printf("%s\n", "--------------------------------------------------");
}


void print_matrix_separator(const char *title)
{
    print_separator(title, CURRENT_COLOR);
}


void print_success(const char *message)
{
    printf("\n %s[SUCCESS] %s %s\n", GREEN, message, RESET);
}


void print_error(const char *message)
{
    printf("\n%s[ERROR] %s%s\n", RED, message, RESET);
}





void free_matrices(MATRICES *m)
{
    // updated to free original matrices
    for (int i = 0; i < m->count; i++)
    {
        if (m->matrix[i].data != NULL)
        {
            for (int j = 0; j < m->matrix[i].rows; j++)
            {
                free(m->matrix[i].data[j]);
            }

            free(m->matrix[i].data);
            m->matrix[i].data = NULL;
        }
    }

    m->count = 0;

    // frees resultant matrix
    if (m->resultant != NULL)
    {
        for (int i = 0; i < m->resultRows; i++)
        {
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

    printf("%sEnter number of rows: %s", CURRENT_COLOR, RESET);
    ;
    scanf("%d", &m->matrix[i].rows);

    printf("%sEnter number of columns: %s", CURRENT_COLOR, RESET);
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
        print_error("Memory allocation failed!\n");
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

            print_error("Memory allocation failed!\n");
            return;
        }
    }

    m->count++;

    input_data(m);

    print_success("\nMatrix created successfully!\n");
}


void input_data(MATRICES *m)
{
    int i = m->count - 1;

    int rows = m->matrix[i].rows;
    int columns = m->matrix[i].columns;

    printf("\n%s%sEnter elements for Matrix %c:%s\n", BOLD, CURRENT_COLOR, numToAlpha(m->count - 1), RESET);
    printf("%sExample:%s\n", GREEN, RESET);
    printf("%sRow [1]: 1,2,3,4%s\n\n", GREEN, RESET);

    int validRows = 0;

    while (validRows < rows)
    {
        float valueHolder[columns]; // temporary holder of the elements before assigning to the actual matrix

        int inputCounter = 0;
        bool validRowInput = true;

        char input[INPUT_SIZE];

        printf("%sRow [%d]:%s ", CURRENT_COLOR, validRows + 1, RESET);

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
            print_error("\nInvalid input.\n");
            print_error("Empty elements are not allowed.\n\n");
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
            print_error("\nInvalid input.\n");
            printf("%sEnter exactly %d numeric elements.%s\n\n", RED,
                   columns, RESET);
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
    int matrixWidth;
    int padding;

    if (!mtxType)
    {
        for (int n = 0; n < m->count; n++)
        {
            char title[30];

            snprintf(title, sizeof(title), "MATRIX %c", numToAlpha(n));

            print_matrix_separator(title);

            matrixWidth = (m->matrix[n].columns * 10) + 2;
            padding = (HEADER_WIDTH - matrixWidth) / 2;

            if (padding < 0)
                padding = 0;

            for (int i = 0; i < m->matrix[n].rows; i++)
            {
                printf("%*s", padding, "");

                printf("%s|", CURRENT_COLOR);

                for (int j = 0; j < m->matrix[n].columns; j++)
                {
                    printf("%10.2f", m->matrix[n].data[i][j]);
                }

                printf("|%s\n", RESET);
            }
        }
    }
    else
    {

        matrixWidth = (cols * 10) + 2;
        padding = (HEADER_WIDTH - matrixWidth) / 2;

        if (padding < 0)
            padding = 0;

        for (int i = 0; i < rows; i++)
        {
            printf("%*s", padding, "");

            printf("%s|", CURRENT_COLOR);

            for (int j = 0; j < cols; j++)
            {
                printf("%10.2f", m->resultant[i][j]);
            }

            printf("|%s\n", RESET);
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


void clear_input_buffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}


void go_back_to_menu()
{
    int ch;

    // Clear any leftover input

    printf("\n\nPress ENTER to return to menu...");

    getchar();

    system("cls");
}





void scalar_multiplication(MATRICES *m)
{
    float scalarnum = 0.0;
    system("cls");
    print_header("SCALAR MULTIPLICATION", CURRENT_COLOR);
    create_matrix(m);

    // mtx = matrix a                  mtxrow = matrix a row size
    // mtxcol = maatix a col size
    int mtx = m->count - 1;
    int mtxrow = m->matrix[mtx].rows, mtxcol = m->matrix[mtx].columns;

    printf("%sEnter scalar number:%s ", CURRENT_COLOR, RESET);
    scanf("%f", &scalarnum);
    clear_input_buffer();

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
    print_header("RESULT", CURRENT_COLOR);

    display_matrices(m, ORIGINAL, 0, 0); // displays the original vector/s

    printf("\n\n%sScalar: %g%s\n\n", CURRENT_COLOR, scalarnum, RESET);

    print_separator("SCALAR MULTIPLE", CURRENT_COLOR);
    display_matrices(m, RESULTANT, mtxrow, mtxcol); // displays the resultant vector

    go_back_to_menu();
}


void matrix_addition(MATRICES *m)
{
    system("cls");

    print_header("MATRIX ADDITION", CURRENT_COLOR);

    int numMatrices;

    printf("%sHow many matrices do you want to add? %s", CURRENT_COLOR, RESET);
    scanf("%d", &numMatrices);
    clear_input_buffer();

    if (numMatrices < 2 || numMatrices > MAX)
    {
        print_error("Invalid number of matrices!");
        printf("%s Enter 2 to %d.%s\n", RED, MAX, RESET);
        go_back_to_menu();
        return;
    }

    for (int i = 0; i < numMatrices; i++)
    {
        printf("\n%sCreating Matrix %c:%s\n", CURRENT_COLOR, numToAlpha(i), RESET);

        create_matrix(m);

        if (m->count != i + 1)
        {
            print_error("Failed to create matrix.\n");
            free_matrices(m);
            go_back_to_menu();
            return;
        }

        if (i > 0)
        {
            if (m->matrix[i].rows != m->matrix[0].rows ||
                m->matrix[i].columns != m->matrix[0].columns)
            {
                print_error("\nMatrix dimensions do not match!\n\n");
                print_error("Matrix addition is not possible.\n");

                free_matrices(m);
                go_back_to_menu();
                return;
            }
        }
    }

    int rows = m->matrix[0].rows;
    int cols = m->matrix[0].columns;

    create_resultantmatrix(m, rows, cols);

    if (m->resultant == NULL)
    {
        free_matrices(m);
        go_back_to_menu();
        return;
    }

    // initialize resultant to zero
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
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

    print_header("RESULT", CURRENT_COLOR);

    display_matrices(m, ORIGINAL, 0, 0);

    printf("\n\n");

    print_separator("SUM", CURRENT_COLOR);

    display_matrices(m, RESULTANT, rows, cols);

    go_back_to_menu();
}


void matrix_subtraction(MATRICES *m)
{

    system("cls");

    print_header("MATRIX SUBTRACTION", CURRENT_COLOR);

    int numMatrices;
    printf("%sHow many matrices do you want to subtract? %s", CURRENT_COLOR, RESET);
    scanf("%d", &numMatrices);
    clear_input_buffer();

    if (numMatrices < 2 || numMatrices > MAX)
    {
        print_error("Invalid number of matrices!");
        printf("%s Enter 2 to %d.%s\n", RED, MAX, RESET);
        go_back_to_menu();
        return;
    }

    for (int i = 0; i < numMatrices; i++)
    {
        printf("\n%sCreating Matrix %c:%s\n", CURRENT_COLOR, numToAlpha(i), RESET);
        create_matrix(m);

        if (m->count != i + 1)
        {
            printf("Failed to create matrix.\n");
            free_matrices(m);
            go_back_to_menu();
            return;
        }

        if (i > 0)
        {
            if (m->matrix[i].rows != m->matrix[0].rows ||
                m->matrix[i].columns != m->matrix[0].columns)
            {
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

    if (m->resultant == NULL)
    {
        free_matrices(m);
        go_back_to_menu();
        return;
    }

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            m->resultant[i][j] = m->matrix[0].data[i][j];
        }
    }

    for (int n = 1; n < numMatrices; n++)
    {
        for (int i = 0; i < rows; i++)
        {
            for (int j = 0; j < cols; j++)
            {
                m->resultant[i][j] -= m->matrix[n].data[i][j];
            }
        }
    }

    system("cls");

    print_header("RESULT", CURRENT_COLOR);

    display_matrices(m, ORIGINAL, 0, 0);

    printf("\n\n");

    print_separator("DIFFERENCE", CURRENT_COLOR);

    display_matrices(m, RESULTANT, rows, cols);

    go_back_to_menu();
}


void matrix_multiplication(MATRICES *m)
{
    system("cls");

    print_header("MATRIX MULTIPLICATION", CURRENT_COLOR);

    printf("\n%sCreating Matrix A:%s\n", CURRENT_COLOR, RESET); // first matrix
    create_matrix(m);

    if (m->count != 1)
    {
        print_error("Failed to create Matrix A.\n");
        free_matrices(m);
        go_back_to_menu();
        return;
    }

    printf("\n%sCreating Matrix B:%s\n", CURRENT_COLOR, RESET); // second matrix
    create_matrix(m);

    if (m->count != 2)
    {
        print_error("Failed to create Matrix B.\n");
        free_matrices(m);
        go_back_to_menu();
        return;
    }

    int rowA = m->matrix[0].rows;
    int colA = m->matrix[0].columns;

    int rowB = m->matrix[1].rows;
    int colB = m->matrix[1].columns;

    // VALIDATION
    if (colA != rowB)
    {
        print_error("\nMatrix multiplication is not possible!\n");
        print_error("Columns of A must equal rows of B.\n");

        free_matrices(m);
        go_back_to_menu();
        return;
    }

    // Initialize resultant matrix
    create_resultantmatrix(m, rowA, colB);

    if (m->resultant == NULL)
    {
        free_matrices(m);
        go_back_to_menu();
        return;
    }

    for (int i = 0; i < rowA; i++)
    {
        for (int j = 0; j < colB; j++)
        {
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
    print_header("RESULT", CURRENT_COLOR);

    display_matrices(m, ORIGINAL, 0, 0);

    printf("\n\n");

    print_separator("PRODUCT", CURRENT_COLOR);
    display_matrices(m, RESULTANT, m->matrix[0].rows, m->matrix[1].columns);

    go_back_to_menu();
}





int menu_UI()
{
    int choice;

    system("cls");

    printf("\n");
    printf("==========================================================================================================================================\n");
    printf("\n");
    printf(" %s███╗   ███╗ █████╗ ████████╗██████╗ ██╗██╗  ██╗     ██████╗ █████╗ ██╗      ██████╗██╗   ██╗██╗      █████╗ ████████╗ ██████╗ ██████╗ %s  \n", GREEN, RESET);
    printf(" %s████╗ ████║██╔══██╗╚══██╔══╝██╔══██╗██║╚██╗██╔╝    ██╔════╝██╔══██╗██║     ██╔════╝██║   ██║██║     ██╔══██╗╚══██╔══╝██╔═══██╗██╔══██╗%s  \n", GREEN, RESET);
    printf(" %s██╔████╔██║███████║   ██║   ██████╔╝██║ ╚███╔╝     ██║     ███████║██║     ██║     ██║   ██║██║     ███████║   ██║   ██║   ██║██████╔╝%s   \n", GREEN, RESET);
    printf(" %s██║╚██╔╝██║██╔══██║   ██║   ██╔══██╗██║ ██╔██╗     ██║     ██╔══██║██║     ██║     ██║   ██║██║     ██╔══██║   ██║   ██║   ██║██╔══██╗%s   \n", GREEN, RESET);
    printf(" %s██║ ╚═╝ ██║██║  ██║   ██║   ██║  ██║██║██╔╝ ██╗    ╚██████╗██║  ██║███████╗╚██████╗╚██████╔╝███████╗██║  ██║   ██║   ╚██████╔╝██║  ██║%s  \n", GREEN, RESET);
    printf(" %s╚═╝     ╚═╝╚═╝  ╚═╝   ╚═╝   ╚═╝  ╚═╝╚═╝╚═╝  ╚═╝     ╚═════╝╚═╝  ╚═╝╚══════╝ ╚═════╝ ╚═════╝ ╚══════╝╚═╝  ╚═╝   ╚═╝    ╚═════╝ ╚═╝  ╚═╝%s  \n", GREEN, RESET);
    printf("\n");
    printf("%s%s                                                     MATRIX OPERATIONS SYSTEM                  %s\n", BOLD, GREEN, RESET);
    printf("\n");
    printf("==========================================================================================================================================\n");

    printf("\n");
    printf("%s%s                                                           MAIN MENU                        %s\n", BOLD, GREEN, RESET);
    printf("\n");

    printf("%s                                                   [1]  Scalar Multiplication                %s\n\n", GREEN, RESET);
    printf("%s                                                   [2]  Matrix Addition                      %s\n\n", GREEN, RESET);
    printf("%s                                                   [3]  Matrix Subtraction                  %s \n\n", GREEN, RESET);
    printf("%s                                                   [4]  Matrix Multiplication                %s\n", GREEN, RESET);

    printf("\n");
    printf("------------------------------------------------------------------------------------------------------------------------------------------\n");
    printf("\n");

    printf("%s                                                   [0]  Exit Program                         %s\n", GREEN, RESET);

    printf("\n");
    printf("==========================================================================================================================================\n");

    printf("\n%s%s                                                   Enter your choice: %s", BOLD, GREEN, RESET);
    scanf("%d", &choice);
    clear_input_buffer();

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
        case 1:
            CURRENT_COLOR = YELLOW;
            free_matrices(m);
            scalar_multiplication(m);
            break;

        case 2:
            CURRENT_COLOR = CYAN;
            free_matrices(m);
            matrix_addition(m);
            break;

        case 3:
            CURRENT_COLOR = BLUE;
            free_matrices(m);
            matrix_subtraction(m);
            break;

        case 4:
            CURRENT_COLOR = MAGENTA;
            free_matrices(m);
            matrix_multiplication(m);
            break;

        case 0:
            printf("Exiting program...\n");
            return;

        default:
            printf("%sInvalid choice!%s\n", RED, RESET);
        }
    }
}





int main()
{
    system("chcp 65001 > nul");
    MATRICES m = {0};

    menu_process(&m);

    free_matrices(&m);

    return 0;
}
