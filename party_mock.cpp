#include "party.h"

// ============================================================================
// MOCK IMPLEMENTATION — HANYA UNTUK PENGUJIAN MANDIRI ANGGOTA 2 (MLL)
// Saat integrasi tim, GANTI file ini dengan `party.cpp` buatan Anggota 1!
// ============================================================================

void createParty(ListParty &LP) {
    LP.first = nullptr;
    LP.last = nullptr;
    LP.count = 0;
}

adrParty createElmParty(Pokemon data) {
    adrParty P = new ElmParty;
    P->info = data;
    P->next = nullptr;
    P->prev = nullptr;
    return P;
}

adrParty searchPokemonByID(ListParty LP, int idPokemon) {
    adrParty curr = LP.first;
    while (curr != nullptr) {
        if (curr->info.idPokemon == idPokemon) {
            return curr;
        }
        curr = curr->next;
    }
    return nullptr;
}

adrParty findPokemon(ListParty LP, int idPokemon) {
    return searchPokemonByID(LP, idPokemon);
}

bool insertLast(ListParty &LP, Pokemon data) {
    if (LP.count >= MAX_PARTY) {
        return false;
    }
    if (searchPokemonByID(LP, data.idPokemon) != nullptr) {
        return false;
    }

    data.isLead = (LP.first == nullptr);
    adrParty P = createElmParty(data);

    if (LP.first == nullptr) {
        LP.first = P;
        LP.last = P;
    } else {
        P->prev = LP.last;
        LP.last->next = P;
        LP.last = P;
    }
    LP.count++;
    return true;
}

bool deleteByID(ListParty &LP, int idPokemon) {
    adrParty P = searchPokemonByID(LP, idPokemon);
    if (P == nullptr) {
        return false;
    }

    if (P == LP.first && P == LP.last) {
        LP.first = nullptr;
        LP.last = nullptr;
    } else if (P == LP.first) {
        LP.first = P->next;
        LP.first->prev = nullptr;
        LP.first->info.isLead = true;
    } else if (P == LP.last) {
        LP.last = P->prev;
        LP.last->next = nullptr;
    } else {
        P->prev->next = P->next;
        P->next->prev = P->prev;
    }

    delete P;
    LP.count--;
    return true;
}

bool levelUpPokemon(ListParty &LP, int idPokemon, int hpGain) {
    adrParty P = searchPokemonByID(LP, idPokemon);
    if (P == nullptr) {
        return false;
    }
    P->info.level++;
    P->info.hp += hpGain;
    return true;
}

bool gainExpPokemon(ListParty &LP, int idPokemon, int expAmount) {
    adrParty P = searchPokemonByID(LP, idPokemon);
    if (P == nullptr || expAmount <= 0) {
        return false;
    }
    P->info.exp += expAmount;
    while (P->info.exp >= EXP_PER_LEVEL) {
        P->info.exp -= EXP_PER_LEVEL;
        P->info.level++;
        P->info.hp += 10;
    }
    return true;
}

void showPartyForward(ListParty LP) {
    adrParty curr = LP.first;
    while (curr != nullptr) {
        cout << "[" << curr->info.idPokemon << "] " << curr->info.nama
             << " Lv." << curr->info.level << endl;
        curr = curr->next;
    }
}

void showPartyBackward(ListParty LP) {
    adrParty curr = LP.last;
    while (curr != nullptr) {
        cout << "[" << curr->info.idPokemon << "] " << curr->info.nama
             << " Lv." << curr->info.level << endl;
        curr = curr->prev;
    }
}

bool swapPartyPosition(ListParty &LP, int id1, int id2) {
    (void)LP; (void)id1; (void)id2;
    return false; // Diimplementasikan oleh Anggota 1
}
