# Tugas Besar Struktur Data

**Valorant: Map & Site Navigation**

## Anggota Kelompok

| Nama | NIM |
| :--- | :--- |
| Gilbert Geraldo | 103052500054 |
| Habib Ramdani | 103052500042 |
| Arina Nurul Mawaddah | 103052500080 |

## Struktur Repositori

- `header/valorant.h` — Deklarasi konstanta, ADT (SLL, DLL, MLL, Graph), dan prototipe fungsi.
- `Code/linier.cpp` — Implementasi struktur data linier (SLL Akun, SLL Bantu, DLL Agent Pool, DLL Tim, DLL Riwayat) dan algoritma sorting.
- `Code/nonlinier.cpp` — Implementasi struktur data nonlinier (MLL 1-ke-N Area–Lokasi dan Graph berarah berbobot beserta BFS & Dijkstra).
- `Code/game.cpp` — Data awal map Ascent, simulasi ronde taktis melawan Bot, dan antarmuka menu konsol.
- `Code/main.cpp` — Program utama dan mode pengujian (`--test`).
- `valorant.exe` — Berkas eksekusi hasil kompilasi (Windows).

## Cara Kompilasi dan Menjalankan

```bash
g++ -std=c++14 -Wall -Wextra Code/main.cpp Code/linier.cpp Code/nonlinier.cpp Code/game.cpp -o valorant.exe
./valorant.exe
```

Untuk menjalankan self-test struktur data:

```bash
./valorant.exe --test
```
