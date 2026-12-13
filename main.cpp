#include <iostream>
#include "skyrim.h"

using namespace std;

int main() {
    Game g;
    initGame(g);

    int pilihan = -1;
    do {
        int jumlahPotion = 0;
        for (adrPotion potion = g.potions; potion != NULL; potion = potion->next) {
            jumlahPotion++;
        }

        int jumlahBahan = 0;
        for (adrIngredient ingredient = g.ingredients; ingredient != NULL; ingredient = ingredient->next) {
            jumlahBahan++;
        }

        cout << endl;
        cout << "==============================================" << endl;
        cout << "      SKYRIM : ALCHEMY LAB EXPEDITION" << endl;
        cout << "         Created By Tazky Hafidzan" << endl;
        cout << "             Struktur Data 2026" << endl;
        cout << "==============================================" << endl;
        cout << "Lokasi : " << pathLoc(g.current) << endl;
        cout << "Lab    : " << (canBrewHere(g) ? "Tersedia" : "Tidak tersedia") << endl;
        cout << "Bahan  : " << jumlahBahan << " jenis | Potion : " << jumlahPotion << endl;
        cout << "----------------------------------------------" << endl;
        cout << "1. Jelajah tempat" << endl;
        cout << "2. Kembali" << endl;
        cout << "3. Cari Alchemy Lab" << endl;
        cout << "4. Alchemy Lab" << endl;
        cout << "5. Bahan" << endl;
        cout << "6. Lihat potion" << endl;
        cout << "7. Gunakan potion" << endl;
        cout << "0. Keluar" << endl;
        cout << "==============================================" << endl;
        cout << "Pilihan: ";
        cin >> pilihan;
        cout << endl;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            pilihan = -1;
        }

        switch (pilihan) {
        case 1: {
            if (g.current->firstChild == NULL) {
                cout << "Tidak ada tempat lagi di sini. Gunakan menu 2 untuk kembali." << endl;
                break;
            }

            showCurrentOptions(g);
            cout << "Pilih: ";
            int n;
            cin >> n;
            if (cin.fail()) { 
                cin.clear(); 
                cin.ignore(10000, '\n');
                n = -1; 
            }

            if (n == 0) {
                break;
            }

            adrLocNode tujuan = getChildAt(g.current, n);
            if (tujuan == NULL) {
                cout << "Nomor tidak valid." << endl;
            } else {
                travelTo(g, tujuan->nama);
                cout << "Kamu tiba di " << pathLoc(g.current) << "." << endl;
            }
            break;
        }
        case 2:
            if (goBack(g)) {
                cout << "Kembali ke " << pathLoc(g.current) << "." << endl;
            } else {
                cout << "Kamu sudah di Skyrim (root), tidak bisa kembali lagi." << endl;
            }

            break;
        case 3: {
            cout << "----- ALCHEMY LAB DI SKYRIM -----" << endl;
            int total = findAllAlchemyLabs(g.root, 1);
            cout << "Total: " << total << " lokasi" << endl;
            break;
        }
        case 4: {
            if (!canBrewHere(g)) {
                cout << "----- TIDAK BISA MERACIK -----" << endl;
                cout << pathLoc(g.current) << " tidak punya Alchemy Lab." << endl;
                cout << "Gunakan menu 3 untuk mencari lab." << endl;
                break;
            }

            showIngredients(g.ingredients);
            int a, b;
            cout << "Id bahan pertama: ";
            cin >> a;
            if (cin.fail()) { 
                cin.clear(); 
                cin.ignore(10000, '\n'); 
                a = -1; 
            }

            cout << "Id bahan kedua  : ";
            cin >> b;
            if (cin.fail()) { 
                cin.clear(); 
                cin.ignore(10000, '\n'); 
                b = -1; 
            }

            cout << endl;
            brewPotion(g, a, b);
            break;
        }
        case 5: {
            showIngredients(g.ingredients);
            int ya;
            cout << "Tambah stok? (1 = ya, 0 = tidak): ";
            cin >> ya;
            if (cin.fail()) { 
                cin.clear(); 
                cin.ignore(10000, '\n'); 
                ya = -1; 
            }

            if (ya == 1) {
                int id, jml;
                cout << "Id bahan : ";
                cin >> id;
                if (cin.fail()) { 
                    cin.clear(); 
                    cin.ignore(10000, '\n'); 
                    id = -1; 
                }

                cout << "Jumlah   : ";
                cin >> jml;
                if (cin.fail()) { 
                    cin.clear(); 
                    cin.ignore(10000, '\n'); 
                    jml = -1; 
                }

                if (tambahStok(g.ingredients, id, jml)) {
                    cout << "Stok berhasil ditambah." << endl;
                } else {
                    cout << "Id tidak ditemukan atau jumlah tidak valid." << endl;
                }
            }

            break;
        }
        case 6:
            showPotions(g.potions);
            break;
        case 7: {
            showPotions(g.potions);
            if (g.potions == NULL) break;
            cout << "Masukkan id potion yang dipakai: ";
            int id;
            cin >> id;
            if (cin.fail()) { 
                cin.clear(); 
                cin.ignore(10000, '\n'); 
                id = -1; 
            }

            usePotion(g, id);
            break;
        }
        case 0:
            cout << "Sampai jumpa di Skyrim." << endl;
            break;
        default:
            cout << "Pilihan tidak valid." << endl;
        }
    } while (pilihan >= 1 && pilihan <= 7);

    return 0;
}