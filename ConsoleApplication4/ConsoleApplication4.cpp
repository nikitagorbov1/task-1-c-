#include <iostream>
#include <new>
#include <windows.h> 

void inputMatrix(int** matrix, int rows, int cols) {
    std::cout << "Введите элементы матрицы (" << rows << " x " << cols << "):\n";
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            std::cout << "Элемент [" << i << "][" << j << "]: ";
            std::cin >> matrix[i][j];
        }
    }
}


void computeRowSums(int** matrix, int rows, int cols, int* sums) {
    for (int i = 0; i < rows; ++i) {
        sums[i] = 0;
        for (int j = 0; j < cols; ++j) {
            sums[i] += matrix[i][j];
        }
    }
}


void printResult(const int* sums, int rows) {
    std::cout << "\nВектор сумм элементов строк:\n";
    for (int i = 0; i < rows; ++i) {
        std::cout << "Строка " << i << ": " << sums[i] << "\n";
    }
}

int main() {
   
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int rows, cols;

    while (true) {
        std::cout << "Введите количество строк: ";
        std::cin >> rows;
        std::cout << "Введите количество столбцов: ";
        std::cin >> cols;

        if (rows > 0 && cols > 0) {
            break;
        }
        else {
            std::cout << "Ошибка: размеры должны быть положительными числами. Попробуйте снова.\n";
            if (std::cin.fail()) {
                std::cin.clear();
                std::cin.ignore(32767, '\n');
            }
        }
    }

    int** matrix = nullptr;
    int* sums = nullptr;

    try {
        matrix = new int* [rows];
        for (int i = 0; i < rows; ++i) {
            matrix[i] = new int[cols];
        }
        sums = new int[rows];
    }
    catch (const std::bad_alloc&) {
        std::cout << "Ошибка выделения памяти.\n";
        if (matrix) {
            for (int i = 0; i < rows; ++i) {
                delete[] matrix[i];
            }
            delete[] matrix;
        }
        return 1;
    }

    inputMatrix(matrix, rows, cols);
    computeRowSums(matrix, rows, cols, sums);
    printResult(sums, rows);

    for (int i = 0; i < rows; ++i) {
        delete[] matrix[i];
    }
    delete[] matrix;
    delete[] sums;

    return 0;
}