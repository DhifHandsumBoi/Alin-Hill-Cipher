#include <iostream>
#include <string>
#include <cctype>

using namespace std;

int mod26(int x) {
    return ((x % 26) + 26) % 26;
}

int gcd(int a, int b) {
    while (b != 0) {
        int temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

int hitungDeterminan(int K[2][2]) {
    return (K[0][0] * K[1][1]) - (K[0][1] * K[1][0]);
}

int modInverse(int det) {
    det = mod26(det);
    for (int x = 1; x < 26; x++) {
        if ((det * x) % 26 == 1) {
            return x;
        }
    }
    return -1;
}

bool cekKunciValid(int K[2][2]) {
    int det = mod26(hitungDeterminan(K));
    return (det != 0 && gcd(det, 26) == 1);
}

void hitungInversMatriks(int K[2][2], int K_inv[2][2]) {
    int det = hitungDeterminan(K);
    int detInv = modInverse(det);

    int adj[2][2] = {
        { K[1][1], -K[0][1] },
        { -K[1][0], K[0][0] }
    };

    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            K_inv[i][j] = mod26(detInv * adj[i][j]);
        }
    }
}

string bersihkanTeks(string teks) {
    string hasil = "";
    for (char c : teks) {
        if (isalpha(c)) {
            hasil += toupper(c);
        }
    }
    return hasil;
}

string enkripsi(string plaintext, int K[2][2]) {
    string teks = bersihkanTeks(plaintext);
    
    if (teks.length() % 2 != 0) {
        teks += 'X';
    }

    string ciphertext = "";
    for (size_t i = 0; i < teks.length(); i += 2) {
        int P[2] = { teks[i] - 'A', teks[i + 1] - 'A' };
        
        int C0 = mod26(K[0][0] * P[0] + K[0][1] * P[1]);
        int C1 = mod26(K[1][0] * P[0] + K[1][1] * P[1]);

        ciphertext += char(C0 + 'A');
        ciphertext += char(C1 + 'A');
    }
    return ciphertext;
}

string dekripsi(string ciphertext, int K[2][2]) {
    string teks = bersihkanTeks(ciphertext);
    if (teks.length() % 2 != 0) {
        return "[Error: Panjang ciphertext harus genap]";
    }

    int K_inv[2][2];
    hitungInversMatriks(K, K_inv);

    string plaintext = "";
    for (size_t i = 0; i < teks.length(); i += 2) {
        int C[2] = { teks[i] - 'A', teks[i + 1] - 'A' };

        int P0 = mod26(K_inv[0][0] * C[0] + K_inv[0][1] * C[1]);
        int P1 = mod26(K_inv[1][0] * C[0] + K_inv[1][1] * C[1]);

        plaintext += char(P0 + 'A');
        plaintext += char(P1 + 'A');
    }
    return plaintext;
}

void tampilkanMatriks(int M[2][2]) {
    for (int i = 0; i < 2; i++) {
        cout << "| " << M[i][0] << "\t" << M[i][1] << " |\n";
    }
}

int main() {

    int K[2][2] = {
        {3, 3},
        {2, 5}
    };

    int pilihan;
    string inputTeks;

    while (true) {
        cout << "\n=== HILL CIPHER 2x2 ===\n";
        cout << "Matriks Kunci (K) saat ini:\n";
        tampilkanMatriks(K);
        cout << "\nMenu:\n";
        cout << "1. Enkripsi Teks\n";
        cout << "2. Dekripsi Teks\n";
        cout << "3. Ubah Matriks Kunci 2x2\n";
        cout << "0. Keluar\n";
        cout << "Pilih menu: ";
        cin >> pilihan;
        cin.ignore();

        if (pilihan == 0) {
            break;
        } else if (pilihan == 1) {
            cout << "Masukkan Plaintext : ";
            getline(cin, inputTeks);
            cout << "Hasil Ciphertext   : " << enkripsi(inputTeks, K) << "\n";
        } else if (pilihan == 2) {
            cout << "Masukkan Ciphertext: ";
            getline(cin, inputTeks);
            cout << "Hasil Plaintext    : " << dekripsi(inputTeks, K) << "\n";
        } else if (pilihan == 3) {
            int tempK[2][2];
            cout << "Masukkan 4 elemen matriks kunci (baris per baris):\n";
            for (int i = 0; i < 2; i++) {
                for (int j = 0; j < 2; j++) {
                    cout << "K[" << i << "][" << j << "]: ";
                    cin >> tempK[i][j];
                }
            }

            if (cekKunciValid(tempK)) {
                for (int i = 0; i < 2; i++)
                    for (int j = 0; j < 2; j++)
                        K[i][j] = tempK[i][j];
                cout << "Matriks kunci berhasil diperbarui.\n";
            } else {
                cout << "Kunci TIDAK VALID! Determinan harus != 0 dan koprima dengan 26.\n";
            }
        } else {
            cout << "Pilihan tidak valid.\n";
        }
    }

    return 0;
}