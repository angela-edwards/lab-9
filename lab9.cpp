// Matrix Operations Program
// loads, prints, adds, multiplies, swaps, and updates matrices

#include <iostream>  // input/output
#include <vector> // vector containers
#include <fstream>  // file i/o operations
#include <iomanip>  // format output
using namespace std;  // no need for std:: before commands

// function prototypes
void printMatrix(const vector<vector<int>>& matrix);
vector<vector<int>> loadMatrixFromFile(string filename, vector<vector<int>>& A, vector<vector<int>>& B, int& N);
vector<vector<int>> addMatrices(const vector<vector<int>>& A, const vector<vector<int>>& B);
vector<vector<int>> multiplyMatrices(const vector<vector<int>>& A, const vector<vector<int>>& B);
void diagonalSums(const vector<vector<int>>& matrix);
void swapRows(vector<vector<int>>& matrix, int row1, int row2);
void swapColumns(vector<vector<int>>& matrix, int col1, int col2);
void updateElement(vector<vector<int>>& matrix, int row, int col, int newValue);

// main function
int main() {
    vector<vector<int>> A, B;  // declares 2 variables
    int N;  // variable for matrix size (N x N)
    
    string filename;  // store file name
    cout << "enter the input filename: ";  // asks user for file name
    cin >> filename;  // read file name

    loadMatrixFromFile(filename, A, B, N);   // load matrices from file

    cout << "\nMatrix A:\n";
    printMatrix(A);

    cout << "\nMatrix B: \n";
    printMatrix(B);

    // add matrices and print result
    cout << "\nMatrix A + B:\n";
    vector<vector<int>> sum = addMatrices(A, B);
    printMatrix(sum);

    // multiply matrices and print result
    cout << "\nMatrix A x B:\n";
    vector<vector<int>> product = multiplyMatrices(A, B);
    printMatrix(product);

    // find and print diagonal sums for matrix A
    cout << "\ndiagonal sums of Matrix A:\n";
    diagonalSums(A);

    // asks user for 2 row indices and swaps them in matrix A
    int r1, r2;
    cout << "\nenter two row indices to swap in Matrix A (0 to " << N - 1 << "): ";
    cin >> r1 >> r2;
    swapRows(A, r1, r2);
    printMatrix(A);

    // asks user for 2 column indices and swaps them in matrix A
    int c1, c2;
    cout << "\nenter two column indices to swap in Matrix A (0 to )" << N - 1 << "): ";
    cin >> c1 >> c2;
    swapColumns(A, c1, c2);
    printMatrix(A);

    // asks user for row, col, and new value to update matrix A
    int row, col, val;
    cout << "\nenter row index, column index, and new value to update in Matrix A: ";
    cin >> row >> col >> val;
    updateElement(A, row, col, val);
    printMatrix(A);

    return 0;  // end main
}

// prints matrix
void printMatrix(const vector<vector<int>>& matrix) {
    for (auto& row : matrix) {  // loop through each row
        for (auto& elem : row) {  // loop through each element in row
            cout << setw(4) << elem;  // print each element with width of 4
        }
        cout << endl;  // new line after each row
    }
}

// load matrices from file
vector<vector<int>> loadMatrixFromFile(string filename, vector<vector<int>>& A, vector<vector<int>>& B, int& N) {
    ifstream file(filename);  // open file
    if (!file) {
        cerr << "error: could not open file." << filename << endl;
        exit(1);
    }

    file >> N;

    // resize matrices A and B to be N x N
    A.resize(N, vector<int>(N));
    B.resize(N, vector<int>(N));

    // read matrix A
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            file >> A[i][j];

    // read matrix B
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            file >> B[i][j];

    file.close();
    return A;
}

// add two matrices
vector<vector<int>> addMatrices(const vector<vector<int>>& A, const vector<vector<int>>& B) {
    int N = A.size();  // get matrix size
    vector<vector<int>> result(N, vector<int>(N));  // create result matrix with zeroes

    // add elements from A and B
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            result[i][j] = A[i][j] + B[i][j];

    return result;  // return sum matrix
}

// multiply two matrices
vector<vector<int>> multiplyMatrices(const vector<vector<int>>& A, const vector<vector<int>>& B) {
    int N = A.size();
    vector<vector<int>> result(N, vector<int>(N, 0));

    for (int i = 0; i < N; i++)  // each row of A
        for (int j = 0; j < N; j++)   // each row of B
            for (int k = 0; k < N; k++)   // each element in row/col
                result[i][j] += A[i][k] * B[k][j];

    return result;
}

// diagonal sums
void diagonalSums(const vector<vector<int>>& matrix) {
    int N = matrix.size();
    int mainSum = 0, secondarySum = 0;
    
    for (int i = 0; i < N; i++) {
        mainSum += matrix[i][i];  // main diagonal (top-left to bottom-right)
        secondarySum += matrix[i][N - 1 - i];  // secondary diagonal (top-right to bottom-left)
    }

    cout << "main diagonal sum: " << mainSum << endl;
    cout << "secondary diagonal sum: " << secondarySum << endl;
}

// swap two rows
void swapRows(vector<vector<int>>& matrix, int row1, int row2) {
    int N = matrix.size();
    if (row1 >= 0 && row1 < N && row2 >= 0 && row2 < N) {
        swap(matrix[row1], matrix[row2]);  // use swap function
    } else {
        cout << "invalid row indices\n";
    }
}

// swap two columns
void swapColumns(vector<vector<int>>& matrix, int col1, int col2) {
    int N = matrix.size();
    if (col1 >= 0 && col1 < N && col2 >= 0 && col2 < N) {
        for (int i = 0; i < N; i++)
            swap(matrix[i][col1], matrix[i][col2]);
    } else {
        cout << "invalid column indices\n";
    }
}

// update specific matrix element
void updateElement(vector<vector<int>>& matrix, int row, int col, int newValue) {
    int N = matrix.size();
    if (row >= 0 && row < N && col >= 0 && col < N) {
        matrix[row][col] = newValue;  // replace with new value
    } else {
        cout << "invalid indices\n";
    }
}