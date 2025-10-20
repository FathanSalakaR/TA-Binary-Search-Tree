#include <iostream>
#include <string>
using namespace std;

struct Book {
    int id;
    string judul, penulis;
    Book *left, *right;
    Book(int i, string j, string p) : id(i), judul(j), penulis(p), left(nullptr), right(nullptr) {}
};

Book* insertBook(Book* root, int id, string judul, string penulis) {
    if (!root) return new Book(id, judul, penulis);
    if (id < root->id) root->left = insertBook(root->left, id, judul, penulis);
    else if (id > root->id) root->right = insertBook(root->right, id, judul, penulis);
    return root;
}

Book* searchBook(Book* root, int id) {
    if (!root || root->id == id) return root;
    return id < root->id ? searchBook(root->left, id) : searchBook(root->right, id);
}

void tampilInorder(Book* root) {
    if (!root) return;
    tampilInorder(root->left);
    cout << "ID: " << root->id << " | " << root->judul << " (" << root->penulis << ")\n";
    tampilInorder(root->right);
}

int hitungBuku(Book* root) {
    return root ? 1 + hitungBuku(root->left) + hitungBuku(root->right) : 0;
}

int main() {
    Book* root = nullptr;
    int pilih, id;
    string judul, penulis;

    do {
        cout << "\n=== SISTEM PERPUSTAKAAN ===\n"
             << "1. Tambah Buku\n2. Cari Buku\n3. Tampilkan Semua Buku\n"
             << "4. Hitung Total Buku\n5. Keluar\nPilih: ";
        cin >> pilih;
        cin.ignore();

        if (pilih == 1) {
            cout << "ID Buku: "; cin >> id; cin.ignore();
            cout << "Judul Buku: "; getline(cin, judul);
            cout << "Penulis: "; getline(cin, penulis);
            root = insertBook(root, id, judul, penulis);
            cout << " Buku ditambahkan!\n";
        } 
        else if (pilih == 2) {
            cout << "Masukkan ID buku: "; cin >> id;
            Book* b = searchBook(root, id);
            if (b) cout << "Ditemukan: " << b->judul << " oleh " << b->penulis << endl;
            else cout << " Buku tidak ditemukan.\n";
        } 
        else if (pilih == 3) {
            cout << "\n Daftar Buku (Inorder):\n";
            tampilInorder(root);
        } 
        else if (pilih == 4) {
            cout << "Jumlah total buku: " << hitungBuku(root) << endl;
        }

    } while (pilih != 5);

    cout << "Keluar dari sistem...\n";
    return 0;
}
