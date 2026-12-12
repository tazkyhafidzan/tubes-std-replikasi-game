#include <iostream>
#include "skyrim.h"

using namespace std;

int main() {
    Game g;
    initWorld(g);
    showTree(g.root, 0);

    cout << endl;
    adrLocNode x = searchLoc(g.root, "Arcadia's Cauldron");
    if (x != NULL) cout << "Ketemu: " << x->nama << " (induk: " << x->parent->nama
                        << ", lab: " << (x->hasAlchemyLab ? "ya" : "tidak") << ")" << endl;

    x = searchLoc(g.root, "Riften");
    if (x != NULL) cout << "Ketemu: " << x->nama << " (induk: " << x->parent->nama << ")" << endl;

    x = searchLoc(g.root, "The Winking Skeever");     // anak terakhir kota kelima
    if (x != NULL) cout << "Ketemu: " << x->nama << " (induk: " << x->parent->nama << ")" << endl;

    x = searchLoc(g.root, "Dragonsreach");
    cout << "Cari Dragonsreach: " << (x == NULL ? "tidak ada" : "ada") << endl;
    cout << "Posisi awal: " << g.current->nama << endl;


    return 0;
}