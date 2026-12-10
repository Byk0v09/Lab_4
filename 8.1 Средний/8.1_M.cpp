#include <iostream>
#include <fstream>
using namespace std;

int main() {

    double first, last;

    // ввод
    ifstream fin("8.1_M.txt", ios::in);
    fin >> first;
    while (!fin.eof()) {
        fin >> last;
    }
    fin.close();

    // вывод
    ofstream fout("output.txt", ios::out | ios::trunc);
    fout << first - last;
    fout.close();

    return 0;
}