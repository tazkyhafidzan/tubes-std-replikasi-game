#include <iostream>
#include "skyrim.h"

using namespace std;

int main() {
    Game g;
    initWorld(g);

    showCurrentOptions(g);                               // di root: daftar kota
    cout << "Anak ke-3 root: " << getChildAt(g.root, 3)->nama << endl;
    cout << "Anak ke-9 root: " << (getChildAt(g.root, 9) == NULL ? "tidak ada" : "ada") << endl;

    cout << endl << "travelTo Whiterun: " << (travelTo(g, "Whiterun") ? "berhasil" : "gagal") << endl;
    showCurrentOptions(g);
    cout << "travelTo Riften dari Whiterun: " << (travelTo(g, "Riften") ? "berhasil" : "gagal") << endl;

    travelTo(g, "The Bannered Mare");
    cout << endl << "Lokasi: " << pathLoc(g.current)
         << " | bisa racik: " << (canBrewHere(g) ? "ya" : "tidak") << endl;
    showCurrentOptions(g);                               // tempat tidak punya anak
    goBack(g);

    travelTo(g, "Arcadia's Cauldron");
    cout << "Lokasi: " << pathLoc(g.current)
         << " | bisa racik: " << (canBrewHere(g) ? "ya" : "tidak") << endl;

    goBack(g);
    goBack(g);
    cout << "Setelah dua kali goBack: " << g.current->nama << endl;
    cout << "goBack dari root: " << (goBack(g) ? "berhasil" : "gagal") << endl;

    cout << endl << "----- ALCHEMY LAB DI SKYRIM -----" << endl;
    int total = findAllAlchemyLabs(g.root, 1);
    cout << "Total: " << total << " lokasi" << endl;

    return 0;
}