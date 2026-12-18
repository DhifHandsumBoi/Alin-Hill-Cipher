#include <iostream>
#include <string>
#include <cctype>

using namespace std;

const int MAX_N = 5;

// Memastikan hasil modulo selalu positif (rentang 0 - 25)
int mod26(int x) {
    return ((x % 26) + 26) % 26;
}

// Menghitung FPB (Euclidean Algorithm) untuk cek koprima dengan 26
int gcd(int a, int b) {
    while (b != 0) {
        int temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

// Membentuk submatriks (minor) dengan menghapus baris skipRow dan kolom skipCol
void ambilMinor(int M[MAX_N][MAX_N], int minor[MAX_N][MAX_N], int n, int skipRow, int skipCol) {
    int r = 0;
    for (int i = 0; i < n; i++) {
        if (i == skipRow) continue;
        int c = 0;
        for (int j = 0; j < n; j++) {
            if (j == skipCol) continue;
            minor[r][c] = M[i][j];
            c++;
        }
        r++;
    }
}

// Menghitung determinan matriks n x n (mod 26) dengan ekspansi kofaktor rekursif
int hitungDeterminanMod26(int M[MAX_N][MAX_N], int n) {
    if (n == 1) {
        return mod26(M[0][0]);
    }
    if (n == 2) {
        return mod26(M[0][0] * M[1][1] - M[0][1] * M[1][0]);
    }

    int det = 0;
    int minor[MAX_N][MAX_N];

    for (int col = 0; col < n; col++) {
        ambilMinor(M, minor, n, 0, col);
        int sign = (col % 2 == 0) ? 1 : -1;
        int subDet = hitungDeterminanMod26(minor, n - 1);
        det = mod26(det + sign * M[0][col] * subDet);
    }
    return det;
}

// Mencari modular multiplicative inverse dari determinan dalam mod 26
int modInverse(int det) {
    det = mod26(det);
    for (int x = 1; x < 26; x++) {
        if ((det * x) % 26 == 1) {
            return x;
        }
    }
    return -1;
}

// Mengecek apakah matriks kunci valid (invertible di mod 26)
bool cekKunciValid(int K[MAX_N][MAX_N], int n) {
    int det = hitungDeterminanMod26(K, n);
    return (det != 0 && gcd(det, 26) == 1);
}

// Menghitung invers matriks K^-1 = det(K)^-1 * adj(K) mod 26
void hitungInversMatriks(int K[MAX_N][MAX_N], int K_inv[MAX_N][MAX_N], int n) {
    int det = hitungDeterminanMod26(K, n);
    int detInv = modInverse(det);

    int minor[MAX_N][MAX_N];
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            ambilMinor(K, minor, n, i, j);
            int sign = ((i + j) % 2 == 0) ? 1 : -1;
            int cofactor = mod26(sign * hitungDeterminanMod26(minor, n - 1));
            // Transpose kofaktor menjadi matriks adjoin: adj[j][i] = cofactor[i][j]
            K_inv[j][i] = mod26(detInv * cofactor);
        }
    }
}

// Membersihkan input: ambil hanya huruf A-Z dan ubah ke huruf kapital
string bersihkanTeks(const string& teks) {
    string hasil = "";
    for (char c : teks) {
        if (isalpha(static_cast<unsigned char>(c))) {
            hasil += static_cast<char>(toupper(static_cast<unsigned char>(c)));
        }
    }
    return hasil;
}

// Menentukan ukuran matriks kunci otomatis berdasarkan panjang teks (2 - 5)
int tentukanUkuranKunci(int panjangTeks) {
    if (panjangTeks < 2) return 2;
    if (panjangTeks > MAX_N) return MAX_N;
    return panjangTeks;
}

// Perkalian matriks n x n dengan tiap blok vektor n x 1 (mod 26)
string prosesBlok(const string& teks, int M[MAX_N][MAX_N], int n) {
    string hasil = "";
    int vektor[MAX_N];

    for (size_t i = 0; i < teks.length(); i += n) {
        for (int j = 0; j < n; j++) {
            vektor[j] = teks[i + j] - 'A';
        }
        for (int r = 0; r < n; r++) {
            int total = 0;
            for (int c = 0; c < n; c++) {
                total += M[r][c] * vektor[c];
            }
            hasil += static_cast<char>(mod26(total) + 'A');
        }
    }
    return hasil;
}

// Menampilkan matriks dengan spasi rapi
void tampilkanMatriks(int M[MAX_N][MAX_N], int n) {
    for (int i = 0; i < n; i++) {
        cout << "| ";
        for (int j = 0; j < n; j++) {
            if (M[i][j] >= 0 && M[i][j] < 10) cout << " ";
            cout << M[i][j];
            if (j < n - 1) cout << " ";
        }
        cout << " |\n";
    }
}

// Prompt input matriks kunci sementara (tidak disimpan antar menu)
bool inputKunciMatriks(int K[MAX_N][MAX_N], int n) {
    cout << "\nMasukkan " << n * n << " elemen matriks kunci " << n << "x" << n
         << " (baris per baris):\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cout << "K[" << i << "][" << j << "]: ";
            if (!(cin >> K[i][j])) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Input tidak valid, harus berupa bilangan bulat.\n";
                return false;
            }
            K[i][j] = mod26(K[i][j]); // langsung reduksi ke 0-25
        }
    }
    cin.ignore(1000, '\n');

    if (!cekKunciValid(K, n)) {
        cout << "Kunci TIDAK VALID! Determinan mod 26 = "
             << hitungDeterminanMod26(K, n)
             << " (harus != 0 dan koprima dengan 26).\n";
        return false;
    }
    return true;
}

int main() {
    while (true) {
        string inputTeks;
        cout << "\n=== HILL CIPHER ===\n";
        cout << "Masukkan teks (ketik 0 untuk keluar program): ";
        getline(cin, inputTeks);

        if (inputTeks == "0") {
            cout << "Program selesai.\n";
            break;
        }

        string teks = bersihkanTeks(inputTeks);
        if (teks.empty()) {
            cout << "Teks harus mengandung minimal 1 huruf (A-Z).\n";
            continue;
        }

        int n = tentukanUkuranKunci(static_cast<int>(teks.length()));
        int pilihan;

        while (true) {
            cout << "\n--- MENU ---\n";
            cout << "Teks aktif   : " << teks << " (" << teks.length() << " huruf)\n";
            cout << "Ukuran kunci : " << n << "x" << n << " (otomatis)\n";
            cout << "1. Enkripsi\n";
            cout << "2. Dekripsi\n";
            cout << "0. Exit (Input teks ulang)\n";
            cout << "Pilih menu: ";

            if (!(cin >> pilihan)) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Pilihan tidak valid.\n";
                continue;
            }
            cin.ignore(1000, '\n');

            if (pilihan == 0) {
                break; // Kembali ke input teks awal
            } else if (pilihan == 1) {
                int K[MAX_N][MAX_N]; // hanya hidup di dalam blok ini
                if (inputKunciMatriks(K, n)) {
                    string teksSiap = teks;
                    while (teksSiap.length() % n != 0) {
                        teksSiap += 'X';
                    }

                    cout << "\nMatriks Kunci (K) (det mod 26 = "
                         << hitungDeterminanMod26(K, n) << "):\n";
                    tampilkanMatriks(K, n);

                    if (teksSiap != teks) {
                        cout << "Teks + padding     : " << teksSiap << "\n";
                    }
                    cout << "Hasil Ciphertext   : " << prosesBlok(teksSiap, K, n) << "\n";
                }
            } else if (pilihan == 2) {
                if (teks.length() % n != 0) {
                    cout << "[Error: Panjang teks (" << teks.length()
                         << ") bukan kelipatan " << n
                         << ", tidak bisa didekripsi dengan kunci " << n << "x" << n << ".]\n";
                    continue;
                }

                int K[MAX_N][MAX_N]; // hanya hidup di dalam blok ini
                if (inputKunciMatriks(K, n)) {
                    int K_inv[MAX_N][MAX_N];
                    hitungInversMatriks(K, K_inv, n);

                    cout << "\nMatriks Kunci (K) (det mod 26 = "
                         << hitungDeterminanMod26(K, n) << "):\n";
                    tampilkanMatriks(K, n);
                    cout << "Hasil Plaintext    : " << prosesBlok(teks, K_inv, n) << "\n";
                }
            } else {
                cout << "Pilihan tidak valid.\n";
            }
        }
    }

    return 0;
}