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

/* ==========MENU=============== */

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

/* Spesifikasi: d. Delete Parent */

void menuDeleteParent(listParent &LP, listRelasi &LR) {
    addressParent P = findParent(LP, bacaTeks("ID Unit yang dihapus : "));
    if (P == NULL) {
        cout << "Gagal: unit tidak ditemukan.\n";
        return;
    }
    string nama = P->info.nama;
    if (deleteParent(LP, LR, P)) {
        cout << "Unit " << nama << " berhasil dihapus beserta seluruh relasinya.\n";
    }
}

/* Spesifikasi: e. Delete Child */

void menuDeleteChild(listChild &LC, listRelasi &LR) {
    addressChild C = findChild(LC, bacaTeks("ID Efek yang dihapus : "));
    if (C == NULL) {
        cout << "Gagal: efek tidak ditemukan.\n";
        return;
    }
    string nama = C->info.namaEfek;
    if (deleteChild(LC, LR, C)) {
        cout << "Efek " << nama << " berhasil dihapus beserta seluruh relasinya.\n";
    }
}

/* Spesifikasi: f. Delete Relation */

void menuDeleteRelation(const listParent &LP, const listChild &LC, listRelasi &LR) {
    addressParent P = findParent(LP, bacaTeks("ID Unit : "));
    if (P == NULL) { cout << "Gagal: unit tidak ditemukan.\n"; return; }
    addressChild C = findChild(LC, bacaTeks("ID Efek : "));
    if (C == NULL) { cout << "Gagal: efek tidak ditemukan.\n"; return; }
    if (deleteRelation(LR, P, C)) {
        cout << C->info.namaEfek << " berhasil dilepas dari " << P->info.nama << ".\n";
    } else {
        cout << "Gagal: " << P->info.nama << " tidak sedang terkena "
             << C->info.namaEfek << ".\n";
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

/* Spesifikasi: l. Show Child dari Parent Tertentu */

void menuShowChildOfParent(const listParent &LP, const listRelasi &LR) {
    addressParent P = findParent(LP, bacaTeks("ID Unit : "));
    if (P == NULL) { cout << "Unit tidak ditemukan.\n"; return; }
    showChildOfParent(LR, P);
}

/* Spesifikasi: m. Show Parent dari Child Tertentu */

void menuShowParentOfChild(const listChild &LC, const listRelasi &LR) {
    addressChild C = findChild(LC, bacaTeks("ID Efek : "));
    if (C == NULL) { cout << "Efek tidak ditemukan.\n"; return; }
    showParentOfChild(LR, C);
}

/* Spesifikasi: p. Count Child dari Parent Tertentu */

void menuCountChildOfParent(const listParent &LP, const listRelasi &LR) {
    addressParent P = findParent(LP, bacaTeks("ID Unit : "));
    if (P == NULL) { cout << "Unit tidak ditemukan.\n"; return; }
    cout << "Unit " << P->info.nama << " sedang terkena "
         << countChildOfParent(LR, P) << " efek.\n";
}

/* Spesifikasi: q. Count Parent dari Child Tertentu */

void menuCountParentOfChild(const listChild &LC, const listRelasi &LR) {
    addressChild C = findChild(LC, bacaTeks("ID Efek : "));
    if (C == NULL) { cout << "Efek tidak ditemukan.\n"; return; }
    cout << "Efek " << C->info.namaEfek << " sedang menempel pada "
         << countParentOfChild(LR, C) << " unit.\n";
}

/* Spesifikasi: r. Count Child yang Tidak Memiliki Parent */

void menuCountChildWithoutParent(const listChild &LC, const listRelasi &LR) {
    cout << "Jumlah efek yang belum diterapkan pada unit mana pun : "
         << countChildWithoutParent(LC, LR) << "\n";
}

/* Spesifikasi: s. Count Parent yang Tidak Memiliki Child */

void menuCountParentWithoutChild(const listParent &LP, const listRelasi &LR) {
    cout << "Jumlah unit yang tidak sedang terkena efek apa pun : "
         << countParentWithoutChild(LP, LR) << "\n";
}

/* Spesifikasi: t. Edit Relation (mengganti Child dari Parent tertentu) */

void menuEditChildOfParent(const listParent &LP, const listChild &LC, listRelasi &LR) {
    addressParent P = findParent(LP, bacaTeks("ID Unit      : "));
    if (P == NULL) { cout << "Gagal: unit tidak ditemukan.\n"; return; }
    addressChild Cold = findChild(LC, bacaTeks("ID Efek lama : "));
    if (Cold == NULL) { cout << "Gagal: efek lama tidak ditemukan.\n"; return; }
    if (findRelation(LR, P, Cold) == NULL) {
        cout << "Gagal: " << P->info.nama << " tidak sedang terkena "
             << Cold->info.namaEfek << ".\n";
        return;
    }
    addressChild Cnew = findChild(LC, bacaTeks("ID Efek baru : "));
    if (Cnew == NULL) { cout << "Gagal: efek baru tidak ditemukan.\n"; return; }
    if (Cnew == Cold) { cout << "Gagal: efek baru sama dengan efek lama.\n"; return; }
    if (findRelation(LR, P, Cnew) != NULL) {
        cout << "Gagal: " << P->info.nama << " sudah terkena "
             << Cnew->info.namaEfek << ".\n";
        return;
    }
    if (editChildOfParent(LR, P, Cold, Cnew)) {
        cout << "Efek " << Cold->info.namaEfek << " pada " << P->info.nama
             << " berhasil diganti menjadi " << Cnew->info.namaEfek << ".\n";
    }
}

/* Spesifikasi: t. Edit Relation (mengganti Parent dari Child tertentu) */

void menuEditParentOfChild(const listParent &LP, const listChild &LC, listRelasi &LR) {
    addressChild C = findChild(LC, bacaTeks("ID Efek      : "));
    if (C == NULL) { cout << "Gagal: efek tidak ditemukan.\n"; return; }
    addressParent Pold = findParent(LP, bacaTeks("ID Unit lama : "));
    if (Pold == NULL) { cout << "Gagal: unit lama tidak ditemukan.\n"; return; }
    if (findRelation(LR, Pold, C) == NULL) {
        cout << "Gagal: " << Pold->info.nama << " tidak sedang terkena "
             << C->info.namaEfek << ".\n";
        return;
    }
    addressParent Pnew = findParent(LP, bacaTeks("ID Unit baru : "));
    if (Pnew == NULL) { cout << "Gagal: unit baru tidak ditemukan.\n"; return; }
    if (Pnew == Pold) { cout << "Gagal: unit baru sama dengan unit lama.\n"; return; }
    if (findRelation(LR, Pnew, C) != NULL) {
        cout << "Gagal: " << Pnew->info.nama << " sudah terkena "
             << C->info.namaEfek << ".\n";
        return;
    }
    if (editParentOfChild(LR, C, Pold, Pnew)) {
        cout << "Efek " << C->info.namaEfek << " dipindahkan dari " << Pold->info.nama
             << " ke " << Pnew->info.nama << ".\n";
    }
}

/* Spesifikasi: t. Edit Relation */

void menuEditRelation(const listParent &LP, const listChild &LC, listRelasi &LR) {
    cout << "1. Ganti Child dari Parent Tertentu\n"
         << "2. Ganti Parent dari Child Tertentu\n";
    int pilih = bacaInt("Pilih : ", 1);
    if (pilih == 1) menuEditChildOfParent(LP, LC, LR);
    else if (pilih == 2) menuEditParentOfChild(LP, LC, LR);
    else cout << "Pilihan tidak tersedia.\n";
}

/* Fungsi  : tampilMenu */

void tampilMenu() {
    cout << "\n===== PENGOLAHAN MEKANIK BUFF DAN DEBUFF GAME RPG =====\n"
         << "1. Insert Parent (Unit)\n"
         << "2. Insert Child (Efek)\n"
         << "3. Insert Relation (Terapkan Efek ke Unit)\n"
         << "4. Delete Parent\n"
         << "5. Delete Child\n"
         << "6. Delete Relation (Lepas Efek dari Unit)\n"
         << "7. Find Parent\n"
         << "8. Find Child\n"
         << "9. Find Relation\n"
         << "10. Show All Parent\n"
         << "11. Show All Child\n"
         << "12. Show Child dari Parent Tertentu\n"
         << "13. Show Parent dari Child Tertentu\n"
         << "14. Show Setiap Parent beserta Child\n"
         << "15. Show Setiap Child beserta Parent\n"
         << "16. Count Child dari Parent Tertentu\n"
         << "17. Count Parent dari Child Tertentu\n"
         << "18. Count Child yang Tidak Memiliki Parent\n"
         << "19. Count Parent yang Tidak Memiliki Child\n"
         << "20. Edit Relation (Ganti Efek / Ganti Unit)\n"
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
            case 4: menuDeleteParent(LP, LR); break;
            case 5: menuDeleteChild(LC, LR); break;
            case 6: menuDeleteRelation(LP, LC, LR); break;
            case 7: menuFindParent(LP); break;
            case 8: menuFindChild(LC); break;
            case 9: menuFindRelation(LP, LC, LR); break;
            case 10: showAllParent(LP); break;
            case 11: showAllChild(LC); break;
            case 12: menuShowChildOfParent(LP, LR); break;
            case 13: menuShowParentOfChild(LC, LR); break;
            case 14: showAllParentWithChild(LP, LR); break;
            case 15: showAllChildWithParent(LC, LR); break;
            case 16: menuCountChildOfParent(LP, LR); break;
            case 17: menuCountParentOfChild(LC, LR); break;
            case 18: menuCountChildWithoutParent(LC, LR); break;
            case 19: menuCountParentWithoutChild(LP, LR); break;
            case 20: menuEditRelation(LP, LC, LR); break;
            case 0: cout << "Program selesai (Progress 3 - 100%).\n"; break;
            default: cout << "Menu tidak tersedia.\n";
        }
    } while (pilihan != 0);

    dealokasi(LP, LC, LR);
    return 0;
}
