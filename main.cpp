#include <cstdlib>
#include <sstream>
#include "moveset.h"

// ===================== VALIDASI INPUT =====================
string bacaTeks(const string &pesan) {
    string baris;
    while (true) {
        cout << pesan;
        if (!getline(cin, baris)) exit(0);
        if (baris.find_first_not_of(" \t\r") != string::npos) return baris;
        cout << "Input tidak boleh kosong." << endl;
    }
}

int bacaAngka(const string &pesan) {
    while (true) {
        stringstream ss(bacaTeks(pesan));
        int n;
        char sisa;
        if (ss >> n && !(ss >> sisa)) return n;
        cout << "Input harus berupa angka bulat." << endl;
    }
}

// ===================== DATA AWAL =====================
void initDummyData(ListParty &LP, ListMove &LM, ListRelasi &LR) {
    insertLast(LP, {1, "Charmander", "Fire", 10, 0, 39, false});
    insertLast(LP, {2, "Squirtle", "Water", 8, 0, 44, false});
    insertLast(LP, {3, "Pikachu", "Electric", 12, 0, 35, false});

    insertMove(LM, {1, "Tackle", "Normal", 40, 35, 1});
    insertMove(LM, {2, "Quick Attack", "Normal", 40, 30, 5});
    insertMove(LM, {3, "Ember", "Fire", 40, 25, 7});
    insertMove(LM, {4, "Water Gun", "Water", 40, 25, 7});
    insertMove(LM, {5, "Thunderbolt", "Electric", 90, 15, 12});
    insertMove(LM, {6, "Flamethrower", "Fire", 90, 15, 15});

    connectMove(LP, LM, LR, 1, 1);
    connectMove(LP, LM, LR, 1, 3);
    connectMove(LP, LM, LR, 2, 4);
    connectMove(LP, LM, LR, 3, 5);
}

void tampilMenu() {
    cout << "\n========== POKEMON PARTY & MOVESET ==========\n"
         << " 1. Tambah Pokemon ke Party\n"
         << " 2. Lihat Susunan Party (Maju / Mundur)\n"
         << " 3. Tukar Posisi Pokemon\n"
         << " 4. Lepas Pokemon dari Party\n"
         << " 5. Tambah Master Jurus\n"
         << " 6. Ajarkan Jurus ke Pokemon\n"
         << " 7. Lupakan Jurus dari Pokemon\n"
         << " 8. Lihat Jurus Milik Pokemon\n"
         << " 9. Cari Pokemon Berdasarkan Jurus\n"
         << "10. Tampilkan Jurus Terkuat Pokemon\n"
         << "11. Level Up / Tambah EXP\n"
         << "12. Cari Pokemon Berdasarkan ID\n"
         << "13. Lihat Semua Master Jurus\n"
         << " 0. Keluar\n"
         << "=============================================" << endl;
}

int main() {
    ListParty LP;
    ListMove LM;
    ListRelasi LR;
    createParty(LP);
    createMoveList(LM);
    createRelasiList(LR);
    initDummyData(LP, LM, LR);

    int pilih;
    do {
        tampilMenu();
        pilih = bacaAngka("Pilihan: ");
        switch (pilih) {
            case 1: {
                if (LP.count >= MAX_PARTY) {
                    cout << "Party sudah penuh." << endl;
                    break;
                }
                Pokemon p;
                p.idPokemon = bacaAngka("ID Pokemon : ");
                if (p.idPokemon <= 0 || searchPokemonByID(LP, p.idPokemon) != nullptr) {
                    cout << "ID harus positif dan belum dipakai." << endl;
                    break;
                }
                p.nama = bacaTeks("Nama       : ");
                p.elemen = bacaTeks("Elemen     : ");
                p.level = bacaAngka("Level      : ");
                p.hp = bacaAngka("HP         : ");
                p.exp = 0;
                p.isLead = false;
                if (insertLast(LP, p)) cout << p.nama << " masuk ke Party." << endl;
                break;
            }
            case 2: {
                int arah = bacaAngka("1 = Maju, 2 = Mundur: ");
                if (arah == 1) showPartyForward(LP);
                else if (arah == 2) showPartyBackward(LP);
                else cout << "Pilihan tidak ada." << endl;
                break;
            }
            case 3: {
                showPartyForward(LP);
                int id1 = bacaAngka("ID Pokemon pertama: ");
                int id2 = bacaAngka("ID Pokemon kedua  : ");
                if (swapPartyPosition(LP, id1, id2)) showPartyForward(LP);
                break;
            }
            case 4: {
                int id = bacaAngka("ID Pokemon yang dilepas: ");
                adrParty P = searchPokemonByID(LP, id);
                if (P == nullptr) {
                    cout << "Pokemon tidak ditemukan." << endl;
                    break;
                }
                deleteAllMovesOfPokemon(LR, P);   // relasi MLL dulu
                if (deleteByID(LP, id)) {         // baru node DLL
                    cout << "Pokemon dilepas." << endl;
                    showPartyForward(LP);
                }
                break;
            }
            case 5: {
                Move m;
                m.idMove = bacaAngka("ID Jurus   : ");
                m.namaMove = bacaTeks("Nama Jurus : ");
                m.elemen = bacaTeks("Elemen     : ");
                m.power = bacaAngka("Power      : ");
                m.pp = bacaAngka("PP         : ");
                m.minLevel = bacaAngka("Min Level  : ");
                insertMove(LM, m);
                break;
            }
            case 6: {
                showAllMoves(LM);
                int idP = bacaAngka("ID Pokemon: ");
                int idM = bacaAngka("ID Jurus  : ");
                connectMove(LP, LM, LR, idP, idM);
                break;
            }
            case 7: {
                int idP = bacaAngka("ID Pokemon: ");
                showMovesByPokemon(LP, LR, idP);
                if (searchPokemonByID(LP, idP) == nullptr) break;
                int idM = bacaAngka("ID Jurus  : ");
                disconnectMove(LP, LM, LR, idP, idM);
                break;
            }
            case 8:
                findMoveByPokemon(LP, LM, LR, bacaAngka("ID Pokemon: "));
                break;
            case 9:
                showAllMoves(LM);
                findPokemonByMove(LP, LM, LR, bacaAngka("ID Jurus: "));
                break;
            case 10:
                getStrongestMove(LP, LR, bacaAngka("ID Pokemon: "));
                break;
            case 11: {
                int id = bacaAngka("ID Pokemon: ");
                int cara = bacaAngka("1 = Level Up, 2 = Tambah EXP: ");
                if (cara == 1) levelUpPokemon(LP, id);
                else if (cara == 2) gainExpPokemon(LP, id, bacaAngka("Jumlah EXP: "));
                else cout << "Pilihan tidak ada." << endl;
                break;
            }
            case 12: {
                adrParty P = searchPokemonByID(LP, bacaAngka("ID Pokemon: "));
                if (P == nullptr) {
                    cout << "Pokemon tidak ditemukan." << endl;
                } else {
                    cout << "[" << P->info.idPokemon << "] " << P->info.nama
                         << " | " << P->info.elemen << " | Lv." << P->info.level
                         << " | HP " << P->info.hp << " | EXP " << P->info.exp
                         << (P->info.isLead ? " | LEAD" : "") << endl;
                }
                break;
            }
            case 13:
                showAllMoves(LM);
                break;
            case 0:
                cout << "Sampai jumpa!" << endl;
                break;
            default:
                cout << "Menu tidak ada." << endl;
        }
    } while (pilih != 0);
    return 0;
}
