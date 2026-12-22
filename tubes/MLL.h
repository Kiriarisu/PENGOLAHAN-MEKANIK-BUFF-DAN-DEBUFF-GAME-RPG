#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED

#include <iostream>
#include <string>
#include <cstddef>
using namespace std;

/*
   - List Parent : data unit (karakter / musuh)
   - List Child  : data efek (katalog buff / debuff)
   - List Relasi : efek yang sedang aktif pada unit (hubungan M ke N)
*/

struct infoParent {
    string idUnit;
    string nama;
    int hp;
    int attack;
};

struct infoChild {
    string idEfek;
    string namaEfek;
    string tipe;
    int nilaiEfek;
};

struct infoRelasi {
    int sisaDurasi;
    int stackLevel;
};


// ---NODE---

struct elmParent;
struct elmChild;
struct elmRelasi;

typedef elmParent *addressParent;
typedef elmChild *addressChild;
typedef elmRelasi *addressRelasi;

struct elmParent {
    infoParent info;
    addressParent next;
};

struct elmChild {
    infoChild info;
    addressChild next;
};

struct elmRelasi {
    infoRelasi info;
    addressParent nextParent;
    addressChild nextChild;
    addressRelasi next;
};


// ---LIST---
struct listParent { addressParent first; };
struct listChild  { addressChild first; };
struct listRelasi { addressRelasi first; };

// --MEMBUAT LIST DAN ELEMEN--
void createList(listParent &LP, listChild &LC, listRelasi &LR);
addressParent newElmParent(infoParent x);
addressChild newElmChild(infoChild x);
addressRelasi newElmRelasi(infoRelasi x, addressParent P, addressChild C);

// ---INSERT---
void insertParent(listParent &LP, addressParent p);
void insertChild(listChild &LC, addressChild c);
bool insertRelation(listRelasi &LR, addressParent P, addressChild C, int durasi);

// ---DELETE---
bool deleteParent(listParent &LP, listRelasi &LR, addressParent P);
bool deleteChild(listChild &LC, listRelasi &LR, addressChild C);
bool deleteRelation(listRelasi &LR, addressParent P, addressChild C);

// ---FIND---
addressParent findParent(const listParent &LP, const string &idUnit);
addressChild findChild(const listChild &LC, const string &idEfek);
addressRelasi findRelation(const listRelasi &LR, addressParent P, addressChild C);

// ---SHOW---
void showAllParent(const listParent &LP);
void showAllChild(const listChild &LC);
void showChildOfParent(const listRelasi &LR, addressParent P);
void showParentOfChild(const listRelasi &LR, addressChild C);
void showAllParentWithChild(const listParent &LP, const listRelasi &LR);
void showAllChildWithParent(const listChild &LC, const listRelasi &LR);
void showInfoParent(addressParent p);
void showInfoChild(addressChild c);

// ---COUNT---
int countChildOfParent(const listRelasi &LR, addressParent P);
int countParentOfChild(const listRelasi &LR, addressChild C);
int countChildWithoutParent(const listChild &LC, const listRelasi &LR);
int countParentWithoutChild(const listParent &LP, const listRelasi &LR);

// ---EDIT---
bool editChildOfParent(listRelasi &LR, addressParent P, addressChild Cold, addressChild Cnew);
bool editParentOfChild(listRelasi &LR, addressChild C, addressParent Pold, addressParent Pnew);

// ---DEALOKASI---
void dealokasi(listParent &LP, listChild &LC, listRelasi &LR);

#endif // MLL_H_INCLUDED
