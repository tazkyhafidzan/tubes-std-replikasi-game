#include <iostream>
#include "skyrim.h"

using namespace std;

int main() {
    Game g;
    initIngredients(g);
    showIngredients(g.ingredients);

    findIngredient(g.ingredients, 2)->firstEffect->discovered = true;
    cout << endl;
    showIngredients(g.ingredients);

    tambahStok(g.ingredients, 2, 2);
    cout << "\nQty Wheat sekarang: " << findIngredient(g.ingredients, 2)->qty << endl;
    cout << "Cari id 99: ";
    if (findIngredient(g.ingredients, 99) == NULL) {
        cout << "tidak ada" << endl;
    } else {
        cout << "ada" << endl;
    }

    deleteIngredient(g.ingredients, 1);
    deleteIngredient(g.ingredients, 6);
    deleteIngredient(g.ingredients, 99);
    cout << endl;
    showIngredients(g.ingredients);

    return 0;
}