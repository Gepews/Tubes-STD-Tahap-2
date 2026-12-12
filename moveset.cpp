#include "moveset.h"

// ============================================================================
// 1. OPERASI PRIMITIF CHILD LIST (MASTER MOVE)
// ============================================================================

void createMoveList(ListMove &LM) {
    LM.first = nullptr;
}

void createRelasiList(ListRelasi &LR) {
    LR.first = nullptr;
}

adrMove createElmMove(Move data) {
    adrMove M = new ElmMove;
    M->info = data;
    M->next = nullptr;
    return M;
}

adrRelasi createElmRelasi(adrParty P, adrMove M) {
    adrRelasi R = new ElmRelasi;
    R->parent = P;
    R->child = M;
    R->next = nullptr;
    return R;
}

adrMove findMoveByID(ListMove LM, int idMove) {
    adrMove curr = LM.first;
    while (curr != nullptr) {
        if (curr->info.idMove == idMove) {
            return curr;
        }
        curr = curr->next;
    }
    return nullptr;
}

adrMove findMoveByName(ListMove LM, string namaMove) {
    adrMove curr = LM.first;
    while (curr != nullptr) {
        if (curr->info.namaMove == namaMove) {
            return curr;
        }
        curr = curr->next;
    }
    return nullptr;
}

bool insertMove(ListMove &LM, Move data) {
    if (data.idMove <= 0) {
        cout << "[Gagal] ID Move harus bilangan positif." << endl;
        return false;
    }
    if (findMoveByID(LM, data.idMove) != nullptr) {
        cout << "[Gagal] Move dengan ID " << data.idMove << " sudah terdaftar." << endl;
        return false;
    }
    if (data.power < 0 || data.pp <= 0 || data.minLevel < 1) {
        cout << "[Gagal] Data Move tidak valid (power >= 0, pp > 0, minLevel >= 1)." << endl;
        return false;
    }

    adrMove newNode = createElmMove(data);
    if (LM.first == nullptr) {
        LM.first = newNode;
    } else {
        adrMove curr = LM.first;
        while (curr->next != nullptr) {
            curr = curr->next;
        }
        curr->next = newNode;
    }
    cout << "[Sukses] Master Move '" << data.namaMove
         << "' (ID: " << data.idMove << ", Min Lv: " << data.minLevel
         << ") berhasil ditambahkan." << endl;
    return true;
}

bool deleteMasterMove(ListMove &LM, ListRelasi &LR, int idMove) {
    adrMove target = findMoveByID(LM, idMove);
    if (target == nullptr) {
        cout << "[Gagal] Move dengan ID " << idMove << " tidak ditemukan." << endl;
        return false;
    }

    // 1. Bersihkan semua relasi yang menunjuk ke Move ini terlebih dahulu
    adrRelasi currR = LR.first;
    adrRelasi prevR = nullptr;
    int removedRel = 0;

    while (currR != nullptr) {
        if (currR->child == target) {
            adrRelasi toDelete = currR;
            if (prevR == nullptr) {
                LR.first = currR->next;
                currR = LR.first;
            } else {
                prevR->next = currR->next;
                currR = prevR->next;
            }
            delete toDelete;
            removedRel++;
        } else {
            prevR = currR;
            currR = currR->next;
        }
    }

    // 2. Hapus node Move dari Child List
    adrMove currM = LM.first;
    adrMove prevM = nullptr;
    while (currM != nullptr && currM != target) {
        prevM = currM;
        currM = currM->next;
    }

    if (currM != nullptr) {
        string nama = currM->info.namaMove;
        if (prevM == nullptr) {
            LM.first = currM->next;
        } else {
            prevM->next = currM->next;
        }
        delete currM;
        cout << "[Sukses] Master Move '" << nama << "' dihapus beserta "
             << removedRel << " relasi terkait." << endl;
        return true;
    }
    return false;
}

void showAllMoves(ListMove LM) {
    cout << "\n==================== DAFTAR MASTER MOVE (JURUS) ====================" << endl;
    if (LM.first == nullptr) {
        cout << "(Belum ada Master Move yang terdaftar)" << endl;
        cout << "====================================================================" << endl;
        return;
    }

    cout << left
         << setw(6)  << "ID"
         << setw(20) << "Nama Move"
         << setw(12) << "Elemen"
         << setw(8)  << "Power"
         << setw(6)  << "PP"
         << setw(10) << "Min Lv" << endl;
    cout << "--------------------------------------------------------------------" << endl;

    adrMove curr = LM.first;
    while (curr != nullptr) {
        cout << left
             << setw(6)  << curr->info.idMove
             << setw(20) << curr->info.namaMove
             << setw(12) << curr->info.elemen
             << setw(8)  << curr->info.power
             << setw(6)  << curr->info.pp
             << setw(10) << curr->info.minLevel << endl;
        curr = curr->next;
    }
    cout << "====================================================================" << endl;
}

// ============================================================================
// 2. OPERASI PRIMITIF RELATION LIST (LEARN / FORGET / SINKRONISASI DLL)
// ============================================================================

int countMovesOfPokemon(ListRelasi LR, adrParty P) {
    int count = 0;
    adrRelasi curr = LR.first;
    while (curr != nullptr) {
        if (curr->parent == P) {
            count++;
        }
        curr = curr->next;
    }
    return count;
}

bool isConnected(ListRelasi LR, adrParty P, adrMove M) {
    adrRelasi curr = LR.first;
    while (curr != nullptr) {
        if (curr->parent == P && curr->child == M) {
            return true;
        }
        curr = curr->next;
    }
    return false;
}

bool connectMove(ListParty LP, ListMove LM, ListRelasi &LR, int idPokemon, int idMove) {
    // 1. Cek keberadaan Pokemon di DLL Party
    adrParty P = searchPokemonByID(LP, idPokemon);
    if (P == nullptr) {
        cout << "[Gagal] Pokemon dengan ID " << idPokemon << " tidak ditemukan di Party." << endl;
        return false;
    }

    // 2. Cek keberadaan Move di Child List
    adrMove M = findMoveByID(LM, idMove);
    if (M == nullptr) {
        cout << "[Gagal] Move dengan ID " << idMove << " tidak ditemukan di Master Move." << endl;
        return false;
    }

    // 3. Cek duplikasi jurus pada Pokemon yang sama
    if (isConnected(LR, P, M)) {
        cout << "[Gagal] " << P->info.nama << " sudah menguasai jurus '"
             << M->info.namaMove << "'." << endl;
        return false;
    }

    // 4. Cek batas maksimal 4 jurus aktif
    int currentMoves = countMovesOfPokemon(LR, P);
    if (currentMoves >= MAX_MOVES_PER_POKEMON) {
        cout << "[Gagal] Moveset " << P->info.nama << " sudah penuh ("
             << currentMoves << "/" << MAX_MOVES_PER_POKEMON
             << "). Lupakan jurus lama terlebih dahulu." << endl;
        return false;
    }

    // 5. Cek syarat Level / EXP (tindak lanjut masukan asisten 1.4)
    if (P->info.level < M->info.minLevel) {
        int levelKurang = M->info.minLevel - P->info.level;
        int expDibutuhkan = (levelKurang * EXP_PER_LEVEL) - P->info.exp;
        if (expDibutuhkan < 0) expDibutuhkan = 0;

        cout << "[Gagal] Level " << P->info.nama << " (Lv." << P->info.level
             << ", EXP: " << P->info.exp << "/" << EXP_PER_LEVEL
             << ") belum cukup untuk mempelajari '" << M->info.namaMove
             << "' (syarat minimal Lv." << M->info.minLevel
             << ", butuh sekitar " << expDibutuhkan << " EXP lagi)." << endl;
        return false;
    }

    // 6. Tambahkan node relasi di akhir ListRelasi (insertLast agar urutan belajar terjaga)
    adrRelasi newRel = createElmRelasi(P, M);
    if (LR.first == nullptr) {
        LR.first = newRel;
    } else {
        adrRelasi curr = LR.first;
        while (curr->next != nullptr) {
            curr = curr->next;
        }
        curr->next = newRel;
    }

    cout << "[Sukses] " << P->info.nama << " berhasil mempelajari jurus '"
         << M->info.namaMove << "'! (" << (currentMoves + 1) << "/"
         << MAX_MOVES_PER_POKEMON << " slot terisi)" << endl;
    return true;
}

bool disconnectMove(ListParty LP, ListMove LM, ListRelasi &LR, int idPokemon, int idMove) {
    adrParty P = searchPokemonByID(LP, idPokemon);
    if (P == nullptr) {
        cout << "[Gagal] Pokemon dengan ID " << idPokemon << " tidak ditemukan di Party." << endl;
        return false;
    }

    adrMove M = findMoveByID(LM, idMove);
    if (M == nullptr) {
        cout << "[Gagal] Move dengan ID " << idMove << " tidak ditemukan di Master Move." << endl;
        return false;
    }

    adrRelasi curr = LR.first;
    adrRelasi prev = nullptr;
    while (curr != nullptr) {
        if (curr->parent == P && curr->child == M) {
            if (prev == nullptr) {
                LR.first = curr->next;
            } else {
                prev->next = curr->next;
            }
            delete curr;
            cout << "[Sukses] " << P->info.nama << " telah melupakan jurus '"
                 << M->info.namaMove << "'." << endl;
            return true;
        }
        prev = curr;
        curr = curr->next;
    }

    cout << "[Gagal] " << P->info.nama << " tidak memiliki jurus '"
         << M->info.namaMove << "'." << endl;
    return false;
}

int deleteAllMovesOfPokemon(ListRelasi &LR, adrParty P) {
    if (P == nullptr) {
        return 0;
    }

    int deletedCount = 0;
    adrRelasi curr = LR.first;
    adrRelasi prev = nullptr;

    while (curr != nullptr) {
        if (curr->parent == P) {
            adrRelasi toDelete = curr;
            if (prev == nullptr) {
                LR.first = curr->next;
                curr = LR.first;
            } else {
                prev->next = curr->next;
                curr = prev->next;
            }
            delete toDelete;
            deletedCount++;
        } else {
            prev = curr;
            curr = curr->next;
        }
    }

    return deletedCount;
}

// ============================================================================
// 3. SUBPROGRAM UTAMA & MASUKAN ASISTEN (1.3.4 & 1.4)
// ============================================================================

void showMovesByPokemon(ListParty LP, ListRelasi LR, int idPokemon) {
    adrParty P = searchPokemonByID(LP, idPokemon);
    if (P == nullptr) {
        cout << "[Info] Pokemon dengan ID " << idPokemon << " tidak ditemukan di Party." << endl;
        return;
    }

    cout << "\n--- Moveset Milik " << P->info.nama
         << " (ID: " << P->info.idPokemon
         << " | Elemen: " << P->info.elemen
         << " | Lv." << P->info.level << ") ---" << endl;

    int count = 0;
    adrRelasi curr = LR.first;
    while (curr != nullptr) {
        if (curr->parent == P) {
            count++;
            Move m = curr->child->info;
            cout << "  " << count << ". [ID:" << m.idMove << "] " << m.namaMove
                 << " | Elemen: " << m.elemen
                 << " | Power: " << m.power
                 << " | PP: " << m.pp
                 << " | Min Lv: " << m.minLevel << endl;
        }
        curr = curr->next;
    }

    if (count == 0) {
        cout << "  (Belum memiliki jurus aktif)" << endl;
    } else {
        cout << "  Total jurus aktif: " << count << "/" << MAX_MOVES_PER_POKEMON << endl;
    }
}

void findMoveByPokemon(ListParty LP, ListMove LM, ListRelasi LR, int idPokemon) {
    adrParty P = searchPokemonByID(LP, idPokemon);
    if (P == nullptr) {
        cout << "[Info] Pokemon dengan ID " << idPokemon << " tidak ditemukan di Party." << endl;
        return;
    }

    // Bagian 1: Jurus yang sudah dikuasai
    showMovesByPokemon(LP, LR, idPokemon);

    // Bagian 2: Jurus yang memenuhi syarat untuk dipelajari (sesuai masukan 1.4)
    int ownedCount = countMovesOfPokemon(LR, P);
    cout << "  Jurus yang DAPAT dipelajari oleh " << P->info.nama
         << " (Lv." << P->info.level << "):" << endl;

    if (ownedCount >= MAX_MOVES_PER_POKEMON) {
        cout << "  (Slot jurus sudah penuh " << ownedCount << "/" << MAX_MOVES_PER_POKEMON
             << " — lupakan jurus lama untuk mempelajari jurus baru)" << endl;
        return;
    }

    int learnableCount = 0;
    adrMove currM = LM.first;
    while (currM != nullptr) {
        if (!isConnected(LR, P, currM) && P->info.level >= currM->info.minLevel) {
            learnableCount++;
            cout << "   + [ID:" << currM->info.idMove << "] " << currM->info.namaMove
                 << " (Elemen: " << currM->info.elemen
                 << ", Power: " << currM->info.power
                 << ", Min Lv: " << currM->info.minLevel << ")" << endl;
        }
        currM = currM->next;
    }

    if (learnableCount == 0) {
        cout << "  (Tidak ada jurus baru yang memenuhi syarat level saat ini)" << endl;
    }
}

void findPokemonByMove(ListParty LP, ListMove LM, ListRelasi LR, int idMove) {
    adrMove M = findMoveByID(LM, idMove);
    if (M == nullptr) {
        cout << "[Info] Move dengan ID " << idMove << " tidak ditemukan di Master Move." << endl;
        return;
    }

    cout << "\n=== Pencarian Pokemon untuk Move '" << M->info.namaMove
         << "' (ID: " << M->info.idMove
         << " | Elemen: " << M->info.elemen
         << " | Power: " << M->info.power
         << " | Min Lv: " << M->info.minLevel << ") ===" << endl;

    // 1. Pokemon yang SUDAH menguasai jurus ini
    cout << "1) Pokemon yang SUDAH menguasai '" << M->info.namaMove << "':" << endl;
    int ownerCount = 0;
    adrRelasi currR = LR.first;
    while (currR != nullptr) {
        if (currR->child == M) {
            ownerCount++;
            Pokemon pk = currR->parent->info;
            cout << "   - [ID:" << pk.idPokemon << "] " << pk.nama
                 << " (Elemen: " << pk.elemen
                 << ", Lv." << pk.level
                 << ", HP: " << pk.hp << ")" << endl;
        }
        currR = currR->next;
    }
    if (ownerCount == 0) {
        cout << "   (Belum ada Pokemon di Party yang menguasai jurus ini)" << endl;
    }

    // 2. Pokemon di Party yang DAPAT mempelajari jurus ini (masukan asisten 1.4)
    cout << "2) Pokemon di Party yang DAPAT mempelajari '" << M->info.namaMove << "':" << endl;
    int eligibleCount = 0;
    adrParty currP = LP.first;
    while (currP != nullptr) {
        bool alreadyHas = isConnected(LR, currP, M);
        bool hasSlot = countMovesOfPokemon(LR, currP) < MAX_MOVES_PER_POKEMON;
        bool levelOk = currP->info.level >= M->info.minLevel;

        if (!alreadyHas && hasSlot && levelOk) {
            eligibleCount++;
            Pokemon pk = currP->info;
            cout << "   + [ID:" << pk.idPokemon << "] " << pk.nama
                 << " (Lv." << pk.level
                 << ", slot jurus: " << countMovesOfPokemon(LR, currP)
                 << "/" << MAX_MOVES_PER_POKEMON << ")" << endl;
        }
        currP = currP->next;
    }
    if (eligibleCount == 0) {
        cout << "   (Tidak ada Pokemon lain yang memenuhi syarat level & slot kosong)" << endl;
    }
}

adrMove getStrongestMove(ListParty LP, ListRelasi LR, int idPokemon) {
    adrParty P = searchPokemonByID(LP, idPokemon);
    if (P == nullptr) {
        cout << "[Info] Pokemon dengan ID " << idPokemon << " tidak ditemukan di Party." << endl;
        return nullptr;
    }

    adrMove strongest = nullptr;
    adrRelasi curr = LR.first;

    while (curr != nullptr) {
        if (curr->parent == P) {
            if (strongest == nullptr ||
                curr->child->info.power > strongest->info.power ||
                (curr->child->info.power == strongest->info.power &&
                 curr->child->info.pp > strongest->info.pp)) {
                strongest = curr->child;
            }
        }
        curr = curr->next;
    }

    if (strongest == nullptr) {
        cout << "[Info] " << P->info.nama << " belum memiliki jurus apapun." << endl;
        return nullptr;
    }

    cout << "\n[Jurus Terkuat] " << P->info.nama << " -> '"
         << strongest->info.namaMove << "' (ID: " << strongest->info.idMove
         << " | Elemen: " << strongest->info.elemen
         << " | Power: " << strongest->info.power
         << " | PP: " << strongest->info.pp << ")" << endl;

    return strongest;
}

void showAllPokemonMovesets(ListParty LP, ListRelasi LR) {
    cout << "\n================ RINGKASAN PARTY & MOVESET ================" << endl;
    if (LP.first == nullptr) {
        cout << "(Party masih kosong)" << endl;
        cout << "===========================================================" << endl;
        return;
    }

    adrParty currP = LP.first;
    int idx = 1;
    while (currP != nullptr) {
        Pokemon pk = currP->info;
        cout << idx << ". [ID:" << pk.idPokemon << "] " << pk.nama
             << (pk.isLead ? " [LEAD]" : "")
             << " | " << pk.elemen
             << " | Lv." << pk.level
             << " (EXP " << pk.exp << "/" << EXP_PER_LEVEL << ")"
             << " | HP: " << pk.hp << endl;

        int moveCount = 0;
        adrRelasi currR = LR.first;
        while (currR != nullptr) {
            if (currR->parent == currP) {
                moveCount++;
                Move m = currR->child->info;
                cout << "     - " << m.namaMove << " (Power: " << m.power
                     << ", PP: " << m.pp << ", Elemen: " << m.elemen << ")" << endl;
            }
            currR = currR->next;
        }
        if (moveCount == 0) {
            cout << "     (Belum memiliki jurus)" << endl;
        }

        currP = currP->next;
        idx++;
    }
    cout << "===========================================================" << endl;
}
