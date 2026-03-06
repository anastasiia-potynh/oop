// 1.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
using namespace std;

class TablaDeJoc {
private:
    char tabla[3][3];
    int dim = 3;
public:
    // Constructor care initializeaza tabla de joc la crearea unei variabile de acest tip cu caracterul " "
    TablaDeJoc() {
        for (int i = 0; i < dim; i++) {
            for (int j = 0; j < dim; j++) {
                tabla[i][j] = ' ';
            }
        }
    }

    void Afisare() {
        system("cls");
        cout << "   1   2   3 \n";
        cout << "   __________\n";
        for (int i = 0; i < dim; i++) {
            cout << i + 1 << "  |";
            for (int j = 0; j < dim; j++) {
                cout << tabla[i][j] << " |";
            }
            cout << "\n";
            cout << "   __________\n";
        }
    }

    bool validareMutare(int linie, int col, char simbolJucator) {
        if (linie < 1 || linie > 3 || col < 1 || col > 3)
            return false;
        if (tabla[linie - 1][col - 1] == ' ') {
            tabla[linie - 1][col - 1] = simbolJucator;
            return true;
        }
        return false;
    }

    bool estePlina() {
        for (int i = 0; i < dim; i++)
            for (int j = 0; j < dim; j++) {
                if (tabla[i][j] == ' ')
                    return false;
            }
        return true;
    }

    bool existaCastigator() {
        // Verific daca pe o linie/coloana am acelasi simbol de 3 ori
        for (int i = 0; i < dim; i++) {
            if (tabla[i][0] != ' ' && tabla[i][0] == tabla[i][1] && tabla[i][1] == tabla[i][2])
                return true;
            if (tabla[0][i] != ' ' && tabla[0][i] == tabla[1][i] && tabla[1][i] == tabla[2][i])
                return true;
            // Verific diagonalele
            if (tabla[0][0] != ' ' && tabla[0][0] == tabla[1][1] && tabla[1][1] == tabla[2][2])
                return true;
            if (tabla[0][2] != ' ' && tabla[0][2] == tabla[1][1] && tabla[1][1] == tabla[2][0])
                return true;
        }
        return false;
    }
};

class jocXsi0 {
    TablaDeJoc tabla;
    char jucatorCurent; // Simbolul pentru jucatorul aflat la mutare

public:
    jocXsi0() {
        jucatorCurent = 'X';
    }

    void executaJoc() {
        int linie, col; // Declarare variabile pentru linie si coloana

        while (true) {
            tabla.Afisare();
            cout << "Jucatorul " << jucatorCurent << " e la mutare \n";
            cout << "Specificati pozitia in care vreti sa scrieti (linie si coloana): \n";
            cin >> linie >> col;

            if (!tabla.validareMutare(linie, col, jucatorCurent)) {
                cout << "Pozitie specificata invalida. Introduceti o alta pozitie \n";
                continue; // Reia iteratia curenta
            }

            if (tabla.existaCastigator()) {
                tabla.Afisare();
                cout << "Jucatorul " << jucatorCurent << " a castigat jocul! \n";
                return;
            }

            if (tabla.estePlina()) {
                tabla.Afisare();
                cout << "Jocul s-a terminat! \n";
                return;
            }

            // Schimbam jucatorul
            jucatorCurent = (jucatorCurent == 'X') ? 'O' : 'X';
        }
    }
};

int main() {
    jocXsi0 joc;
    joc.executaJoc();
    return 0;
}
