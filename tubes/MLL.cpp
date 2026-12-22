#include "MLL.h"
#include <iomanip>

/* ==========PEMBENTUKAN LIST DAN ELEMEN================== */

/* Fungsi     : createList */

void createList(listParent &LP, listChild &LC, listRelasi &LR) {
    LP.first = NULL;
    LC.first = NULL;
    LR.first = NULL;
}

/* Fungsi  : newElmParent */

addressParent newElmParent(infoParent x) {
    addressParent p = new elmParent;
    p->info = x;
    p->next = NULL;
    return p;
}

/* Fungsi  : newElmChild  */

addressChild newElmChild(infoChild x) {
    addressChild c = new elmChild;
    c->info = x;
    c->next = NULL;
    return c;
}

/* Fungsi  : newElmRelasi */

addressRelasi newElmRelasi(infoRelasi x, addressParent P, addressChild C) {
    addressRelasi r = new elmRelasi;
    r->info = x;
    r->nextParent = P;
    r->nextChild = C;
    r->next = NULL;
    return r;
}

/* =================INSERT===================== */

/* Spesifikasi: a. Insert Parent */

void insertParent(listParent &LP, addressParent p) {
    if (LP.first == NULL) {
        LP.first = p;
    } else {
        addressParent q = LP.first;
        while (q->next != NULL) q = q->next;
        q->next = p;
    }
}

/* Spesifikasi: b. Insert Child */
void insertChild(listChild &LC, addressChild c) {
    if (LC.first == NULL) {
        LC.first = c;
    } else {
        addressChild q = LC.first;
        while (q->next != NULL) q = q->next;
        q->next = c;
    }
}

/* Fungsi  : insertLastRelasi (fungsi bantu internal) */
static void insertLastRelasi(listRelasi &LR, addressRelasi r) {
    if (LR.first == NULL) {
        LR.first = r;
    } else {
        addressRelasi q = LR.first;
        while (q->next != NULL) q = q->next;
        q->next = r;
    }
}

/* Spesifikasi: c. Insert Relation */

bool insertRelation(listRelasi &LR, addressParent P, addressChild C, int durasi) {
    addressRelasi r = findRelation(LR, P, C);
    if (r != NULL) {                    // efek yang sama kena lagi -> stack
        r->info.stackLevel++;
        r->info.sisaDurasi = durasi;
        return false;
    }
    infoRelasi x;                       // relasi baru
    x.sisaDurasi = durasi;
    x.stackLevel = 1;
    insertLastRelasi(LR, newElmRelasi(x, P, C));
    return true;
}

/* ===============FIND============= */

/* Spesifikasi: g. Find Parent */
addressParent findParent(const listParent &LP, const string &idUnit) {
    addressParent p = LP.first;
    while (p != NULL) {
        if (p->info.idUnit == idUnit) return p;
        p = p->next;
    }
    return NULL;
}

/* Spesifikasi: h. Find Child */

addressChild findChild(const listChild &LC, const string &idEfek) {
    addressChild c = LC.first;
    while (c != NULL) {
        if (c->info.idEfek == idEfek) return c;
        c = c->next;
    }
    return NULL;
}

/* Spesifikasi: i. Find Relation */

addressRelasi findRelation(const listRelasi &LR, addressParent P, addressChild C) {
    addressRelasi r = LR.first;
    while (r != NULL) {
        if (r->nextParent == P && r->nextChild == C) return r;
        r = r->next;
    }
    return NULL;
}

/* ==========SHOW=========== */

/* Fungsi   : showInfoParent (fungsi bantu) */

void showInfoParent(addressParent p) {
    cout << "  ID Unit : " << p->info.idUnit << "\n"
         << "  Nama    : " << p->info.nama << "\n"
         << "  HP      : " << p->info.hp << "\n"
         << "  Attack  : " << p->info.attack << "\n";
}

/* Fungsi     : showInfoChild (fungsi bantu) */
void showInfoChild(addressChild c) {
    cout << "  ID Efek    : " << c->info.idEfek << "\n"
         << "  Nama Efek  : " << c->info.namaEfek << "\n"
         << "  Tipe       : " << c->info.tipe << "\n"
         << "  Nilai Efek : " << c->info.nilaiEfek << "\n";
}

/* Spesifikasi: j. Show All Parent */
void showAllParent(const listParent &LP) {
    cout << "\n=== DAFTAR UNIT (PARENT) ===\n";
    if (LP.first == NULL) {
        cout << "(belum ada unit)\n";
        return;
    }
    cout << left << setw(8) << "ID" << setw(18) << "Nama"
         << setw(8) << "HP" << setw(8) << "Attack" << "\n";
    for (addressParent p = LP.first; p != NULL; p = p->next) {
        cout << left << setw(8) << p->info.idUnit << setw(18) << p->info.nama
             << setw(8) << p->info.hp << setw(8) << p->info.attack << "\n";
    }
}

/* Spesifikasi: k. Show All Child */
void showAllChild(const listChild &LC) {
    cout << "\n=== DAFTAR EFEK (CHILD) ===\n";
    if (LC.first == NULL) {
        cout << "(belum ada efek)\n";
        return;
    }
    cout << left << setw(8) << "ID" << setw(18) << "Nama Efek"
         << setw(10) << "Tipe" << setw(8) << "Nilai" << "\n";
    for (addressChild c = LC.first; c != NULL; c = c->next) {
        cout << left << setw(8) << c->info.idEfek << setw(18) << c->info.namaEfek
             << setw(10) << c->info.tipe << setw(8) << c->info.nilaiEfek << "\n";
    }
}

/* ============DEALOKASI================ */

/* Fungsi  : dealokasi */

void dealokasi(listParent &LP, listChild &LC, listRelasi &LR) {
    while (LR.first != NULL) {
        addressRelasi r = LR.first;
        LR.first = r->next;
        delete r;
    }
    while (LP.first != NULL) {
        addressParent p = LP.first;
        LP.first = p->next;
        delete p;
    }
    while (LC.first != NULL) {
        addressChild c = LC.first;
        LC.first = c->next;
        delete c;
    }
}
