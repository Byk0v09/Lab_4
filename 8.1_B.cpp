#include <iostream>
#include <fstream>
#include <windows.h>
using namespace std;

struct Military {
    string last_name;
    string first_name;
    string patronymic;
    string address[8];
    string nationality;
    int b_date[3];
    string position;
    string rank;
};

int main() {

    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    // ввод
    ifstream fin("8_1_B.txt", ios::in);
    Military* soldier = new Military[5];
    int k = 0;
    while (k < 5) {
        for(int i = 0; i < 5; i++) {
            fin >> soldier[i].last_name >> soldier[i].first_name >> soldier[i].patronymic;
            for (int j = 0; j < 8; j++) {
                fin >> soldier[i].address[j];
            }
            fin >> soldier[i].nationality;
            for (int j = 0; j < 3; j++) {
                fin >> soldier[i].b_date[j];
            }
            fin >> soldier[i].position >> soldier[i].rank;
        }
        k++;
    }
    fin.close();

    // вывод
    ofstream fout("output.txt", ios::out | ios::trunc);
    for(int i = 0; i < 5; i++) {
        if (soldier[i].rank == "лейтенант") {
            fout << "Фамилия: " << soldier[i].last_name << endl;
            fout << "Имя: " << soldier[i].first_name << endl;
            fout << "Отчество: " << soldier[i].patronymic << endl;
            fout << "Адрес: ";
            for (int j = 0; j < 8; j++) {
                fout << soldier[i].address[j] << " ";
            }
            fout << endl;
            fout << "Национальность: " << soldier[i].nationality << endl;
            fout << "Дата рождения: ";
            for (int j = 0; j < 3; j++) {
                fout << soldier[i].b_date[j] << " ";
            }
            fout << endl;
            fout << "Должность: " << soldier[i].position << endl;
            fout << "Звание: " << soldier[i].rank << endl;
            fout << endl;
        }
    }
    fout.close();

    return 0;
}