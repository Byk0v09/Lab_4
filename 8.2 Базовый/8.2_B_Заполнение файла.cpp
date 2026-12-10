#include <iostream>
#include <fstream>
using namespace std;

struct Computer { 
     char name[50]; 
     double cpu; 
     int ram; 
     int hdd; 
     char monitor[20]; 
     int monitor_size; 
     double cost; 
}; 

int main() {

    // ввод
    ifstream fin("8.2_B.txt", ios::in);
    ofstream fout("8.2_B.dat", ios::binary);

    for (int i = 0; i < 3; i++){
        Computer computer = {0};
        fin >> computer.name;
        fin >> computer.cpu;
        fin >> computer.ram;
        fin >> computer.hdd;
        fin >> computer.monitor;
        fin >> computer.monitor_size;
        fin >> computer.cost;

        fout.write((char *)&computer, sizeof(Computer));
    }

    fin.close();
    fout.close();

    return 0;
}