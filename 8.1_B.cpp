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

    ifstream file("8_1_B.txt", ios::in);

    Military* soldier = new Military[5];
    int k = 0;
    while (k < 5) {
        for(int i = 0; i < 5; i++) {
            file >> soldier[i].last_name >> soldier[i].first_name >> soldier[i].patronymic;
            for (int j = 0; j < 8; j++) {
                file >> soldier[i].address[j];
            }
            file >> soldier[i].nationality;
            for (int j = 0; j < 3; j++) {
                file >> soldier[i].b_date[j];
            }
            file >> soldier[i].position >> soldier[i].rank;
        }
        k++;
    }
    file.close();

    for(int i = 0; i < 5; i++) {
        if (soldier[i].rank == "лейтенант") {
            cout << "Фамилия: " << soldier[i].last_name << endl;
            cout << "Имя: " << soldier[i].first_name << endl;
            cout << "Отчество: " << soldier[i].patronymic << endl;
            cout << "Адрес: ";
            for (int j = 0; j < 8; j++) {
                cout << soldier[i].address[j] << " ";
            }
            cout << endl;
            cout << "Национальность: " << soldier[i].nationality << endl;
            cout << "Дата рождения: ";
            for (int j = 0; j < 3; j++) {
                cout << soldier[i].b_date[j] << " ";
            }
            cout << endl;
            cout << "Должность: " << soldier[i].position << endl;
            cout << "Звание: " << soldier[i].rank << endl;
            cout << endl;
        }
    }

    return 0;
}