#include <iostream>
#include "skyrim.h"

using namespace std;

// ==================== MLL bahan dan efek ====================
adrEffect createEffect(string nama) {
    adrEffect effect = new Effect;
    effect->nama = nama;
    effect->discovered = false;
    effect->next = NULL;
    return effect;
}

adrIngredient createIngredient(int id, string nama, int qty) {
    adrIngredient ingredient = new Ingredient;
    ingredient->id = id;
    ingredient->nama = nama;
    ingredient->qty = qty;
    ingredient->firstEffect = NULL;
    ingredient->next = NULL;
    return ingredient;
}

// ===== Insert Last =====
void insertEffect(adrIngredient ingredient, adrEffect effect) {
    int jumlah = 0;
    adrEffect last = NULL;
    for (adrEffect P = ingredient->firstEffect; P != NULL; P = P->next) {
        jumlah++;
        last = P;
    }

    if (jumlah >= MAX_EFFECT) {
        delete effect;
        return;
    }

    effect->next = NULL;
    if (last == NULL) {
        ingredient->firstEffect = effect;
    } else {
        last->next = effect;
    } 
}

// ===== Insert Last =====
void insertIngredient(adrIngredient& head, adrIngredient baru) {
    baru->next = NULL;
    if (head == NULL) {
        head = baru;
        return;
    }

    adrIngredient P = head;
    while (P->next != NULL) {
        P = P->next;
    }
    P->next = baru;
}

adrIngredient findIngredient(adrIngredient head, int id) {
    adrIngredient P = head;

    while (P != NULL && P->id != id) {
        P = P->next;
    }
    return P;
}

bool tambahStok(adrIngredient head, int id, int jumlah) {
    adrIngredient ingredient = findIngredient(head, id);
    
    if (ingredient == NULL || jumlah <= 0) {
        return false;
    }

    ingredient->qty += jumlah;
    return true;
}

// ==== Delete After =====
void deleteIngredient(adrIngredient& head, int id) {
    adrIngredient prev = NULL, P = head;
    
    while (P != NULL && P->id != id) {
        prev = P;
        P = P->next;
    }

    if (P == NULL) {
        return;
    }
    
    if (prev == NULL) {
        head = P->next;
    } else {
        prev->next = P->next;
    }

    adrEffect effect = P->firstEffect;
    while (effect != NULL) {
        adrEffect hapus = effect;
        effect = effect->next;
        delete hapus;
    }

    delete P;
}

void showIngredients(adrIngredient head) {
    cout << "----- DAFTAR BAHAN -----" << endl;
    if (head == NULL) {
        cout << "Belum ada bahan." << endl;
        return;
    }

    for (adrIngredient P = head; P != NULL; P = P->next) {
        cout << P->id << ". " << P->nama << " (Qty: " << P->qty << ")" << endl;
        cout << "   Efek: ";
        
        for (adrEffect effect = P->firstEffect; effect != NULL; effect = effect->next) {
            if (effect->discovered) {
                cout << effect->nama;
            } else {
                cout << "???";
            }

            if (effect->next != NULL) {
                cout << ", ";
            }
        }
        cout << endl;
    }
}

void tambahBahan(Game& g, int id, string nama, int qty, string e1, string e2, string e3, string e4) {
    adrIngredient ingredient = createIngredient(id, nama, qty);
    insertEffect(ingredient, createEffect(e1));
    insertEffect(ingredient, createEffect(e2));
    insertEffect(ingredient, createEffect(e3));
    insertEffect(ingredient, createEffect(e4));
    insertIngredient(g.ingredients, ingredient);
}

void initIngredients(Game& g) {
    g.ingredients = NULL;
    tambahBahan(g, 1, "Blue Mountain Flower", 3,
                "Restore Health", "Fortify Conjuration", "Fortify Health", "Damage Magicka Regen");
    tambahBahan(g, 2, "Wheat", 3,
                "Restore Health", "Fortify Health", "Damage Stamina Regen", "Lingering Damage Magicka");
    tambahBahan(g, 3, "Blisterwort", 3,
                "Damage Stamina", "Frenzy", "Restore Health", "Fortify Smithing");
    tambahBahan(g, 4, "Blue Butterfly Wing", 2,
                "Damage Stamina", "Fortify Conjuration", "Damage Magicka Regen", "Fortify Enchanting");
    tambahBahan(g, 5, "Giant's Toe", 2,
                "Damage Stamina", "Fortify Health", "Fortify Carry Weight", "Damage Stamina Regen");
    tambahBahan(g, 6, "Purple Mountain Flower", 2,
                "Restore Stamina", "Fortify Sneak", "Lingering Damage Magicka", "Resist Frost");
}
// =================================================================================================


// ==================== SLL potion ====================
adrPotion createPotion(int id, string efek[], int jumlah) {
    adrPotion potion = new Potion;
    potion->id = id;
    potion->nama = "";
    potion->effectCount = 0;

    for (int i = 0; i < jumlah && i < MAX_EFFECT; i++) {
        potion->effects[i] = efek[i];
        potion->effectCount++;
        if (i > 0) {
            potion->nama += " & ";
        }
        potion->nama += efek[i];
    }

    potion->next = NULL;
    return potion;
}

// ===== Insert Last =====
void insertPotion(adrPotion& head, adrPotion baru) {
    baru->next = NULL;
    if (head == NULL) {
        head = baru;
        return;
    }

    adrPotion potion = head;
    while (potion->next != NULL) {
        potion = potion->next;
    }

    potion->next = baru;
}

adrPotion findPotion(adrPotion head, int id) {
    adrPotion potion = head;
    while (potion != NULL && potion->id != id) {
        potion = potion->next;
    }

    return potion;
}

// ===== Delete After =====
void deletePotion(adrPotion& head, int id) {
    adrPotion prev = NULL, P = head;
    while (P != NULL && P->id != id) {
        prev = P;
        P = P->next;
    }
    
    if (P == NULL) {
        return;
    }
    
    if (prev == NULL) {
        head = P->next;
    } else {
        prev->next = P->next;
    }

    delete P;
}

void showPotions(adrPotion head) {
    int jumlah = 0;
    for (adrPotion P = head; P != NULL; P = P->next) {
        jumlah++;
    }

    cout << "----- DAFTAR POTION (" << jumlah << ") -----" << endl;
    if (jumlah == 0) {
        cout << "Belum ada potion." << endl;
        return;
    }

    for (adrPotion P = head; P != NULL; P = P->next) {
        cout << "#" << P->id << " Potion of " << P->nama << endl;
    }
}
// =================================================================================================


// ==================== Subprogram Alchemy Lab ====================
int findSharedEffects(adrIngredient a, adrIngredient b, string hasil[]) {
    int n = 0;
    for (adrEffect effectA = a->firstEffect; effectA != NULL; effectA = effectA->next) {
        for (adrEffect effectB = b->firstEffect; effectB != NULL; effectB = effectB->next) {
            if (effectA->nama == effectB->nama && n < MAX_EFFECT) {
                hasil[n] = effectA->nama;
                n++;
                break;
            }
        }
    }

    return n;
}

void discoverEffect(adrIngredient ingredient, string namaEfek) {
    for (adrEffect effect = ingredient->firstEffect; effect != NULL; effect = effect->next) {
        if (effect->nama == namaEfek) {
            effect->discovered = true;
            return;
        }
    }
}

bool brewPotion(Game& g, int idA, int idB) {
    if (idA == idB) {
        cout << "Pilih dua bahan yang berbeda." << endl;
        return false;
    }

    adrIngredient a = findIngredient(g.ingredients, idA);
    adrIngredient b = findIngredient(g.ingredients, idB);
    if (a == NULL || b == NULL) {
        cout << "Bahan tidak ditemukan." << endl;
        return false;
    }

    if (a->qty < 1 || b->qty < 1) {
        cout << "Stok bahan habis." << endl;
        return false;
    }

    string hasil[MAX_EFFECT];
    int n = findSharedEffects(a, b, hasil);
    if (n == 0) {
        cout << "----- RACIK GAGAL -----" << endl;
        cout << a->nama << " + " << b->nama << " tidak punya efek yang sama." << endl;
        cout << "Stok tidak berkurang." << endl;
        return false;
    }

    int qtyA = a->qty, qtyB = b->qty;
    a->qty = a->qty - 1;
    b->qty = b->qty - 1;

    adrPotion potion = createPotion(g.nextPotionId, hasil, n);
    g.nextPotionId++;
    insertPotion(g.potions, potion);

    for (int i = 0; i < n; i++) {
        discoverEffect(a, hasil[i]);
        discoverEffect(b, hasil[i]);
    }

    cout << "----- RACIK BERHASIL -----" << endl;
    cout << "Bahan       : " << a->nama << " + " << b->nama << endl;
    cout << "Efek sama   : ";
    for (int i = 0; i < n; i++) {
        cout << hasil[i];
        if (i < n - 1) {
            cout << ", ";
        }
    }

    cout << endl;

    cout << "Potion baru : #" << potion->id << " Potion of " << potion->nama << endl;
    cout << "Stok        : " << a->nama << " " << qtyA << " -> " << a->qty << " | " << b->nama << " " << qtyB << " -> " << b->qty << endl;

    if (!g.brewDone) {
        g.brewDone = true;
        cout << "Racik Potion selesai!" << endl;
    }

    return true;
}
// =================================================================================================


