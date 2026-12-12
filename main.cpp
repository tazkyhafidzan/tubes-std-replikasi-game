#include <iostream>
#include "skyrim.h"

using namespace std;

int main() {
    adrPotion potions = NULL;
    showPotions(potions);                       // daftar kosong

    string e1[] = {"Restore Health"};
    string e2[] = {"Restore Health", "Fortify Health"};
    insertPotion(potions, createPotion(1, e1, 1));
    insertPotion(potions, createPotion(2, e2, 2));
    insertPotion(potions, createPotion(3, e1, 1));
    showPotions(potions);

    adrPotion f = findPotion(potions, 2);
    cout << "Cari #2 : " << (f != NULL ? f->nama : "tidak ada") << endl;
    f = findPotion(potions, 99);
    cout << "Cari #99: " << (f != NULL ? f->nama : "tidak ada") << endl;

    deletePotion(potions, 2);                   // node tengah
    showPotions(potions);
    deletePotion(potions, 1);                   // node pertama
    showPotions(potions);
    deletePotion(potions, 3);                   // node terakhir sekaligus satu-satunya
    showPotions(potions);
    deletePotion(potions, 3);                   // daftar kosong, tidak boleh crash
    showPotions(potions); 

    return 0;
}