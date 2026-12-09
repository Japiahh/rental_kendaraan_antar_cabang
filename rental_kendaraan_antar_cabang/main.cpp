#include "header.h"
int main() {
    ListCabang L;
    BST T;
    createListCabang(L);
    createBST(T);
    isiDataAwal(L, T);
    menuUtama(L, T);
    return 0;
}
