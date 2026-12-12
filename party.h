#ifndef PARTY_H_INCLUDED
#define PARTY_H_INCLUDED

#include <iostream>
#include <string>

using namespace std;

// ============================================================================
// KONTRAK HEADER BERSAMA — MODUL DLL (POKEMON PARTY MANAGEMENT)
// Pemilik Implementasi (party.cpp) : Anggota 1
// Pengguna Kontrak                 : Anggota 2 (moveset.h/.cpp) & Anggota 3 (main.cpp)
//
// Catatan Arsitektur:
// - Node ElmParty pada Doubly Linked List sekaligus menjadi Parent pada MLL.
// - Relasi MLL disimpan di ListRelasi terpisah (di moveset.h), sehingga
//   ElmParty TIDAK memerlukan pointer firstRelasi (bebas circular include).
// - Sesuai masukan Asisten Praktikum (Bab 1.4): ditambahkan atribut `exp`
//   untuk mekanisme naik level & syarat belajar jurus baru, serta fungsi
//   pencarian Pokemon berdasarkan ID (`searchPokemonByID`).
// ============================================================================

const int MAX_PARTY = 6;
const int EXP_PER_LEVEL = 100; // Setiap 100 EXP -> naik 1 level

struct Pokemon {
    int idPokemon;
    string nama;
    string elemen;
    int level;
    int exp;
    int hp;
    bool isLead;
};

typedef struct ElmParty *adrParty;

struct ElmParty {
    Pokemon info;
    adrParty next;
    adrParty prev;
};

struct ListParty {
    adrParty first;
    adrParty last;
    int count;
};

// --- Operasi Primitif DLL (Wajib diimplementasikan Anggota 1 di party.cpp) ---
void createParty(ListParty &LP);
adrParty createElmParty(Pokemon data);
bool insertLast(ListParty &LP, Pokemon data); // Validasi maks 6 Pokemon & ID unik
bool deleteByID(ListParty &LP, int idPokemon); // Catatan: Anggota 3 wajib panggil deleteAllMovesOfPokemon dulu!
adrParty searchPokemonByID(ListParty LP, int idPokemon); // Alias/pemenuhan masukan asisten 1.4
adrParty findPokemon(ListParty LP, int idPokemon);       // Dapat memanggil searchPokemonByID
void showPartyForward(ListParty LP);
void showPartyBackward(ListParty LP);

// --- Subprogram Utama DLL (Anggota 1) ---
bool swapPartyPosition(ListParty &LP, int id1, int id2); // Update pointer & status isLead
bool levelUpPokemon(ListParty &LP, int idPokemon, int hpGain = 10);
bool gainExpPokemon(ListParty &LP, int idPokemon, int expAmount); // EXP -> otomatis level up jika >= EXP_PER_LEVEL

#endif // PARTY_H_INCLUDED
