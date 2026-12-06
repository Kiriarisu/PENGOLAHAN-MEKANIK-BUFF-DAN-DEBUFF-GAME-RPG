#include "MLL.h"
#include <cstdlib>


/* Fungsi : bacaTeks*/

string bacaTeks(const string &prompt) {
    string s;
    while (true) {
        cout << prompt;
        if (!getline(cin, s)) exit(0);
        if (!s.empty()) return s;
        cout << "Input tidak boleh kosong.\n";
    }
}

/* Fungsi  : bacaInt*/

int bacaInt(const string &prompt, int minVal) {
    string s;
    while (true) {
        cout << prompt;
        if (!getline(cin, s)) exit(0);
        try {
            size_t pos = 0;
            int v = stoi(s, &pos);
            if (pos == s.size() && v >= minVal) return v;
        } catch (...) {
        }
        cout << "Input tidak valid. Masukkan bilangan bulat >= " << minVal << ".\n";
    }
}

/*==========MENU===============

/* Spesifikasi: a. Insert Parent */

void menuInsertParent(listParent &LP) {
    infoParent x;
    x.idUnit = bacaTeks("ID Unit      : ");
    if (findParent(LP, x.idUnit) != NULL) {
        cout << "Gagal: ID unit sudah digunakan.\n";
        return;
    }
    x.nama   = bacaTeks("Nama         : ");
    x.hp     = bacaInt("HP           : ", 0);
    x.attack = bacaInt("Attack       : ", 0);
    insertParent(LP, newElmParent(x));
    cout << "Unit " << x.nama << " berhasil ditambahkan.\n";
}

/* Spesifikasi: b. Insert Child */

void menuInsertChild(listChild &LC) {
    infoChild x;
    x.idEfek = bacaTeks("ID Efek      : ");
    if (findChild(LC, x.idEfek) != NULL) {
        cout << "Gagal: ID efek sudah digunakan.\n";
        return;
    }
    x.namaEfek = bacaTeks("Nama Efek    : ");
    int t = 0;
    while (t != 1 && t != 2) t = bacaInt("Tipe (1=Buff, 2=Debuff) : ", 1);
    x.tipe = (t == 1) ? "Buff" : "Debuff";
    x.nilaiEfek = bacaInt("Nilai Efek   : ", 0);
    insertChild(LC, newElmChild(x));
    cout << "Efek " << x.namaEfek << " berhasil ditambahkan.\n";
}

/* Spesifikasi: c. Insert Relation */

void menuInsertRelation(const listParent &LP, const listChild &LC, listRelasi &LR) {
    addressParent P = findParent(LP, bacaTeks("ID Unit      : "));
    if (P == NULL) {
        cout << "Gagal: unit tidak ditemukan.\n";
        return;
    }
    addressChild C = findChild(LC, bacaTeks("ID Efek      : "));
    if (C == NULL) {
        cout << "Gagal: efek tidak ditemukan.\n";
        return;
    }
    int durasi = bacaInt("Durasi (giliran) : ", 1);
    if (insertRelation(LR, P, C, durasi)) {
        cout << P->info.nama << " terkena " << C->info.namaEfek << " (stack 1).\n";
    } else {
        addressRelasi r = findRelation(LR, P, C);
        cout << C->info.namaEfek << " pada " << P->info.nama
             << " bertambah stack menjadi " << r->info.stackLevel
             << ", durasi di-reset ke " << r->info.sisaDurasi << ".\n";
    }
}

/* Spesifikasi: g. Find Parent*/

void menuFindParent(const listParent &LP) {
    addressParent p = findParent(LP, bacaTeks("ID Unit yang dicari : "));
    if (p == NULL) cout << "Unit tidak ditemukan.\n";
    else { cout << "Unit ditemukan:\n"; showInfoParent(p); }
}

/* Spesifikasi: h. Find Child */

void menuFindChild(const listChild &LC) {
    addressChild c = findChild(LC, bacaTeks("ID Efek yang dicari : "));
    if (c == NULL) cout << "Efek tidak ditemukan.\n";
    else { cout << "Efek ditemukan:\n"; showInfoChild(c); }
}

/* Spesifikasi: i. Find Relation */

void menuFindRelation(const listParent &LP, const listChild &LC, const listRelasi &LR) {
    addressParent P = findParent(LP, bacaTeks("ID Unit : "));
    if (P == NULL) { cout << "Unit tidak ditemukan.\n"; return; }
    addressChild C = findChild(LC, bacaTeks("ID Efek : "));
    if (C == NULL) { cout << "Efek tidak ditemukan.\n"; return; }
    addressRelasi r = findRelation(LR, P, C);
    if (r == NULL) {
        cout << P->info.nama << " TIDAK sedang terkena " << C->info.namaEfek << ".\n";
    } else {
        cout << P->info.nama << " sedang terkena " << C->info.namaEfek
             << " (stack " << r->info.stackLevel
             << ", sisa durasi " << r->info.sisaDurasi << ").\n";
    }
}

/* Fungsi  : tampilMenu */

void tampilMenu() {
    cout << "\n===== PENGOLAHAN MEKANIK BUFF DAN DEBUFF GAME RPG =====\n"
         << "1. Insert Parent (Unit)\n"
         << "2. Insert Child (Efek)\n"
         << "3. Insert Relation (Terapkan Efek ke Unit)\n"
         << "4. Find Parent\n"
         << "5. Find Child\n"
         << "6. Find Relation\n"
         << "7. Show All Parent\n"
         << "8. Show All Child\n"
         << "0. Keluar\n";
}

/* ======MAIN======= */

/* Fungsi  : main */

int main() {
    listParent LP;
    listChild LC;
    listRelasi LR;
    createList(LP, LC, LR);

    int pilihan;
    do {
        tampilMenu();
        pilihan = bacaInt("Pilih menu : ", 0);
        switch (pilihan) {
            case 1: menuInsertParent(LP); break;
            case 2: menuInsertChild(LC); break;
            case 3: menuInsertRelation(LP, LC, LR); break;
            case 4: menuFindParent(LP); break;
            case 5: menuFindChild(LC); break;
            case 6: menuFindRelation(LP, LC, LR); break;
            case 7: showAllParent(LP); break;
            case 8: showAllChild(LC); break;
            case 0: cout << "Program selesai (Progress 1 - 40%).\n"; break;
            default: cout << "Menu tidak tersedia.\n";
        }
    } while (pilihan != 0);

    dealokasi(LP, LC, LR);
    return 0;
}
