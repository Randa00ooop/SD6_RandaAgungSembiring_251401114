#include <iostream>
#include <vector>

using namespace std;

// Fungsi bantuan untuk mencetak isi array dari indeks kiri ke kanan
void printArray(const vector<int>& arr, int left, int right) {
    cout << "[ ";
    for (int i = left; i <= right; i++) {
        cout << arr[i] << " ";
    }
    cout << "]";
}

// Fungsi utama untuk menggabungkan (Merge) dua sub-array
void merge(vector<int>& arr, int left, int mid, int right) {
    // Hitung ukuran kedua sub-array
    int n1 = mid - left + 1;
    int n2 = right - mid;

    // Buat array sementara (temporary)
    vector<int> L(n1), R(n2);

    // Salin data ke array sementara
    for (int i = 0; i < n1; i++) L[i] = arr[left + i];
    for (int j = 0; j < n2; j++) R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;

    cout << "  --> Proses Merge: ";
    printArray(L, 0, n1 - 1);
    cout << " + ";
    printArray(R, 0, n2 - 1);
    cout << "\n";

    // Proses penggabungan dengan membandingkan elemen
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            cout << "      Bandingkan " << L[i] << " dan " << R[j] << " -> Ambil " << L[i] << " (Kiri)\n";
            arr[k] = L[i];
            i++;
        } else {
            cout << "      Bandingkan " << L[i] << " dan " << R[j] << " -> Ambil " << R[j] << " (Kanan)\n";
            arr[k] = R[j];
            j++;
        }
        k++;
    }

    // Jika masih ada sisa di array Kiri, salin sisanya
    while (i < n1) {
        cout << "      Sisa Kiri -> Ambil " << L[i] << "\n";
        arr[k] = L[i];
        i++;
        k++;
    }

    // Jika masih ada sisa di array Kanan, salin sisanya
    while (j < n2) {
        cout << "      Sisa Kanan -> Ambil " << R[j] << "\n";
        arr[k] = R[j];
        j++;
        k++;
    }

    cout << "  <-- Hasil Merge: ";
    printArray(arr, left, right);
    cout << "\n\n";
}

// Fungsi rekursif untuk membagi (Divide) array
void mergeSort(vector<int>& arr, int left, int right) {
    if (left < right) {
        // Cari titik tengah
        int mid = left + (right - left) / 2;

        // Log proses pembagian
        cout << "Divide: ";
        printArray(arr, left, right);
        cout << " -> Kiri: ";
        printArray(arr, left, mid);
        cout << " | Kanan: ";
        printArray(arr, mid + 1, right);
        cout << "\n";

        // Urutkan bagian kiri dan kanan secara rekursif
        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);

        // Gabungkan kedua bagian yang sudah terurut
        merge(arr, left, mid, right);
    }
}

int main() {
    // Array sesuai dengan visualisasi PDF kamu
    vector<int> arr = {29, 10, 14, 37, 14};
    int n = arr.size();

    cout << "=========================================\n";
    cout << "     VISUALISASI PROSES MERGE SORT\n";
    cout << "=========================================\n";
    cout << "Array Awal: ";
    printArray(arr, 0, n - 1);
    cout << "\n\n";

    // Panggil fungsi Merge Sort
    mergeSort(arr, 0, n - 1);

    cout << "\n";
    cout << "HASIL AKHIR (SORTED): ";
    printArray(arr, 0, n - 1);
    cout << "\n\n";

    return 0;
}