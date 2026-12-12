#include <iostream>
#include "skyrim.h"

using namespace std;

int main() {
    Game g;
    g.root = NULL; g.current = NULL; g.potions = NULL;
    g.nextPotionId = 1; g.brewDone = false;
    initIngredients(g);

    cout << "[1] Wheat + Blisterwort" << endl;
    brewPotion(g, 2, 3);
    cout << endl << "[2] Blue Mountain Flower + Wheat" << endl;
    brewPotion(g, 1, 2);
    cout << endl << "[3] Wheat + Blue Butterfly Wing" << endl;
    brewPotion(g, 2, 4);
    cout << endl << "[4] Bahan sama" << endl;
    brewPotion(g, 2, 2);
    cout << endl << "[5] Id tidak ada" << endl;
    brewPotion(g, 2, 99);
    cout << endl << "[6] Wheat + Purple Mountain Flower" << endl;
    brewPotion(g, 2, 6);
    cout << endl << "[7] Wheat lagi (stok habis)" << endl;
    brewPotion(g, 2, 6);

    cout << endl;
    showPotions(g.potions);
    cout << endl;
    showIngredients(g.ingredients);

    return 0;
}