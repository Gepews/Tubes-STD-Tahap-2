#include <iostream>
#include <cassert>
#include "party.h"
#include "moveset.h"

using namespace std;

// ============================================================================
// UNIT TEST MANDIRI — MODUL MLL MOVESET (ANGGOTA 2)
// Compile: g++ -std=c++17 -Wall -Wextra moveset.cpp party_mock.cpp test_moveset.cpp -o test_moveset.exe
// ============================================================================

int main() {
    ListParty LP;
    ListMove LM;
    ListRelasi LR;

    createParty(LP);
    createMoveList(LM);
    createRelasiList(LR);

    cout << "====================================================================" << endl;
    cout << "  PENGUJIAN MANDIRI MODUL MLL MOVESET (ANGGOTA 2 - KELOMPOK 12)" << endl;
    cout << "====================================================================" << endl;

    // ------------------------------------------------------------------------
    // TEST 1: Seed Pokemon Party (via mock DLL) & Master Move (MLL Child List)
    // ------------------------------------------------------------------------
    cout << "\n[TEST 1] Inisialisasi Party & Insert Master Move + Validasi Duplikat" << endl;
    assert(insertLast(LP, {1, "Charizard", "Fire", 12, 20, 120, true}));
    assert(insertLast(LP, {2, "Pikachu",   "Electric", 5, 40, 65, false}));
    assert(insertLast(LP, {3, "Squirtle",  "Water", 8, 0, 80, false}));

    assert(insertMove(LM, {101, "Tackle",        "Normal",   40,  35, 1}));
    assert(insertMove(LM, {102, "Quick Attack",  "Normal",   40,  30, 4}));
    assert(insertMove(LM, {103, "Ember",         "Fire",     40,  25, 5}));
    assert(insertMove(LM, {104, "Flamethrower",  "Fire",     90,  15, 10}));
    assert(insertMove(LM, {105, "Thunderbolt",   "Electric", 90,  15, 8}));
    assert(insertMove(LM, {106, "Water Gun",     "Water",    40,  25, 5}));
    assert(insertMove(LM, {107, "Fire Blast",    "Fire",     110, 5,  15}));

    // Uji tolak duplikat ID Move & data tidak valid
    assert(!insertMove(LM, {101, "Duplicate Move", "Normal", 50, 20, 1}));
    assert(!insertMove(LM, {108, "Bad Move", "Normal", -10, 20, 1}));

    showAllMoves(LM);

    // ------------------------------------------------------------------------
    // TEST 2: connectMove — Many-to-Many, Anti-Duplikat, Syarat Level/EXP
    // ------------------------------------------------------------------------
    cout << "\n[TEST 2] connectMove (Many-to-Many, Duplikat, & Syarat Min Level)" << endl;
    // Tackle (ID 101) & Quick Attack (ID 102) dipelajari banyak Pokemon (M:N)
    assert(connectMove(LP, LM, LR, 1, 101)); // Charizard <- Tackle
    assert(connectMove(LP, LM, LR, 1, 102)); // Charizard <- Quick Attack
    assert(connectMove(LP, LM, LR, 1, 103)); // Charizard <- Ember
    assert(connectMove(LP, LM, LR, 1, 104)); // Charizard <- Flamethrower (slot 4/4)

    // Uji tolak duplikat jurus
    assert(!connectMove(LP, LM, LR, 1, 101));

    // Uji tolak jurus ke-5 (batas maksimal 4 jurus)
    assert(!connectMove(LP, LM, LR, 1, 106));

    // Uji syarat minLevel: Pikachu masih Lv.5, coba belajar Thunderbolt (Min Lv.8) -> GAGAL
    assert(connectMove(LP, LM, LR, 2, 101)); // Pikachu <- Tackle (Lv 5 >= 1 -> OK)
    assert(connectMove(LP, LM, LR, 2, 102)); // Pikachu <- Quick Attack (Lv 5 >= 4 -> OK)
    assert(!connectMove(LP, LM, LR, 2, 105)); // Pikachu <- Thunderbolt (Lv 5 < 8 -> GAGAL)

    // Tambah EXP ke Pikachu (+300 EXP -> naik 3 level dari Lv.5 jadi Lv.8!)
    cout << "\n-> Memberikan +300 EXP ke Pikachu agar naik ke Lv.8..." << endl;
    assert(gainExpPokemon(LP, 2, 300));
    assert(searchPokemonByID(LP, 2)->info.level == 8);
    assert(connectMove(LP, LM, LR, 2, 105)); // Sekarang Pikachu Lv.8 >= 8 -> SUKSES!

    // ------------------------------------------------------------------------
    // TEST 3: findMoveByPokemon, findPokemonByMove, getStrongestMove
    // ------------------------------------------------------------------------
    cout << "\n[TEST 3] Subprogram Utama & Masukan Asisten (1.3.4 & 1.4)" << endl;
    findMoveByPokemon(LP, LM, LR, 2); // Pikachu: punya 3 jurus + daftar jurus yg bisa dipelajari
    findMoveByPokemon(LP, LM, LR, 3); // Squirtle: punya 0 jurus + daftar jurus yg bisa dipelajari

    findPokemonByMove(LP, LM, LR, 101); // Tackle: dimiliki Charizard & Pikachu, dapat dipelajari Squirtle
    findPokemonByMove(LP, LM, LR, 105); // Thunderbolt: dimiliki Pikachu, dapat dipelajari Squirtle (Lv.8)

    // Uji getStrongestMove normal & edge case (0 jurus)
    adrMove bestCharizard = getStrongestMove(LP, LR, 1);
    assert(bestCharizard != nullptr && bestCharizard->info.idMove == 104); // Flamethrower (90)

    adrMove bestPikachu = getStrongestMove(LP, LR, 2);
    assert(bestPikachu != nullptr && bestPikachu->info.idMove == 105); // Thunderbolt (90)

    adrMove bestSquirtle = getStrongestMove(LP, LR, 3);
    assert(bestSquirtle == nullptr); // Squirtle belum punya jurus

    // ------------------------------------------------------------------------
    // TEST 4: disconnectMove (Lupakan jurus & pelajari jurus baru)
    // ------------------------------------------------------------------------
    cout << "\n[TEST 4] disconnectMove & Belajar Jurus Baru Setelah Slot Kosong" << endl;
    // Charizard Lv.12 naik 3 level -> Lv.15 agar bisa belajar Fire Blast (Min Lv.15)
    assert(gainExpPokemon(LP, 1, 300));
    assert(disconnectMove(LP, LM, LR, 1, 101)); // Charizard lupa Tackle (slot jadi 3/4)
    assert(!disconnectMove(LP, LM, LR, 1, 101)); // Uji hapus ulang -> GAGAL
    assert(connectMove(LP, LM, LR, 1, 107)); // Charizard belajar Fire Blast (slot 4/4)

    adrMove newBestCharizard = getStrongestMove(LP, LR, 1);
    assert(newBestCharizard != nullptr && newBestCharizard->info.idMove == 107); // Fire Blast (110)

    // ------------------------------------------------------------------------
    // TEST 5: Sinkronisasi Release Pokemon (deleteAllMovesOfPokemon -> deleteByID)
    // ------------------------------------------------------------------------
    cout << "\n[TEST 5] Sinkronisasi Release Pokemon (Anti Dangling Pointer)" << endl;
    adrParty pikachuPtr = searchPokemonByID(LP, 2);
    int removedRel = deleteAllMovesOfPokemon(LR, pikachuPtr);
    cout << "[Sync] Relasi milik Pikachu yang dibersihkan: " << removedRel << " relasi." << endl;
    assert(removedRel == 3);
    assert(deleteByID(LP, 2)); // Sekarang aman menghapus node Pikachu di DLL!

    // Pastikan Pikachu tidak muncul lagi di findPokemonByMove (tidak crash / dangling!)
    findPokemonByMove(LP, LM, LR, 105);

    // ------------------------------------------------------------------------
    // TEST 6: Ringkasan Akhir & deleteMasterMove
    // ------------------------------------------------------------------------
    cout << "\n[TEST 6] Ringkasan Party & Hapus Master Move" << endl;
    showAllPokemonMovesets(LP, LR);
    assert(deleteMasterMove(LM, LR, 102)); // Hapus Quick Attack beserta relasinya
    showAllPokemonMovesets(LP, LR);

    cout << "\n====================================================================" << endl;
    cout << "  SEMUA UNIT TEST ANGGOTA 2 (MLL) BERHASIL (PASSED 100%)!" << endl;
    cout << "====================================================================" << endl;

    return 0;
}
