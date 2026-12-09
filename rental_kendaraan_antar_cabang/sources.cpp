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
    P = new elmKendaraan;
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
void insertFirstKendaraan(adrCabang P, adrKendaraan C) {
    if (P != NULL) {
        C->next = P->firstChild;
        P->firstChild = C;
    }
}
void insertBST(adrNode &root, adrNode N) {
    if (root == nullptr) {
        root = N;
    } else if (N->info.kode < root->info.kode) {
        insertBST(root->left, N);
    } else if (N->info.kode > root->info.kode) {
        insertBST(root->right, N);
    }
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
    P = nullptr;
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
void deleteKendaraan(adrCabang P, string plat) {
    adrKendaraan C;
    hapusRelasi(P, plat, C);
}
void deleteBST(adrNode &root, int kode) {
    adrNode suksesor;
    if (root != nullptr) {
        if (kode < root->info.kode) {
            deleteBST(root->left, kode);
        } else if (kode > root->info.kode) {
            deleteBST(root->right, kode);
        } else {
            if (root->left == nullptr && root->right == nullptr) {
                root = nullptr;
            } else if (root->left == nullptr) {
                root = root->right;
            } else if (root->right == nullptr) {
                root = root->left;
            } else {
                suksesor = minNode(root->right);
                root->info = suksesor->info;
                deleteBST(root->right, suksesor->info.kode);
            }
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
        while (C != nullptr) {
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

void pindahKendaraan(ListCabang &L, string kodeAsal, string kodeTujuan, string plat, bool &berhasil) {
    adrCabang asal, tujuan;
    adrKendaraan C;
    asal = findCabang(L, kodeAsal);
    tujuan = findCabang(L, kodeTujuan);
    C = nullptr;
    berhasil = false;
    if (asal != nullptr && tujuan != nullptr && asal != tujuan) {
        hapusRelasi(asal, plat, C);
        if (C != nullptr) {
            insertFirstKendaraan(tujuan, C);
            berhasil = true;
        }
    }
}
void showCabangTersedia(ListCabang L, bool terbanyak) {
    adrCabang P;
    int ekstrem, n;
    P = L.first;
    if (P == nullptr) {
        cout << "Belum ada cabang." << endl;
    } else {
        ekstrem = hitungTersedia(P);
        while (P != nullptr) {
            n = hitungTersedia(P);
            if ((terbanyak && n > ekstrem) || (!terbanyak && n < ekstrem)) {
                ekstrem = n;
            }
            P = P->next;
        }
        P = L.first;
        while (P != nullptr) {
            if (hitungTersedia(P) == ekstrem) {
                cout << "[" << P->info.kode << "] " << P->info.kota << " - " << ekstrem << " kendaraan tersedia" << endl;
            }
            P = P->next;
        }
    }
}
void rekomendasiTermurah(ListCabang L, string jenis) {
    adrCabang P, cabangBest;
    adrKendaraan C, best;
    P = L.first;
    cabangBest = nullptr;
    best = nullptr;
    while (P != nullptr) {
        C = P->firstChild;
        while (C != nullptr) {
            if (C->info.tersedia && C->info.jenis == jenis) {
                if (best == nullptr || C->info.tarif < best->info.tarif) {
                    best = C;
                    cabangBest = P;
                }
            }
            C = C->next;
        }
        P = P->next;
    }
    if (best == nullptr) {
        cout << "Tidak ada kendaraan tersedia dengan jenis " << jenis << "." << endl;
    } else {
        cout << "Termurah : ";
        tampilKendaraan(best);
        cout << "    -> Cabang [" << cabangBest->info.kode << "] " << cabangBest->info.kota << endl;
    }
}

void tampilTransaksi(Transaksi X) {
    cout << "#" << X.kode << " | " << X.plat << " | " << X.penyewa << " | " << X.lama << " hari | Rp" << X.total << endl;
}
void inOrder(adrNode root) {
    if (root != nullptr) {
        inOrder(root->left);
        tampilTransaksi(root->info);
        inOrder(root->right);
    }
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

int hitungBiaya(int tarif, int lama) {
    int total;
    total = tarif * lama;
    if (lama > 7) {
        total = total - total / 10;
    }
    return total;
}
void tambahTransaksi(ListCabang L, BST &T, int kode, string plat, string penyewa, int lama, int &status) {
    adrCabang P;
    adrKendaraan C;
    C = findKendaraanGlobal(L, plat, P);
    if (searchBST(T.root, kode) != nullptr) {
        status = 1;
    } else if (C == nullptr) {
        status = 2;
    } else if (!C->info.tersedia) {
        status = 3;
    } else if (lama <= 0) {
        status = 4;
    } else {
        insertBST(T.root, createNode(kode, plat, penyewa, lama, hitungBiaya(C->info.tarif, lama)));
        status = 0;
    }
}
void prosesTransaksi(ListCabang L, BST T, int kode, bool &berhasil) {
    adrNode N;
    adrCabang P;
    adrKendaraan C;
    N = searchBST(T.root, kode);
    C = nullptr;
    berhasil = false;
    if (N != nullptr) {
        C = findKendaraanGlobal(L, N->info.plat, P);
        if (C != nullptr && C->info.tersedia) {
            C->info.tersedia = false;
            berhasil = true;
        }
    }
}
void showRangeTransaksi(adrNode root, int batasBawah, int batasAtas, int &totalPendapatan, int &banyak) {
    if (root != nullptr) {
        if (root->info.kode > batasBawah) {
            showRangeTransaksi(root->left, batasBawah, batasAtas, totalPendapatan, banyak);
        }
        if (root->info.kode >= batasBawah && root->info.kode <= batasAtas) {
            tampilTransaksi(root->info);
            totalPendapatan = totalPendapatan + root->info.total;
            banyak = banyak + 1;
        }
        if (root->info.kode < batasAtas) {
            showRangeTransaksi(root->right, batasBawah, batasAtas, totalPendapatan, banyak);
        }
    }
}
void riwayatPelanggan(adrNode root, string penyewa, int &totalBiaya, int &banyak) {
    if (root != nullptr) {
        riwayatPelanggan(root->left, penyewa, totalBiaya, banyak);
        if (root->info.penyewa == penyewa) {
            tampilTransaksi(root->info);
            totalBiaya = totalBiaya + root->info.total;
            banyak = banyak + 1;
        }
        riwayatPelanggan(root->right, penyewa, totalBiaya, banyak);
    }
}

string bacaKata(string label) {
    string s;
    cout << label;
    cin >> s;
    return s;
}
string bacaPilihan(string label) {
    string s;
    cout << endl << label;
    cin >> s;
    return s;
}
int bacaAngka(string label) {
    string s;
    bool valid;
    int i, n, panjang;
    valid = false;
    n = 0;
    while (!valid) {
        cout << label;
        cin >> s;
        panjang = s.length();
        valid = (panjang > 0 && panjang < 10);
        i = 0;
        while (valid && i < panjang) {
            if (s[i] < '0' || s[i] > '9') {
                valid = false;
            }
            i = i + 1;
        }
        if (valid) {
            n = 0;
            for (i = 0; i < panjang; i++) {
                n = n * 10 + (s[i] - '0');
            }
        } else {
            cout << "Angka tidak valid! Coba lagi..." << endl;
        }
    }
    return n;
}
bool konfirmasi() {
    string s;
    cout << endl << "confirm[y/any]> ";
    cin >> s;
    return (s == "y" || s == "Y");
}
void judul(string nama, string path) {
    cout << endl << endl << "#" << nama << endl << endl;
    cout << " " << path << endl << endl;
}
void tampilCabang(adrCabang P) {
    adrKendaraan C;
    cout << "[" << P->info.kode << "] " << P->info.kota << " - " << P->info.alamat << endl;
    C = P->firstChild;
    if (C == nullptr) {
        cout << "    (belum ada kendaraan)" << endl;
    }
    while (C != nullptr) {
        cout << "    - ";
        tampilKendaraan(C);
        C = C->next;
    }
}
void tabelMain() {
    cout << endl << endl;
    cout << "RENTAL KENDARAAN ANTAR-CABANG (Sistem Pengelolaan Rental Terpadu)" << endl << endl;
    cout << " /main" << endl << endl;
    cout << "Pilihan :" << endl;
    cout << " 1 = Kelola Cabang" << endl;
    cout << " 2 = Kelola Kendaraan" << endl;
    cout << " 3 = Transaksi Sewa" << endl;
    cout << " 4 = Laporan Kendaraan" << endl;
    cout << " 5 = Laporan Transaksi" << endl;
    cout << " 6 = Selesai" << endl;
}
void tabelCabang() {
    judul("Kelola Cabang", ".../Cabang");
    cout << "Pilihan :" << endl;
    cout << " 1 = Tambah Cabang" << endl;
    cout << " 2 = Hapus Cabang" << endl;
    cout << " 3 = Cari Cabang" << endl;
    cout << " 4 = Lihat Cabang & Kendaraan" << endl;
    cout << " 5 = Kembali" << endl;
}
void tabelKendaraan() {
    judul("Kelola Kendaraan", ".../Kendaraan");
    cout << "Pilihan :" << endl;
    cout << " 1 = Tambah Kendaraan" << endl;
    cout << " 2 = Hapus Kendaraan" << endl;
    cout << " 3 = Pindah Kendaraan" << endl;
    cout << " 4 = Cari Kendaraan" << endl;
    cout << " 5 = Lihat Kendaraan & Cabang" << endl;
    cout << " 6 = Kembali" << endl;
}
void tabelTransaksi() {
    judul("Transaksi Sewa", ".../Transaksi");
    cout << "Pilihan :" << endl;
    cout << " 1 = Catat Transaksi" << endl;
    cout << " 2 = Proses Transaksi" << endl;
    cout << " 3 = Cari Transaksi" << endl;
    cout << " 4 = Hapus Transaksi" << endl;
    cout << " 5 = Lihat Transaksi" << endl;
    cout << " 6 = Kembali" << endl;
}
void tabelLihatTransaksi() {
    judul("Lihat Transaksi", ".../Transaksi/Lihat_Transaksi");
    cout << "Cara Lihat :" << endl;
    cout << " 1 = In-order (kode menaik)" << endl;
    cout << " 2 = Pre-order" << endl;
    cout << " 3 = Post-order" << endl;
    cout << " 4 = Kembali" << endl;
}
void tabelLaporanKendaraan() {
    judul("Laporan Kendaraan", ".../Laporan_Kendaraan");
    cout << "Pilihan :" << endl;
    cout << " 1 = Jumlah Kendaraan di Cabang" << endl;
    cout << " 2 = Jumlah Cabang dari Kendaraan" << endl;
    cout << " 3 = Cabang Tersedia Terbanyak & Tersedikit" << endl;
    cout << " 4 = Rekomendasi Termurah" << endl;
    cout << " 5 = Cek Relasi Cabang-Kendaraan" << endl;
    cout << " 6 = Kembali" << endl;
}
void tabelLaporanTransaksi() {
    judul("Laporan Transaksi", ".../Laporan_Transaksi");
    cout << "Pilihan :" << endl;
    cout << " 1 = Pendapatan per Rentang Kode" << endl;
    cout << " 2 = Riwayat Sewa Pelanggan" << endl;
    cout << " 3 = Info Pohon (Min, Maks, Tinggi, Jumlah)" << endl;
    cout << " 4 = Kembali" << endl;
}

void aksiTambahCabang(ListCabang &L) {
    string kode, kota, alamat;
    judul("Tambah Cabang", ".../Cabang/Tambah_Cabang");
    kode = bacaKata("Kode Cabang> ");
    if (findCabang(L, kode) != nullptr) {
        cout << "Kode cabang sudah ada!" << endl;
    } else {
        kota = bacaKata("Kota[pakai _ jika lebih dari 1 kata]> ");
        alamat = bacaKata("Alamat[pakai _ jika lebih dari 1 kata]> ");
        insertLastCabang(L, createElmCabang(kode, kota, alamat));
        cout << endl << "Data Diperbaharui!" << endl;
    }
}
void aksiHapusCabang(ListCabang &L) {
    string kode;
    adrCabang P;
    judul("Hapus Cabang", ".../Cabang/Hapus_Cabang");
    kode = bacaKata("Kode Cabang> ");
    P = findCabang(L, kode);
    if (P == nullptr) {
        cout << "Data Tidak Ditemukan!" << endl;
    } else {
        cout << endl << "Data ditemukan :" << endl;
        tampilCabang(P);
        cout << "Kendaraan ikut terhapus : " << countChild(P) << endl;
        if (konfirmasi()) {
            deleteCabang(L, kode);
            cout << "Data berhasil dihapus!" << endl;
        } else {
            cout << "Penghapusan dibatalkan." << endl;
        }
    }
}
void aksiCariCabang(ListCabang L) {
    string kode;
    adrCabang P;
    judul("Cari Cabang", ".../Cabang/Cari_Cabang");
    kode = bacaKata("Kode Cabang> ");
    P = findCabang(L, kode);
    if (P == nullptr) {
        cout << "Data Tidak Ditemukan!" << endl;
    } else {
        cout << endl << "Data ditemukan :" << endl;
        tampilCabang(P);
    }
}
void aksiLihatCabang(ListCabang L) {
    judul("Lihat Cabang & Kendaraan", ".../Cabang/Lihat_Cabang");
    showCabangBesertaKendaraan(L);
}

void aksiTambahKendaraan(ListCabang &L) {
    string kode, plat, jenis;
    int tarif;
    adrCabang P, pemilik;
    judul("Tambah Kendaraan", ".../Kendaraan/Tambah_Kendaraan");
    kode = bacaKata("Kode Cabang> ");
    P = findCabang(L, kode);
    if (P == nullptr) {
        cout << "Cabang Tidak Ditemukan!" << endl;
    } else {
        plat = bacaKata("Plat Nomor> ");
        if (findKendaraanGlobal(L, plat, pemilik) != nullptr) {
            cout << "Plat sudah terdaftar!" << endl;
        } else {
            jenis = bacaKata("Jenis[Mobil/Motor/...]> ");
            tarif = bacaAngka("Tarif per Hari> ");
            insertFirstKendaraan(P, createElmKendaraan(plat, jenis, tarif));
            cout << endl << "Data Diperbaharui!" << endl;
        }
    }
}
void aksiHapusKendaraan(ListCabang &L) {
    string plat;
    adrCabang P;
    adrKendaraan C;
    judul("Hapus Kendaraan", ".../Kendaraan/Hapus_Kendaraan");
    plat = bacaKata("Plat Nomor> ");
    C = findKendaraanGlobal(L, plat, P);
    if (C == nullptr) {
        cout << "Data Tidak Ditemukan!" << endl;
    } else {
        cout << endl << "Data ditemukan :" << endl;
        tampilKendaraan(C);
        cout << "    -> Cabang [" << P->info.kode << "] " << P->info.kota << endl;
        if (konfirmasi()) {
            deleteKendaraan(P, plat);
            cout << "Data berhasil dihapus!" << endl;
        } else {
            cout << "Penghapusan dibatalkan." << endl;
        }
    }
}
void aksiPindahKendaraan(ListCabang &L) {
    string asal, tujuan, plat;
    bool berhasil;
    judul("Pindah Kendaraan", ".../Kendaraan/Pindah_Kendaraan");
    asal = bacaKata("Kode Cabang Asal> ");
    tujuan = bacaKata("Kode Cabang Tujuan> ");
    plat = bacaKata("Plat Nomor> ");
    pindahKendaraan(L, asal, tujuan, plat, berhasil);
    if (berhasil) {
        cout << endl << "Data Diperbaharui!" << endl;
    } else {
        cout << "Gagal! Cek kode cabang (harus berbeda & ada) dan plat." << endl;
    }
}
void aksiCariKendaraan(ListCabang L) {
    string plat;
    adrCabang P;
    adrKendaraan C;
    judul("Cari Kendaraan", ".../Kendaraan/Cari_Kendaraan");
    plat = bacaKata("Plat Nomor> ");
    C = findKendaraanGlobal(L, plat, P);
    if (C == nullptr) {
        cout << "Data Tidak Ditemukan!" << endl;
    } else {
        cout << endl << "Data ditemukan :" << endl;
        tampilKendaraan(C);
        cout << "    -> Cabang [" << P->info.kode << "] " << P->info.kota << endl;
    }
}
void aksiLihatKendaraan(ListCabang L) {
    judul("Lihat Kendaraan & Cabang", ".../Kendaraan/Lihat_Kendaraan");
    showKendaraanBesertaCabang(L);
}

void aksiCatatTransaksi(ListCabang L, BST &T) {
    int kode, lama, status;
    string plat, penyewa;
    judul("Catat Transaksi", ".../Transaksi/Catat_Transaksi");
    kode = bacaAngka("Kode Transaksi> ");
    plat = bacaKata("Plat Nomor> ");
    penyewa = bacaKata("Nama Penyewa[pakai _ jika lebih dari 1 kata]> ");
    lama = bacaAngka("Lama Sewa(hari)> ");
    tambahTransaksi(L, T, kode, plat, penyewa, lama, status);
    if (status == 0) {
        cout << endl << "Data Diperbaharui!" << endl;
        if (lama > 7) {
            cout << "Diskon 10% diterapkan." << endl;
        }
        cout << "Total biaya : Rp" << searchBST(T.root, kode)->info.total << endl;
    } else if (status == 1) {
        cout << "Kode transaksi sudah dipakai!" << endl;
    } else if (status == 2) {
        cout << "Kendaraan Tidak Ditemukan!" << endl;
    } else if (status == 3) {
        cout << "Kendaraan sedang tidak tersedia!" << endl;
    } else {
        cout << "Lama sewa harus lebih dari 0 hari!" << endl;
    }
}
void aksiProsesTransaksi(ListCabang L, BST T) {
    int kode;
    bool berhasil;
    judul("Proses Transaksi", ".../Transaksi/Proses_Transaksi");
    kode = bacaAngka("Kode Transaksi> ");
    prosesTransaksi(L, T, kode, berhasil);
    if (berhasil) {
        cout << endl << "Data Diperbaharui! Kendaraan kini tidak tersedia." << endl;
    } else {
        cout << "Gagal! Transaksi tidak ada atau kendaraan sudah tidak tersedia." << endl;
    }
}
void aksiCariTransaksi(BST T) {
    int kode;
    adrNode N;
    judul("Cari Transaksi", ".../Transaksi/Cari_Transaksi");
    kode = bacaAngka("Kode Transaksi> ");
    N = searchBST(T.root, kode);
    if (N == nullptr) {
        cout << "Data Tidak Ditemukan!" << endl;
    } else {
        cout << endl << "Data ditemukan :" << endl;
        tampilTransaksi(N->info);
    }
}
void aksiHapusTransaksi(BST &T) {
    int kode;
    adrNode N;
    judul("Hapus Transaksi", ".../Transaksi/Hapus_Transaksi");
    kode = bacaAngka("Kode Transaksi> ");
    N = searchBST(T.root, kode);
    if (N == nullptr) {
        cout << "Data Tidak Ditemukan!" << endl;
    } else {
        cout << endl << "Data ditemukan :" << endl;
        tampilTransaksi(N->info);
        if (konfirmasi()) {
            deleteBST(T.root, kode);
            cout << "Data berhasil dihapus!" << endl;
        } else {
            cout << "Penghapusan dibatalkan." << endl;
        }
    }
}

void aksiJumlahKendaraan(ListCabang L) {
    string kode;
    adrCabang P;
    judul("Jumlah Kendaraan di Cabang", ".../Laporan_Kendaraan/Jumlah_Kendaraan");
    kode = bacaKata("Kode Cabang> ");
    P = findCabang(L, kode);
    if (P == nullptr) {
        cout << "Data Tidak Ditemukan!" << endl;
    } else {
        cout << "Jumlah kendaraan : " << countChild(P) << endl;
        cout << "Kendaraan tersedia : " << hitungTersedia(P) << endl;
    }
}
void aksiJumlahCabang(ListCabang L) {
    string plat;
    judul("Jumlah Cabang dari Kendaraan", ".../Laporan_Kendaraan/Jumlah_Cabang");
    plat = bacaKata("Plat Nomor> ");
    cout << "Jumlah cabang : " << countParentOfChild(L, plat) << endl;
}
void aksiCabangTersedia(ListCabang L) {
    judul("Cabang Tersedia Terbanyak & Tersedikit", ".../Laporan_Kendaraan/Cabang_Tersedia");
    cout << "Terbanyak :" << endl;
    showCabangTersedia(L, true);
    cout << endl << "Tersedikit :" << endl;
    showCabangTersedia(L, false);
}
void aksiRekomendasi(ListCabang L) {
    string jenis;
    judul("Rekomendasi Termurah", ".../Laporan_Kendaraan/Rekomendasi");
    jenis = bacaKata("Jenis[Mobil/Motor/...]> ");
    cout << endl;
    rekomendasiTermurah(L, jenis);
}
void aksiCekRelasi(ListCabang L) {
    string kode, plat;
    judul("Cek Relasi", ".../Laporan_Kendaraan/Cek_Relasi");
    kode = bacaKata("Kode Cabang> ");
    plat = bacaKata("Plat Nomor> ");
    if (isBerelasi(L, kode, plat)) {
        cout << endl << "Kendaraan " << plat << " terdaftar di cabang " << kode << "." << endl;
    } else {
        cout << endl << "Tidak berelasi." << endl;
    }
}
void aksiPendapatan(BST T) {
    int bawah, atas, total, banyak;
    judul("Pendapatan per Rentang Kode", ".../Laporan_Transaksi/Pendapatan");
    bawah = bacaAngka("Kode Bawah> ");
    atas = bacaAngka("Kode Atas> ");
    total = 0;
    banyak = 0;
    cout << endl;
    showRangeTransaksi(T.root, bawah, atas, total, banyak);
    cout << endl << banyak << " transaksi, total pendapatan : Rp" << total << endl;
}
void aksiRiwayat(BST T) {
    string penyewa;
    int total, banyak;
    judul("Riwayat Sewa Pelanggan", ".../Laporan_Transaksi/Riwayat");
    penyewa = bacaKata("Nama Pelanggan[pakai _ jika lebih dari 1 kata]> ");
    total = 0;
    banyak = 0;
    cout << endl;
    riwayatPelanggan(T.root, penyewa, total, banyak);
    cout << endl << banyak << " transaksi, total biaya : Rp" << total << endl;
}
void aksiInfoPohon(BST T) {
    judul("Info Pohon Transaksi", ".../Laporan_Transaksi/Info_Pohon");
    if (T.root == nullptr) {
        cout << "Belum ada transaksi." << endl;
    } else {
        cout << "Minimum  : ";
        tampilTransaksi(minNode(T.root)->info);
        cout << "Maksimum : ";
        tampilTransaksi(maxNode(T.root)->info);
        cout << "Tinggi pohon : " << tinggiBST(T.root) << endl;
        cout << "Jumlah node  : " << jumlahNode(T.root) << endl;
    }
}
void menuLihatTransaksi(BST T) {
    string pilih;
    pilih = "";
    while (pilih != "4") {
        tabelLihatTransaksi();
        pilih = bacaPilihan("input[1/2/3/4]> ");
        if (pilih == "1" || pilih == "2" || pilih == "3") {
            cout << endl;
            if (T.root == nullptr) {
                cout << "Belum ada transaksi." << endl;
            } else if (pilih == "1") {
                inOrder(T.root);
            } else if (pilih == "2") {
                preOrder(T.root);
            } else {
                postOrder(T.root);
            }
        } else if (pilih == "4") {
            cout << "Kembali ke Transaksi... " << endl;
        } else {
            cout << "Pilihan tidak valid! Coba lagi..." << endl;
        }
    }
}
void menuCabang(ListCabang &L) {
    string pilih;
    pilih = "";
    while (pilih != "5") {
        tabelCabang();
        pilih = bacaPilihan("input[1/2/3/4/5]> ");
        if (pilih == "1") {
            aksiTambahCabang(L);
        } else if (pilih == "2") {
            aksiHapusCabang(L);
        } else if (pilih == "3") {
            aksiCariCabang(L);
        } else if (pilih == "4") {
            aksiLihatCabang(L);
        } else if (pilih == "5") {
            cout << "Kembali ke Main... " << endl;
        } else {
            cout << "Pilihan tidak valid! Coba lagi..." << endl;
        }
    }
}
void menuKendaraan(ListCabang &L) {
    string pilih;
    pilih = "";
    while (pilih != "6") {
        tabelKendaraan();
        pilih = bacaPilihan("input[1/2/3/4/5/6]> ");
        if (pilih == "1") {
            aksiTambahKendaraan(L);
        } else if (pilih == "2") {
            aksiHapusKendaraan(L);
        } else if (pilih == "3") {
            aksiPindahKendaraan(L);
        } else if (pilih == "4") {
            aksiCariKendaraan(L);
        } else if (pilih == "5") {
            aksiLihatKendaraan(L);
        } else if (pilih == "6") {
            cout << "Kembali ke Main... " << endl;
        } else {
            cout << "Pilihan tidak valid! Coba lagi..." << endl;
        }
    }
}
void menuTransaksi(ListCabang L, BST &T) {
    string pilih;
    pilih = "";
    while (pilih != "6") {
        tabelTransaksi();
        pilih = bacaPilihan("input[1/2/3/4/5/6]> ");
        if (pilih == "1") {
            aksiCatatTransaksi(L, T);
        } else if (pilih == "2") {
            aksiProsesTransaksi(L, T);
        } else if (pilih == "3") {
            aksiCariTransaksi(T);
        } else if (pilih == "4") {
            aksiHapusTransaksi(T);
        } else if (pilih == "5") {
            menuLihatTransaksi(T);
        } else if (pilih == "6") {
            cout << "Kembali ke Main... " << endl;
        } else {
            cout << "Pilihan tidak valid! Coba lagi..." << endl;
        }
    }
}
void menuLaporanKendaraan(ListCabang L) {
    string pilih;
    pilih = "";
    while (pilih != "6") {
        tabelLaporanKendaraan();
        pilih = bacaPilihan("input[1/2/3/4/5/6]> ");
        if (pilih == "1") {
            aksiJumlahKendaraan(L);
        } else if (pilih == "2") {
            aksiJumlahCabang(L);
        } else if (pilih == "3") {
            aksiCabangTersedia(L);
        } else if (pilih == "4") {
            aksiRekomendasi(L);
        } else if (pilih == "5") {
            aksiCekRelasi(L);
        } else if (pilih == "6") {
            cout << "Kembali ke Main... " << endl;
        } else {
            cout << "Pilihan tidak valid! Coba lagi..." << endl;
        }
    }
}
void menuLaporanTransaksi(BST T) {
    string pilih;
    pilih = "";
    while (pilih != "4") {
        tabelLaporanTransaksi();
        pilih = bacaPilihan("input[1/2/3/4]> ");
        if (pilih == "1") {
            aksiPendapatan(T);
        } else if (pilih == "2") {
            aksiRiwayat(T);
        } else if (pilih == "3") {
            aksiInfoPohon(T);
        } else if (pilih == "4") {
            cout << "Kembali ke Main... " << endl;
        } else {
            cout << "Pilihan tidak valid! Coba lagi..." << endl;
        }
    }
}
void menuUtama(ListCabang &L, BST &T) {
    string pilih;
    pilih = "";
    while (pilih != "6") {
        tabelMain();
        pilih = bacaPilihan("input[1/2/3/4/5/6]> ");
        if (pilih == "1") {
            menuCabang(L);
        } else if (pilih == "2") {
            menuKendaraan(L);
        } else if (pilih == "3") {
            menuTransaksi(L, T);
        } else if (pilih == "4") {
            menuLaporanKendaraan(L);
        } else if (pilih == "5") {
            menuLaporanTransaksi(T);
        } else if (pilih == "6") {
            cout << endl << endl << "Program selesai." << endl;
        } else {
            cout << "Pilihan tidak valid! Coba lagi..." << endl;
        }
    }
}
void isiDataAwal(ListCabang &L, BST &T) {
    adrCabang bdg, jkt;
    int status;
    bdg = createElmCabang("CB01", "Bandung", "Jl_Asia_Afrika_10");
    jkt = createElmCabang("CB02", "Jakarta", "Jl_Sudirman_25");
    insertLastCabang(L, bdg);
    insertLastCabang(L, jkt);
    insertFirstKendaraan(bdg, createElmKendaraan("D1234AA", "Mobil", 350000));
    insertFirstKendaraan(bdg, createElmKendaraan("D5678BB", "Motor", 100000));
    insertFirstKendaraan(bdg, createElmKendaraan("D9012CC", "Mobil", 300000));
    insertFirstKendaraan(jkt, createElmKendaraan("B1111XX", "Mobil", 400000));
    insertFirstKendaraan(jkt, createElmKendaraan("B2222YY", "Motor", 120000));
    tambahTransaksi(L, T, 1005, "D1234AA", "Budi", 3, status);
    tambahTransaksi(L, T, 1002, "B1111XX", "Sari", 9, status);
    tambahTransaksi(L, T, 1008, "D5678BB", "Budi", 2, status);
}
