#include <iostream>
#include <fstream>
#include <cstdlib>
#include <windows.h> 

void read_universe(const char* filename, char**& universe, int& rows, int& cols) 
{
    std::ifstream fin(filename);
    if (!fin) 
    {
        std::cerr << "Error: Failed to open file " << filename << std::endl;
        exit(1);
    }

    fin >> rows >> cols;

    universe = new char* [rows];
    for (int i = 0; i < rows; i++) 
    {
        universe[i] = new char[cols];
        for (int j = 0; j < cols; j++) universe[i][j] = '-';
    }

    int r, c;
    while (fin >> r >> c) 
    {
        if (r >= 0 && r < rows && c >= 0 && c < cols)
            universe[r][c] = '*';
    }
}

int count_live_neighbors(char** universe, int rows, int cols, int i, int j) 
{
    int count = 0;
    for (int di = -1; di <= 1; ++di) 
    {
        for (int dj = -1; dj <= 1; ++dj) 
        {
            if (di == 0 && dj == 0) continue;
            int ni = i + di;
            int nj = j + dj;
            if (ni >= 0 && ni < rows && nj >= 0 && nj < cols && universe[ni][nj] == '*')
                count++;
        }
    }
    return count;
}

char** next_generation(char** universe, int rows, int cols) 
{
    char** next = new char* [rows];
    for (int i = 0; i < rows; i++) 
    {
        next[i] = new char[cols];
        for (int j = 0; j < cols; j++) 
        {
            int neighbors = count_live_neighbors(universe, rows, cols, i, j);
            if (universe[i][j] == '*' && (neighbors == 2 || neighbors == 3))
                next[i][j] = '*';
            else if (universe[i][j] == '-' && neighbors == 3)
                next[i][j] = '*';
            else
                next[i][j] = '-';
        }
    }
    return next;
}

bool is_empty(char** universe, int rows, int cols) 
{
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            if (universe[i][j] == '*') return false;
    return true;
}

bool is_stable(char** prev, char** curr, int rows, int cols) 
{
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            if (prev[i][j] != curr[i][j]) return false;
    return true;
}

void print_universe(char** universe, int rows, int cols, int generation) 
{
    system("cls");
    std::cout << "Generation: " << generation << "\n";
    int live_count = 0;
    for (int i = 0; i < rows; i++) 
    {
        for (int j = 0; j < cols; j++) 
        {
            std::cout << universe[i][j] << ' ';
            if (universe[i][j] == '*') live_count++;
        }
        std::cout << "\n";
    }
    std::cout << "Living cells: " << live_count << "\n";
    Sleep(1000);
}

void delete_universe(char** universe, int rows) 
{
    for (int i = 0; i < rows; i++)
        delete[] universe[i];
    delete[] universe;
}

int main() 
{
    char** universe;
    char** previous = nullptr;
    int rows, cols;
    int generation = 1;

    read_universe("input.txt", universe, rows, cols);

    while (true) 
    {
        print_universe(universe, rows, cols, generation);

        if (is_empty(universe, rows, cols)) 
        {
            std::cout << "All cells are dead. Game over.\n";
            break;
        }

        if (previous != nullptr && is_stable(previous, universe, rows, cols)) 
        {
            std::cout << "The configuration has stabilized. Game over.\n";
            break;
        }

        char** next = next_generation(universe, rows, cols);

        if (previous != nullptr) delete_universe(previous, rows);
        previous = universe;
        universe = next;
        generation++;
    }

    delete_universe(universe, rows);
    if (previous != nullptr) delete_universe(previous, rows);

    return EXIT_SUCCESS;
}