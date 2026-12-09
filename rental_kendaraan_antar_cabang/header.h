#ifndef HEADER_H_INCLUDED
#define HEADER_H_INCLUDED
#include<iostream>
using namespace std;
typedef struct elmKendaraan *adrKendaraan;
typedef struct elmCabang *adrCabang;
typedef struct nodeBST *adrNode;
struct Kendaraan {
    string plat, jenis;
    int tarif;
    bool tersedia;
};
struct elmKendaraan {
    Kendaraan info;
    adrKendaraan next;
};
struct Cabang {
    string kode, kota, alamat;
};
struct elmCabang {
    Cabang info;
    adrCabang next;
    adrKendaraan firstChild;
};
struct ListCabang {
    adrCabang first;
};
struct Transaksi {
    int kode, lama, total;
    string plat, penyewa;
};
struct nodeBST {
    Transaksi info;
    adrNode left, right;
};
struct BST {
    adrNode root;
};
void createListCabang(ListCabang &L);
void createBST(BST &T);
adrCabang createElmCabang(string kode, string kota, string alamat);
adrKendaraan createElmKendaraan(string plat, string jenis, int tarif);
adrNode createNode(int kode, string plat, string penyewa, int lama, int total);
void insertLastCabang(ListCabang &L, adrCabang P);
void insertFirstKendaraan(adrCabang P, adrKendaraan C);
void insertBST(adrNode &root, adrNode N);
void deleteBST(adrNode &root, int kode);
adrCabang findCabang(ListCabang L, string kode);
adrKendaraan findKendaraan(adrCabang P, string plat);
adrKendaraan findKendaraanGlobal(ListCabang L, string plat, adrCabang &P);
bool isBerelasi(ListCabang L, string kodeCabang, string plat);
adrNode searchBST(adrNode root, int kode);
void deleteCabang(ListCabang &L, string kode);
void deleteKendaraan(adrCabang P, string plat);
void hapusRelasi(adrCabang P, string plat, adrKendaraan &C);
void tampilKendaraan(adrKendaraan C);
void showCabangBesertaKendaraan(ListCabang L);
void showKendaraanBesertaCabang(ListCabang L);
int countChild(adrCabang P);
int countParentOfChild(ListCabang L, string plat);
int hitungTersedia(adrCabang P);
void inOrder(adrNode root);
void preOrder(adrNode root);
void postOrder(adrNode root);
adrNode minNode(adrNode root);
adrNode maxNode(adrNode root);
int tinggiBST(adrNode root);
int jumlahNode(adrNode root);
void tampilTransaksi(Transaksi X);
void pindahKendaraan(ListCabang &L, string kodeAsal, string kodeTujuan, string plat, bool &berhasil);
void showCabangTersedia(ListCabang L, bool terbanyak);
void rekomendasiTermurah(ListCabang L, string jenis);
int hitungBiaya(int tarif, int lama);
void tambahTransaksi(ListCabang L, BST &T, int kode, string plat, string penyewa, int lama, int &status);
void prosesTransaksi(ListCabang L, BST T, int kode, bool &berhasil);
void showRangeTransaksi(adrNode root, int batasBawah, int batasAtas, int &totalPendapatan, int &banyak);
void riwayatPelanggan(adrNode root, string penyewa, int &totalBiaya, int &banyak);
void isiDataAwal(ListCabang &L, BST &T);
void menuUtama(ListCabang &L, BST &T);
#endif // HEADER_H_INCLUDED
