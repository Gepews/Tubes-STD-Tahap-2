#include "party.h"
#include <iomanip>

static void updateLeadStatus(ListParty &LP) {
    adrParty curr = LP.first;
    while (curr != nullptr) {
        curr->info.isLead = (curr == LP.first);
        curr = curr->next;
    }
}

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
        cout << "[GAGAL] Party sudah penuh (maksimal " << MAX_PARTY << " Pokemon)." << endl;
        return false;
    }

    if (searchPokemonByID(LP, data.idPokemon) != nullptr) {
        cout << "[GAGAL] Pokemon dengan ID " << data.idPokemon << " sudah ada di dalam Party." << endl;
        return false;
    }

    if (data.level < 1) data.level = 1;
    if (data.exp < 0) data.exp = 0;
    if (data.hp < 1) data.hp = 1;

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
    updateLeadStatus(LP);
    return true;
}

bool deleteByID(ListParty &LP, int idPokemon) {
    if (LP.first == nullptr) {
        cout << "[GAGAL] Party kosong, tidak ada Pokemon yang dapat dilepas." << endl;
        return false;
    }

    adrParty target = searchPokemonByID(LP, idPokemon);
    if (target == nullptr) {
        cout << "[GAGAL] Pokemon dengan ID " << idPokemon << " tidak ditemukan di dalam Party." << endl;
        return false;
    }

    if (target == LP.first && target == LP.last) {
        LP.first = nullptr;
        LP.last = nullptr;
    } else if (target == LP.first) {
        LP.first = target->next;
        LP.first->prev = nullptr;
    } else if (target == LP.last) {
        LP.last = target->prev;
        LP.last->next = nullptr;
    } else {
        target->prev->next = target->next;
        target->next->prev = target->prev;
    }

    delete target;
    LP.count--;
    updateLeadStatus(LP);
    return true;
}

void showPartyForward(ListParty LP) {
    cout << "================================================================================" << endl;
    cout << "  POKEMON PARTY (Traversal Maju: Lead -> Belakang) [" << LP.count << "/" << MAX_PARTY << "]" << endl;
    cout << "================================================================================" << endl;

    if (LP.first == nullptr) {
        cout << "  (Party masih kosong)" << endl;
        cout << "================================================================================" << endl;
        return;
    }

    cout << left
         << setw(6)  << "Slot"
         << setw(6)  << "ID"
         << setw(16) << "Nama"
         << setw(12) << "Elemen"
         << setw(8)  << "Level"
         << setw(8)  << "HP"
         << setw(12) << "EXP"
         << "Status" << endl;
    cout << "--------------------------------------------------------------------------------" << endl;

    adrParty curr = LP.first;
    int slot = 1;
    while (curr != nullptr) {
        string expStr = to_string(curr->info.exp) + "/" + to_string(EXP_PER_LEVEL);
        cout << left
             << setw(6)  << slot
             << setw(6)  << curr->info.idPokemon
             << setw(16) << curr->info.nama
             << setw(12) << curr->info.elemen
             << setw(8)  << curr->info.level
             << setw(8)  << curr->info.hp
             << setw(12) << expStr
             << (curr->info.isLead ? "[LEAD]" : "-") << endl;
        curr = curr->next;
        slot++;
    }
    cout << "================================================================================" << endl;
}

void showPartyBackward(ListParty LP) {
    cout << "================================================================================" << endl;
    cout << "  POKEMON PARTY (Traversal Mundur: Belakang -> Lead) [" << LP.count << "/" << MAX_PARTY << "]" << endl;
    cout << "================================================================================" << endl;

    if (LP.last == nullptr) {
        cout << "  (Party masih kosong)" << endl;
        cout << "================================================================================" << endl;
        return;
    }

    cout << left
         << setw(6)  << "Slot"
         << setw(6)  << "ID"
         << setw(16) << "Nama"
         << setw(12) << "Elemen"
         << setw(8)  << "Level"
         << setw(8)  << "HP"
         << setw(12) << "EXP"
         << "Status" << endl;
    cout << "--------------------------------------------------------------------------------" << endl;

    adrParty curr = LP.last;
    int slot = LP.count;
    while (curr != nullptr) {
        string expStr = to_string(curr->info.exp) + "/" + to_string(EXP_PER_LEVEL);
        cout << left
             << setw(6)  << slot
             << setw(6)  << curr->info.idPokemon
             << setw(16) << curr->info.nama
             << setw(12) << curr->info.elemen
             << setw(8)  << curr->info.level
             << setw(8)  << curr->info.hp
             << setw(12) << expStr
             << (curr->info.isLead ? "[LEAD]" : "-") << endl;
        curr = curr->prev;
        slot--;
    }
    cout << "================================================================================" << endl;
}

bool swapPartyPosition(ListParty &LP, int id1, int id2) {
    if (LP.count < 2) {
        cout << "[GAGAL] Minimal harus ada 2 Pokemon di Party untuk menukar posisi." << endl;
        return false;
    }

    if (id1 == id2) {
        cout << "[GAGAL] Tidak dapat menukar Pokemon dengan dirinya sendiri (ID " << id1 << ")." << endl;
        return false;
    }

    adrParty nodeA = searchPokemonByID(LP, id1);
    adrParty nodeB = searchPokemonByID(LP, id2);

    if (nodeA == nullptr || nodeB == nullptr) {
        cout << "[GAGAL] Salah satu atau kedua ID Pokemon tidak ditemukan di Party." << endl;
        return false;
    }

    if (nodeB->next == nodeA) {
        adrParty temp = nodeA;
        nodeA = nodeB;
        nodeB = temp;
    }

    if (nodeA->next == nodeB) {
        adrParty beforeA = nodeA->prev;
        adrParty afterB = nodeB->next;

        if (beforeA != nullptr) {
            beforeA->next = nodeB;
        } else {
            LP.first = nodeB;
        }

        if (afterB != nullptr) {
            afterB->prev = nodeA;
        } else {
            LP.last = nodeA;
        }

        nodeB->prev = beforeA;
        nodeB->next = nodeA;
        nodeA->prev = nodeB;
        nodeA->next = afterB;
    } else {
        adrParty prevA = nodeA->prev;
        adrParty nextA = nodeA->next;
        adrParty prevB = nodeB->prev;
        adrParty nextB = nodeB->next;

        if (prevA != nullptr) {
            prevA->next = nodeB;
        } else {
            LP.first = nodeB;
        }
        if (nextA != nullptr) {
            nextA->prev = nodeB;
        } else {
            LP.last = nodeB;
        }

        if (prevB != nullptr) {
            prevB->next = nodeA;
        } else {
            LP.first = nodeA;
        }
        if (nextB != nullptr) {
            nextB->prev = nodeA;
        } else {
            LP.last = nodeA;
        }

        nodeA->prev = prevB;
        nodeA->next = nextB;
        nodeB->prev = prevA;
        nodeB->next = nextA;
    }

    updateLeadStatus(LP);
    return true;
}

bool levelUpPokemon(ListParty &LP, int idPokemon, int hpGain) {
    if (hpGain < 0) {
        cout << "[GAGAL] Tambahan HP tidak boleh negatif." << endl;
        return false;
    }

    adrParty target = searchPokemonByID(LP, idPokemon);
    if (target == nullptr) {
        cout << "[GAGAL] Pokemon dengan ID " << idPokemon << " tidak ditemukan di dalam Party." << endl;
        return false;
    }

    target->info.level++;
    target->info.hp += hpGain;
    cout << "[LEVEL UP] " << target->info.nama
         << " naik ke Level " << target->info.level
         << " (HP +" << hpGain << " -> " << target->info.hp << ")" << endl;
    return true;
}

bool gainExpPokemon(ListParty &LP, int idPokemon, int expAmount) {
    if (expAmount <= 0) {
        cout << "[GAGAL] Jumlah EXP harus lebih dari 0." << endl;
        return false;
    }

    adrParty target = searchPokemonByID(LP, idPokemon);
    if (target == nullptr) {
        cout << "[GAGAL] Pokemon dengan ID " << idPokemon << " tidak ditemukan di dalam Party." << endl;
        return false;
    }

    target->info.exp += expAmount;
    cout << "[EXP] " << target->info.nama << " memperoleh +" << expAmount << " EXP." << endl;

    int levelsGained = 0;
    while (target->info.exp >= EXP_PER_LEVEL) {
        target->info.exp -= EXP_PER_LEVEL;
        target->info.level++;
        target->info.hp += 10;
        levelsGained++;

        cout << "  >>> LEVEL UP! " << target->info.nama
             << " naik ke Level " << target->info.level
             << " (HP +10 -> " << target->info.hp << ")" << endl;
    }

    if (levelsGained == 0) {
        cout << "  (Sisa " << (EXP_PER_LEVEL - target->info.exp)
             << " EXP lagi untuk naik ke Level " << (target->info.level + 1) << ")" << endl;
    }

    return true;
}
