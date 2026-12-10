#include <iostream>
#include <fstream>
#include <cstring>

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian"); // Для правильного отображения в консоли

    char a[20] = {0};
    cin >> a; 
    ofstream fout("8.2_M.dat", ios::binary | ios::trunc);
    fout.write((char*)a, sizeof(a));
    fout.close();

    char b[20] = {0};

    ifstream fin("8.2_M.dat", ios::binary);
    fin.read((char*)b, sizeof(b));
    fin.close();


    for (int i = 0; i < 20; i++) {
        if (b[i] == 'ф' || b[i] == 'Ф') {
            b[i] = 'д'; 
        }
    }

    cout << b << endl;

    return 0;
}