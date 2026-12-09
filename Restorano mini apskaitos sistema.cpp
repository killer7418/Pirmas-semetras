#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <vector>

using namespace std;

struct menuItemType {
    string menuItem;
    double menuPrice;
};

bool getData(vector<menuItemType> &menuList) {
    ifstream fin("meniu.txt");
    if (!fin) {
        cout << "Klaida: nepavyko atidaryti failo meniu.txt.\n";
        return false;
    }
    string antraste;
    getline(fin, antraste);

    menuItemType patiekalas;
    while (getline(fin, patiekalas.menuItem, ',') && fin >> patiekalas.menuPrice) {
        menuList.push_back(patiekalas);
        fin >> ws;
    }
    fin.close();
    return true;
}

void showMenu(vector<menuItemType> menuList) {
    cout << "PUSRYCIU MENIU\n";
    for (int i = 0; i < (int)menuList.size(); i++)
        cout << right << setw(2) << i + 1 << ". " << left << setw(40) << menuList[i].menuItem
             << right << setw(5) << menuList[i].menuPrice << " EUR\n";
    cout << "\nIveskite patiekalo numeri ir porciju skaiciu. Baigti - iveskite 0.\n";
}

void rasytiSaskaita(ostream &out, vector<menuItemType> menuList, vector<int> porcijos) {
    double tarpine = 0;
    out << fixed << setprecision(2);
    out << "Sveiki atvyke i restorana \"Rytine kava\"\n\n";
    for (int i = 0; i < (int)menuList.size(); i++) {
        if (porcijos[i] > 0) {
            double suma = porcijos[i] * menuList[i].menuPrice;
            tarpine += suma;
            out << left << setw(3) << porcijos[i] << setw(38) << menuList[i].menuItem
                << right << setw(6) << suma << " EUR\n";
        }
    }
    double mokesciai = tarpine * 0.21;
    out << "\n" << left << setw(41) << "Tarpine suma" << right << setw(6) << tarpine << " EUR\n";
    out << left << setw(41) << "Mokesciai (21%)" << right << setw(6) << mokesciai << " EUR\n";
    out << left << setw(41) << "Galutine suma" << right << setw(6) << tarpine + mokesciai << " EUR\n";
}

void printCheck(vector<menuItemType> menuList, vector<int> porcijos) {
    cout << "\n";
    rasytiSaskaita(cout, menuList, porcijos);

    ofstream fout("receipt.txt");
    rasytiSaskaita(fout, menuList, porcijos);
    fout.close();
    cout << "\nSaskaita issaugota faile receipt.txt.\n";
}

int main() {
    cout << fixed << setprecision(2);

    vector<menuItemType> menuList;
    if (!getData(menuList))
        return 1;

    showMenu(menuList);

    int n = menuList.size();
    vector<int> porcijos(n, 0);
    int nr, kiek;

    do {
        cout << "\nPatiekalo numeris (0 - baigti): ";
        cin >> nr;
        while (nr < 0 || nr > n) {
            cout << "Neteisingas patiekalo numeris. Iveskite skaiciu nuo 0 iki " << n << ": ";
            cin >> nr;
        }
        if (nr != 0) {
            cout << "Porciju skaicius: ";
            cin >> kiek;
            while (kiek <= 0) {
                cout << "Porciju skaicius turi buti teigiamas. Iveskite skaiciu nuo 1: ";
                cin >> kiek;
            }
            porcijos[nr - 1] += kiek;
        }
    } while (nr != 0);

    printCheck(menuList, porcijos);
    return 0;
}
