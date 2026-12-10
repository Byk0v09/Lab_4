#include <iostream>
#include <fstream>
#include <windows.h>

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

    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    // ввод
    ifstream fin("8.2_B.dat", ios::binary);
    Computer computer[3];
    for (int i = 0; i < 3; i++){
        fin.read((char *)&computer[i], sizeof(Computer));
    }
    fin.close();

    double power = 0;
    for (int i = 0; i < 3; i++){
        if (computer[i].ram >= 2){
            power = max(power, computer[i].cpu);
        }
    }

    for (int i = 0; i < 3; i++){
        if (computer[i].cpu == power){
            cout << computer[i].name << endl;
            cout << computer[i].cpu << endl;
            cout << computer[i].ram << endl;
            cout << computer[i].hdd << endl;
            cout << computer[i].monitor << endl;
            cout << computer[i].monitor_size << endl;
            cout << computer[i].cost << endl;
        }
    }

    return 0;
}