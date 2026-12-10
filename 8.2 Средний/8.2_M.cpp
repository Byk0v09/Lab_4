#include <iostream>
#include <fstream>
using namespace std;

int main() {

    char a[20] = {0}; 
    cin >> a;
    ofstream fout("8.2_M.dat", ios::binary | ios::trunc);

    for (int i = 0; i < 3; i++){
        fout.write((char *)&a, sizeof(a));
    }

    fout.close();

    return 0;
}