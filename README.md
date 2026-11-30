# Hill Cipher 2x2 (C++)
**Project Akhir Mata Kuliah Aljabar Linier**

* **Nama:** Dhifan Altaf Safaraz
* **NPM:** 140810250069

---

## Deskripsi Program
Program berbasis Command Line Interface (CLI) yang mengimplementasikan algoritma kriptografi klasik **Hill Cipher** menggunakan matriks kunci berukuran $2 \times 2$ dalam aritmetika modulo 26. Program ini dibangun tanpa *library* matriks eksternal untuk mendemonstrasikan perhitungan operasi matriks dan aljabar linier secara manual.

### Fitur Utama
1. **Enkripsi Teks:** Mengubah *plaintext* menjadi *ciphertext* (otomatis membersihkan karakter non-huruf dan menambahkan *padding* `X` jika panjang teks ganjil).
2. **Dekripsi Teks:** Mengembalikan *ciphertext* ke bentuk *plaintext* menggunakan invers matriks kunci.
3. **Validasi Matriks Kunci:** Mengecek apakah matriks kunci memiliki invers dalam modulo 26 sebelum digunakan.

---

## Penerapan Konsep Aljabar Linier pada Kode

| Konsep Aljabar Linier | Fungsi Terkait | Penjelasan Implementasi |
| :--- | :--- | :--- |
| **Determinan Matriks** | `hitungDeterminan()` | Menghitung nilai determinan matriks $2 \times 2$ dengan rumus $\det(K) = ad - bc$. |
| **Syarat Keterbalikan (*Invertibility*)** | `cekKunciValid()`, `gcd()` | Memastikan kunci valid dan bisa didekripsi dengan syarat $\det(K) \not\equiv 0 \pmod{26}$ dan $\gcd(\det(K), 26) = 1$. |
| **Matriks Adjoin & Invers Modulo 26** | `hitungInversMatriks()`, `modInverse()` | Mencari invers determinan secara modular lalu mengalikannya dengan matriks adjoin untuk membentuk $K^{-1} = \det(K)^{-1} \cdot \text{adj}(K) \bmod 26$. |
| **Transformasi Linier (Perkalian Matriks-Vektor)** | `enkripsi()`, `dekripsi()` | Memecah teks menjadi vektor kolom $2 \times 1$ pada $\mathbb{Z}_{26}^2$, lalu melakukan perkalian matriks $C = (K \cdot P) \bmod 26$ untuk enkripsi dan $P = (K^{-1} \cdot C) \bmod 26$ untuk dekripsi. |

---

## Cara Menjalankan Program

### Prasyarat
* Compiler C++ (`g++` / MinGW)

### Langkah Kompilasi & Eksekusi
1. Buka terminal atau Command Prompt pada direktori project.
2. Compile kode sumber:
   ```bash
   g++ main.cpp -o hill_cipher