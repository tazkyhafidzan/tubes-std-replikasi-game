#ifndef SKYRIM_H
#define SKYRIM_H

#include <string>
using namespace std;

// ===== Alias =====
typedef struct LocNode *adrLocNode;
typedef struct Effect *adrEffect;
typedef struct Ingredient *adrIngredient;
typedef struct Potion *adrPotion;

// ===== Konstanta =====
const int MAX_EFFECT = 4;
const int TIPE_ROOT   = 0;
const int TIPE_KOTA   = 1;
const int TIPE_TEMPAT = 2;

// ===== Tipe bentukan: Tree lokasi =====
struct LocNode {
    int id;
    string nama;
    int tipe;
    bool hasAlchemyLab;
    adrLocNode firstChild, nextSibling, parent;
};

// ===== Tipe bentukan: MLL bahan -> efek =====
struct Effect {
    string nama;
    bool discovered;
    adrEffect next;
};

struct Ingredient {
    int id;
    string nama;
    int qty;
    adrEffect firstEffect;
    adrIngredient next;
};

// ===== Tipe bentukan: SLL potion =====
struct Potion {
    int id;
    string nama;
    string effects[MAX_EFFECT];
    int effectCount;
    adrPotion next;
};

// ===== Keadaan seluruh permainan =====
struct Game {
    adrLocNode root;
    adrLocNode current;
    adrIngredient ingredients;
    adrPotion potions;
    int nextPotionId;
    bool brewDone;
};

// ===== MLL: bahan dan efek =====
adrEffect createEffect(string nama);
adrIngredient createIngredient(int id, string nama, int qty);
void insertEffect(adrIngredient bahan, adrEffect e);
void insertIngredient(adrIngredient& head, adrIngredient baru);
adrIngredient findIngredient(adrIngredient head, int id);
void deleteIngredient(adrIngredient& head, int id);
void showIngredients(adrIngredient head);
bool tambahStok(adrIngredient head, int id, int jumlah);
void tambahBahan(Game& g, int id, string nama, int qty, string e1, string e2, string e3, string e4);
void initIngredients(Game& g);

// ===== SLL: potion =====
adrPotion createPotion(int id, string efek[], int jumlah);
void insertPotion(adrPotion& head, adrPotion baru);
adrPotion findPotion(adrPotion head, int id);
void deletePotion(adrPotion& head, int id);
void showPotions(adrPotion head);

// ===== Tree: lokasi =====
adrLocNode createLoc(int id, string nama, int tipe, bool hasLab);
void insertChild(adrLocNode parent, adrLocNode child);
adrLocNode searchLoc(adrLocNode root, string nama);
void showTree(adrLocNode node, int depth);
void initWorld(Game& g);

// ===== Subprogram navigasi =====
adrLocNode getChildAt(adrLocNode parent, int urutan);
bool travelTo(Game& g, string nama);
bool goBack(Game& g);
void showCurrentOptions(const Game& g);
int findAllAlchemyLabs(adrLocNode node, int mulai);
string pathLoc(adrLocNode node);

// ===== Subprogram Alchemy =====
bool canBrewHere(const Game& g);
int findSharedEffects(adrIngredient a, adrIngredient b, string hasil[]);
void discoverEffect(adrIngredient bahan, string namaEfek);
bool brewPotion(Game& g, int idA, int idB);
bool usePotion(Game& g, int idPotion);

// ===== Inisialisasi =====
void initGame(Game& g);
int bacaAngka();


#endif