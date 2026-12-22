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

/* =================DELETE===================== */

/* Fungsi  : deleteRelasiNode (fungsi bantu internal) */
static void deleteRelasiNode(listRelasi &LR, addressRelasi prev, addressRelasi r) {
    if (prev == NULL) {
        LR.first = r->next;
    } else {
        prev->next = r->next;
    }
    delete r;
}

/* Spesifikasi: d. Delete Parent */

bool deleteParent(listParent &LP, listRelasi &LR, addressParent P) {
    addressParent prevP = NULL;         // cari P pada List Parent
    addressParent q = LP.first;
    while (q != NULL && q != P) {
        prevP = q;
        q = q->next;
    }
    if (q == NULL) return false;

    addressRelasi prevR = NULL;         // hapus semua relasi yang menunjuk ke P
    addressRelasi r = LR.first;
    while (r != NULL) {
        addressRelasi nxt = r->next;    // simpan next sebelum node dihapus
        if (r->nextParent == P) deleteRelasiNode(LR, prevR, r);
        else prevR = r;
        r = nxt;
    }

    if (prevP == NULL) LP.first = q->next;  // lepas P dari List Parent
    else prevP->next = q->next;
    delete q;
    return true;
}

/* Spesifikasi: e. Delete Child */

bool deleteChild(listChild &LC, listRelasi &LR, addressChild C) {
    addressChild prevC = NULL;          // cari C pada List Child
    addressChild q = LC.first;
    while (q != NULL && q != C) {
        prevC = q;
        q = q->next;
    }
    if (q == NULL) return false;

    addressRelasi prevR = NULL;         // hapus semua relasi yang menunjuk ke C
    addressRelasi r = LR.first;
    while (r != NULL) {
        addressRelasi nxt = r->next;
        if (r->nextChild == C) deleteRelasiNode(LR, prevR, r);
        else prevR = r;
        r = nxt;
    }

    if (prevC == NULL) LC.first = q->next;  // lepas C dari List Child
    else prevC->next = q->next;
    delete q;
    return true;
}

/* Spesifikasi: f. Delete Relation */

bool deleteRelation(listRelasi &LR, addressParent P, addressChild C) {
    addressRelasi prev = NULL;
    addressRelasi r = LR.first;
    while (r != NULL) {
        if (r->nextParent == P && r->nextChild == C) {
            deleteRelasiNode(LR, prev, r);
            return true;
        }
        prev = r;
        r = r->next;
    }
    return false;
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

/* Spesifikasi: l. Show Child dari Parent Tertentu */
void showChildOfParent(const listRelasi &LR, addressParent P) {
    cout << "\n=== EFEK PADA UNIT " << P->info.nama << " ===\n";
    bool ada = false;
    for (addressRelasi r = LR.first; r != NULL; r = r->next) {
        if (r->nextParent == P) {
            if (!ada) {
                cout << left << setw(8) << "ID" << setw(18) << "Nama Efek"
                     << setw(10) << "Tipe" << setw(8) << "Nilai" << "\n";
                ada = true;
            }
            addressChild c = r->nextChild;
            cout << left << setw(8) << c->info.idEfek << setw(18) << c->info.namaEfek
                 << setw(10) << c->info.tipe << setw(8) << c->info.nilaiEfek << "\n";
        }
    }
    if (!ada) cout << "(unit tidak sedang terkena efek apa pun)\n";
}

/* Spesifikasi: m. Show Parent dari Child Tertentu */
void showParentOfChild(const listRelasi &LR, addressChild C) {
    cout << "\n=== UNIT YANG TERKENA EFEK " << C->info.namaEfek << " ===\n";
    bool ada = false;
    for (addressRelasi r = LR.first; r != NULL; r = r->next) {
        if (r->nextChild == C) {
            if (!ada) {
                cout << left << setw(8) << "ID" << setw(18) << "Nama"
                     << setw(8) << "HP" << setw(8) << "Attack" << "\n";
                ada = true;
            }
            addressParent p = r->nextParent;
            cout << left << setw(8) << p->info.idUnit << setw(18) << p->info.nama
                 << setw(8) << p->info.hp << setw(8) << p->info.attack << "\n";
        }
    }
    if (!ada) cout << "(belum ada unit yang terkena efek ini)\n";
}

/* Spesifikasi: n. Show Setiap Parent beserta Child (dan info relasi) */
void showAllParentWithChild(const listParent &LP, const listRelasi &LR) {
    cout << "\n=== SETIAP UNIT BESERTA EFEKNYA ===\n";
    if (LP.first == NULL) {
        cout << "(belum ada unit)\n";
        return;
    }
    for (addressParent p = LP.first; p != NULL; p = p->next) {
        cout << "\n" << p->info.idUnit << " - " << p->info.nama
             << " (HP " << p->info.hp << ", Attack " << p->info.attack << ")\n";
        bool ada = false;
        for (addressRelasi r = LR.first; r != NULL; r = r->next) {
            if (r->nextParent == p) {
                if (!ada) {
                    cout << "  " << left << setw(8) << "ID" << setw(18) << "Nama Efek"
                         << setw(10) << "Tipe" << setw(8) << "Nilai"
                         << setw(8) << "Durasi" << setw(8) << "Stack" << "\n";
                    ada = true;
                }
                addressChild c = r->nextChild;
                cout << "  " << left << setw(8) << c->info.idEfek << setw(18) << c->info.namaEfek
                     << setw(10) << c->info.tipe << setw(8) << c->info.nilaiEfek
                     << setw(8) << r->info.sisaDurasi << setw(8) << r->info.stackLevel << "\n";
            }
        }
        if (!ada) cout << "  (tidak memiliki efek)\n";
    }
}

/* Spesifikasi: o. Show Setiap Child beserta Parent (dan info relasi) */
void showAllChildWithParent(const listChild &LC, const listRelasi &LR) {
    cout << "\n=== SETIAP EFEK BESERTA UNITNYA ===\n";
    if (LC.first == NULL) {
        cout << "(belum ada efek)\n";
        return;
    }
    for (addressChild c = LC.first; c != NULL; c = c->next) {
        cout << "\n" << c->info.idEfek << " - " << c->info.namaEfek
             << " (" << c->info.tipe << ", nilai " << c->info.nilaiEfek << ")\n";
        bool ada = false;
        for (addressRelasi r = LR.first; r != NULL; r = r->next) {
            if (r->nextChild == c) {
                if (!ada) {
                    cout << "  " << left << setw(8) << "ID" << setw(18) << "Nama"
                         << setw(8) << "HP" << setw(8) << "Attack"
                         << setw(8) << "Durasi" << setw(8) << "Stack" << "\n";
                    ada = true;
                }
                addressParent p = r->nextParent;
                cout << "  " << left << setw(8) << p->info.idUnit << setw(18) << p->info.nama
                     << setw(8) << p->info.hp << setw(8) << p->info.attack
                     << setw(8) << r->info.sisaDurasi << setw(8) << r->info.stackLevel << "\n";
            }
        }
        if (!ada) cout << "  (tidak dikenakan pada unit mana pun)\n";
    }
}

/* ==========COUNT=========== */

/* Spesifikasi: p. Count Child dari Parent Tertentu */
int countChildOfParent(const listRelasi &LR, addressParent P) {
    int jumlah = 0;
    for (addressRelasi r = LR.first; r != NULL; r = r->next) {
        if (r->nextParent == P) jumlah++;
    }
    return jumlah;
}

/* Spesifikasi: q. Count Parent dari Child Tertentu */
int countParentOfChild(const listRelasi &LR, addressChild C) {
    int jumlah = 0;
    for (addressRelasi r = LR.first; r != NULL; r = r->next) {
        if (r->nextChild == C) jumlah++;
    }
    return jumlah;
}

/* Spesifikasi: r. Count Child yang Tidak Memiliki Parent */
int countChildWithoutParent(const listChild &LC, const listRelasi &LR) {
    int jumlah = 0;
    for (addressChild c = LC.first; c != NULL; c = c->next) {
        bool punyaParent = false;
        for (addressRelasi r = LR.first; r != NULL && !punyaParent; r = r->next) {
            if (r->nextChild == c) punyaParent = true;
        }
        if (!punyaParent) jumlah++;
    }
    return jumlah;
}

/* Spesifikasi: s. Count Parent yang Tidak Memiliki Child */
int countParentWithoutChild(const listParent &LP, const listRelasi &LR) {
    int jumlah = 0;
    for (addressParent p = LP.first; p != NULL; p = p->next) {
        bool punyaChild = false;
        for (addressRelasi r = LR.first; r != NULL && !punyaChild; r = r->next) {
            if (r->nextParent == p) punyaChild = true;
        }
        if (!punyaChild) jumlah++;
    }
    return jumlah;
}

/* ==========EDIT=========== */

/* Spesifikasi: t. Edit Relation (mengganti Child dari Parent tertentu) */

bool editChildOfParent(listRelasi &LR, addressParent P, addressChild Cold, addressChild Cnew) {
    addressRelasi r = findRelation(LR, P, Cold);
    if (r == NULL) return false;                        // relasi lama tidak ada
    if (findRelation(LR, P, Cnew) != NULL) return false;  // relasi baru sudah ada
    r->nextChild = Cnew;
    return true;
}

/* Spesifikasi: t. Edit Relation (mengganti Parent dari Child tertentu) */

bool editParentOfChild(listRelasi &LR, addressChild C, addressParent Pold, addressParent Pnew) {
    addressRelasi r = findRelation(LR, Pold, C);
    if (r == NULL) return false;                        // relasi lama tidak ada
    if (findRelation(LR, Pnew, C) != NULL) return false;  // relasi baru sudah ada
    r->nextParent = Pnew;
    return true;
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
