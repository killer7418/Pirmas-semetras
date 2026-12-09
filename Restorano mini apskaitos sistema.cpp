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

int main() {
    cout << fixed << setprecision(2);

    vector<menuItemType> menuList;
    if (!getData(menuList))
        return 1;

    showMenu(menuList);
    return 0;
}
