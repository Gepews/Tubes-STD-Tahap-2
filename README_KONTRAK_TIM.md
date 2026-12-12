# Kontrak Integrasi Tim — Tubes Struktur Data Kelompok 12
**Topik:** Replikasi Mekanik Game Pokémon FireRed/LeafGreen (DLL + MLL)

Dokumen ini menjadi panduan integrasi antara **Anggota 1 (DLL)**, **Anggota 2 (MLL)**, dan **Anggota 3 (Main/Integrasi)**.

---

## 1. Status File Saat Ini

| File | Pemilik | Status | Keterangan |
| :--- | :--- | :--- | :--- |
| `party.h` | Kontrak Bersama (Anggota 1) | Siap pakai | Header ADT DLL (`Pokemon`, `ElmParty`, `ListParty`) |
| `moveset.h` | **Anggota 2** | **Selesai** | Header ADT MLL (`Move`, `ElmMove`, `ElmRelasi`, `ListMove`, `ListRelasi`) |
| `moveset.cpp` | **Anggota 2** | **Selesai** | Implementasi penuh modul MLL & validasi level/EXP |
| `party_mock.cpp` | Sementara (Anggota 2) | Mock | Hanya untuk test mandiri; **ganti dengan `party.cpp` Anggota 1** saat integrasi |
| `test_moveset.cpp` | **Anggota 2** | **Selesai** | Unit test mandiri untuk memverifikasi seluruh fitur MLL |

---

## 2. Panduan untuk Anggota 1 (Modul DLL — `party.cpp`)

1. Gunakan **`party.h`** sebagai header resmi tanpa mengubah nama `struct` maupun field utama (`idPokemon`, `nama`, `elemen`, `level`, `exp`, `hp`, `isLead`, `first`, `last`, `count`).
2. Implementasikan semua fungsi yang dideklarasikan di `party.h` ke dalam file baru bernama **`party.cpp`**:
   - Primitif: `createParty`, `createElmParty`, `insertLast` (maks. 6 Pokémon & ID unik), `deleteByID`, `searchPokemonByID`, `findPokemon`, `showPartyForward`, `showPartyBackward`.
   - Subprogram Utama: `swapPartyPosition` (update status `isLead` di `LP.first`), `levelUpPokemon`, dan `gainExpPokemon` (`EXP_PER_LEVEL = 100`).
3. **Catatan Arsitektur:** Karena `ListRelasi` terpisah di `moveset.h`, `ElmParty` **tidak perlu** menyimpan pointer relasi apapun.

---

## 3. Panduan untuk Anggota 3 (Integrasi & Console UI — `main.cpp`)

### A. Inisialisasi di `main()`
```cpp
ListParty LP;
ListMove LM;
ListRelasi LR;

createParty(LP);
createMoveList(LM);
createRelasiList(LR);
```

### B. Pemetaan Menu ke Fungsi Modul MLL (Anggota 2)
* **Menu Tambah Master Jurus:** `insertMove(LM, dataMove)`
* **Menu Lihat Semua Master Jurus:** `showAllMoves(LM)`
* **Menu Ajarkan Jurus ke Pokémon:** `connectMove(LP, LM, LR, idPokemon, idMove)`
  *(otomatis mengecek ID valid, duplikat, batas 4 jurus, dan syarat `level >= minLevel`)*
* **Menu Lupakan Jurus dari Pokémon:** `disconnectMove(LP, LM, LR, idPokemon, idMove)`
* **Menu Lihat Jurus Milik Pokémon / Find Move by Pokémon:**
  * Hanya jurus aktif: `showMovesByPokemon(LP, LR, idPokemon)`
  * Jurus aktif + jurus yang dapat dipelajari (masukan 1.4): `findMoveByPokemon(LP, LM, LR, idPokemon)`
* **Menu Cari Pokémon Berdasarkan Jurus:** `findPokemonByMove(LP, LM, LR, idMove)`
* **Menu Tampilkan Jurus Terkuat Pokémon:** `getStrongestMove(LP, LR, idPokemon)`
* **Menu Ringkasan Party & Moveset (opsional):** `showAllPokemonMovesets(LP, LR)`

### C. ATURAN WAJIB Saat Melepas Pokémon (*Release Pokémon* — Menu 4)
**SELALU panggil `deleteAllMovesOfPokemon` sebelum `deleteByID`** agar tidak terjadi *dangling pointer* atau *memory leak* di MLL:

```cpp
adrParty target = searchPokemonByID(LP, idPokemon);
if (target != nullptr) {
    deleteAllMovesOfPokemon(LR, target); // 1. Bersihkan semua relasi di MLL dulu
    deleteByID(LP, idPokemon);           // 2. Baru hapus node Pokémon di DLL
} else {
    cout << "Pokemon tidak ditemukan." << endl;
}
```

---

## 4. Cara Compile

* **Pengujian Mandiri Anggota 2 (sekarang):**
  ```bash
  g++ -std=c++17 -Wall -Wextra moveset.cpp party_mock.cpp test_moveset.cpp -o test_moveset.exe
  ./test_moveset.exe
  ```
* **Integrasi Final Tim (setelah Anggota 1 & 3 selesai):**
  ```bash
  g++ -std=c++17 -Wall -Wextra party.cpp moveset.cpp main.cpp -o pokemon_tubes.exe
  ./pokemon_tubes.exe
  ```
