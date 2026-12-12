#ifndef MOVESET_H_INCLUDED
#define MOVESET_H_INCLUDED

#include <iostream>
#include <iomanip>
#include <string>
#include "party.h"

using namespace std;

// ============================================================================
// MODUL MLL — POKEMON MOVESET MANAGEMENT (ANGGOTA 2)
// Arsitektur Multi Linked List (Many-to-Many dengan Relation List Terpisah):
//   - Parent List   : ListParty (DLL dari party.h, node bertipe ElmParty)
//   - Child List    : ListMove  (SLL master jurus, node bertipe ElmMove)
//   - Relation List : ListRelasi (SLL penghubung adrParty <-> adrMove)
//
// Aturan Mekanik:
//   - Maksimal 4 jurus aktif per Pokemon (MAX_MOVES_PER_POKEMON = 4).
//   - Tidak boleh ada jurus duplikat pada Pokemon yang sama.
//   - Satu jurus dapat dipelajari oleh banyak Pokemon (Many-to-Many).
//   - Sesuai masukan Asisten (Bab 1.4): Pokemon hanya dapat mempelajari jurus
//     jika level Pokemon >= minLevel jurus (naik level lewat EXP / levelUp).
// ============================================================================

const int MAX_MOVES_PER_POKEMON = 4;

struct Move {
    int idMove;
    string namaMove;
    string elemen;
    int power;
    int pp;
    int minLevel; // Syarat level minimum untuk mempelajari jurus (masukan 1.4)
};

// --- Node & List Child (Master Jurus) ---
typedef struct ElmMove *adrMove;

struct ElmMove {
    Move info;
    adrMove next;
};

struct ListMove {
    adrMove first;
};

// --- Node & List Relasi (Penghubung Parent DLL <-> Child Move) ---
typedef struct ElmRelasi *adrRelasi;

struct ElmRelasi {
    adrParty parent;
    adrMove child;
    adrRelasi next;
};

struct ListRelasi {
    adrRelasi first;
};

// ============================================================================
// 1. OPERASI PRIMITIF CHILD LIST (MASTER MOVE)
// ============================================================================
void createMoveList(ListMove &LM);
void createRelasiList(ListRelasi &LR);
adrMove createElmMove(Move data);
adrRelasi createElmRelasi(adrParty P, adrMove M);

adrMove findMoveByID(ListMove LM, int idMove);
adrMove findMoveByName(ListMove LM, string namaMove);
bool insertMove(ListMove &LM, Move data);
bool deleteMasterMove(ListMove &LM, ListRelasi &LR, int idMove);
void showAllMoves(ListMove LM);

// ============================================================================
// 2. OPERASI PRIMITIF RELATION LIST (LEARN / FORGET / SINKRONISASI DLL)
// ============================================================================
int countMovesOfPokemon(ListRelasi LR, adrParty P);
bool isConnected(ListRelasi LR, adrParty P, adrMove M);

// Mengajarkan jurus ke Pokemon (validasi: eksistensi, duplikat, maks 4, minLevel)
bool connectMove(ListParty LP, ListMove LM, ListRelasi &LR, int idPokemon, int idMove);

// Melupakan satu jurus dari Pokemon
bool disconnectMove(ListParty LP, ListMove LM, ListRelasi &LR, int idPokemon, int idMove);

// Helper Sinkronisasi WAJIB: panggil SEBELUM Anggota 1/3 menghapus node Pokemon
// dari DLL (deleteByID) agar tidak terjadi dangling pointer / memory leak.
int deleteAllMovesOfPokemon(ListRelasi &LR, adrParty P);

// ============================================================================
// 3. SUBPROGRAM UTAMA & MASUKAN ASISTEN (1.3.4 & 1.4)
// ============================================================================

// Menu 8: Menampilkan jurus yang dimiliki satu Pokemon
void showMovesByPokemon(ListParty LP, ListRelasi LR, int idPokemon);

// Masukan Asisten 1.4: Menampilkan jurus yang dimiliki SEKALIGUS daftar jurus
// dari Master Move yang sudah memenuhi syarat level untuk dipelajari Pokemon tsb.
void findMoveByPokemon(ListParty LP, ListMove LM, ListRelasi LR, int idPokemon);

// Menu 9 & Masukan 1.4: Menampilkan seluruh Pokemon yang sudah menguasai
// jurus tertentu, serta Pokemon di Party yang memenuhi syarat mempelajarinya.
void findPokemonByMove(ListParty LP, ListMove LM, ListRelasi LR, int idMove);

// Menu 10: Menghitung dan menampilkan jurus dengan power tertinggi milik Pokemon.
// Mengembalikan adrMove (nullptr jika Pokemon tidak ditemukan atau belum punya jurus).
adrMove getStrongestMove(ListParty LP, ListRelasi LR, int idPokemon);

// Utilitas tambahan: menampilkan ringkasan seluruh Party beserta moveset masing-masing
void showAllPokemonMovesets(ListParty LP, ListRelasi LR);

#endif // MOVESET_H_INCLUDED
