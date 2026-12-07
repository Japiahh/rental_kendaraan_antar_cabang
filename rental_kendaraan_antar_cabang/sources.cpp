#include"header.h"
void createListCabang(ListCabang &L){
    L.first = nullptr;
}
void createBST(BST &T) {
    T.root = nullptr;
}
adrCabang createElmCabang(string kode, string kota, string alamat) {
    adrCabang P;
    P = new elmCabang;
    P->info.kode = kode;
    P->info.kota = kota;
    P->info.alamat = alamat;
    P->next = nullptr;
    P->firstChild = nullptr;
    return P;
}
adrKendaraan createElmKendaraan(string plat, string jenis, int tarif) {
    adrKendaraan P;
    P = new Kendaraan;
    P->info.plat = plat;
    P->info.jenis = jenis;
    P->info.tarif = tarif;
    P->info.tersedia = true;
    P->next = nullptr;
    return P;
}
adrNode createNode(int kode, string plat, string penyewa, int lama, int total) {
    adrNode P;
    P = new nodeBST;
    P->info.kode = kode;
    P->info.plat = plat;
    P->info.penyewa = penyewa;
    P->info.lama = lama;
    P->info.total = total;
    P->left = nullptr;
    P->right = nullptr;
    return P;
}
void insertLastCabang(ListCabang &L, adrCabang P) {
    adrCabang Q;
    if (L.first == NULL) {
        L.first = P;
    } else {
        Q = L.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = P;
    }
}
}
void insertFirstKendaraan(adrCabang P, adrKendaraan C) {
    if (P != NULL) {
        C->next = P->firstChild;
        P->firstChild = C;
    }
}
void insertBST(adrNode &root, adrNode N) {

}
adrCabang findCabang(ListCabang L, string kode) {
    adrCabang P;
    P= L.first;
    while (P != NULL && P->info.kode != kode) {
        P = P->next;
    }
    return P;
}
adrKendaraan findKendaraan(adrCabang P, string plat) {
    adrKendaraan C;
    C = nullptr;
    if (P != nullptr) {
        C = P->firstChild;
        while (C != nullptr && C->info.plat != plat) {
            C = C->next;
        }
    }
    return C;
}
adrKendaraan findKendaraanGlobal(ListCabang L, string plat, adrCabang &P) {
    adrKendaraan C;
    adrCabang Q;
    C = nullptr;
    Q = L.first;
    p = nullptr;
    while (Q != nullptr && C == nullptr) {
        C = findKendaraan(Q, plat);
        if (C != nullptr) {
            P = Q;
        }
        Q = Q->next;
    }
    return C;
}
bool isBerelasi(ListCabang L, string kodeCabang, string plat) {
    adrCabang P;
    P = findCabang(L, kodeCabang);
    return (findKendaraan(P, plat) != nullptr);
}
adrNode searchBST(adrNode root, int kode) {
    adrNode hasil;
    hasil = nullptr;
    if (root != nullptr) {
        if (kode == root->info.kode) {
            hasil = root;
        } else if (kode < root->info.kode) {
            hasil = searchBST(root->left, kode);
        } else {
            hasil = searchBST(root->right, kode);
        }
    }
    return hasil;
}
void deleteCabang(ListCabang &L, string kode) {
    adrCabang P;
    adrCabang prev;
    prev = nullptr;
    P = L.first;
    while (P != nullptr && P->info.kode != kode) {
        prev = P;
        P = P->next;
    }
    if (P != nullptr) {
        if (prev == nullptr) {
            L.first = P->next;
        } else {
            prev->next = P->next;
        }
        P->next = nullptr;
    }
}
void deleteKendaraan(adrCabang P, string plat) {
    adrKendaraan C;
    hapusRelasi(P, plat, C);
}
void hapusRelasi(adrCabang P, string plat, adrKendaraan &C) {
    adrKendaraan q, prev;
    C = nullptr;
    if (P != nullptr) {
        q = P->firstChild;
        prev = nullptr;
        while (q != nullptr && q->info.plat != plat) {
            prev = q;
            q = q->next;
        }
        if (q != nullptr) {
            if (prev == nullptr) {
                P->firstChild = q->next;
            } else {
                prev->next = q->next;
            }
            q->next = nullptr;
            C = q;
        }
    }
}
void tampilKendaraan(adrKendaraan C) {
    cout << C->info.plat << " | " << C->info.jenis << " | Rp" << C->info.tarif << "/hari | ";
    if (C->info.tersedia) {
        cout << "Tersedia";
    } else {
        cout << "Tidak tersedia";
    }
    cout << endl;
}
void showCabangBesertaKendaraan(ListCabang L) {
    adrCabang P;
    adrKendaraan C;
    P = L.first;
    if (P == nullptr) {
        cout << "Belum ada cabang." << endl;
    }
    while (P != nullptr) {
        cout << "[" << P->info.kode << "] " << P->info.kota << " - " << P->info.alamat << endl;
        C = P->firstChild;
        if (C == nullptr) {
            cout << "    (belum ada kendaraan)" << endl;
        }
        while (C != nullptr {
            cout << "    - ";
            tampilKendaraan(C);
            C = C->next;
        }
        P = P->next;
    }
}
void showKendaraanBesertaCabang(ListCabang L) {
    adrCabang P;
    adrKendaraan C;
    int n;
    P = L.first;
    n = 0;
    while (P != nullptr) {
        C = P->firstChild;
        while (C != nullptr) {
            tampilKendaraan(C);
            cout << "    -> Cabang [" << P->info.kode << "] " << P->info.kota << endl;
            n = n + 1;
            C = C->next;
        }
        P = P->next;
    }
    if (n == 0) {
        cout << "Belum ada kendaraan." << endl;
    }
}
int countChild(adrCabang P) {
    int n;
    adrKendaraan C;
    n = 0;
    if (P != nullptr) {
        C = P->firstChild;
        while (C != nullptr) {
            n = n + 1;
            C = C->next;
        }
    }
    return n;
}
int countParentOfChild(ListCabang L, string plat) {
    int n;
    adrCabang P;
    n = 0;
    P = L.first;
    while (P != nullptr) {
        if (findKendaraan(P, plat) != nullptr) {
            n = n + 1;
        }
        P = P->next;
    }
    return n;
}
int hitungTersedia(adrCabang P) {
    int n;
    adrKendaraan C;
    n = 0;
    if (P != nullptr) {
        C = P->firstChild;
        while (C != nullptr) {
            if (C->info.tersedia) {
                n = n + 1;
            }
            C = C->next;
        }
    }
    return n;
}
void inOrder(adrNode root) {
    if (root != nullptr) {
        inOrder(root->left);
        tampilTransaksi(root->info);
        inOrder(root->right);
}
void preOrder(adrNode root) {
    if (root != NULL) {
        tampilTransaksi(root->info);
        preOrder(root->left);
        preOrder(root->right);
    }
}
void postOrder(adrNode root) {
    if (root != NULL) {
        postOrder(root->left);
        postOrder(root->right);
        tampilTransaksi(root->info);
    }
}
adrNode minNode(adrNode root) {
    adrNode p;
    p = root;
    while (p != nullptr && p->left != nullptr) {
        p = p->left;
    }
    return p;
}
adrNode maxNode(adrNode root) {
    adrNode p;
    p = root;
    while (p != nullptr && p->right != nullptr) {
        p = p->right;
    }
    return p;
}
int tinggiBST(adrNode root) {
    int h, a, b;
    h = 0;
    if (root != nullptr) {
        a = tinggiBST(root->left);
        b = tinggiBST(root->right);
        if (a > b) {
            h = a + 1;
        } else {
            h = b + 1;
        }
    }
    return h;
}
int jumlahNode(adrNode root) {
    int n;
    n = 0;
    if (root != nullptr) {
        n = 1 + jumlahNode(root->left) + jumlahNode(root->right);
    }
    return n;
}
void tampilTransaksi(Transaksi X) {
    cout << "#" << X.kode << " | " << X.plat << " | " << X.penyewa << " | " << X.lama << " hari | Rp" << X.total << endl;
}
void pindahKendaraan(ListCabang &L, string kodeAsal, string kodeTujuan, string plat, bool &berhasil) {

}
void showCabangTersedia(ListCabang L, bool terbanyak) {

}
void rekomendasiTermurah(ListCabang L, string jenis) {

}
int hitungBiaya(int tarif, int lama) {

}
void tambahTransaksi(ListCabang L, BST &T, int kode, string plat, string penyewa, int lama, int &status) {

}
void prosesTransaksi(ListCabang L, BST T, int kode, bool &berhasil) {

}
void showRangeTransaksi(adrNode root, int batasBawah, int batasAtas, int &totalPendapatan, int &banyak) {

}
void riwayatPelanggan(adrNode root, string penyewa, int &totalBiaya, int &banyak) {

}
