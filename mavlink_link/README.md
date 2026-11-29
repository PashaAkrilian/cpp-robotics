# mavlink_link

Kirim dan terima pesan MAVLink v2 dengan C++17 dan library resmi `c_library_v2`.

## Build dan tes

```bash
cmake -S . -B build
cmake --build build
./build/link_tests
```

## Pemakaian

| Perintah | Fungsi | Port default |
|---|---|---|
| `./build/link_demo send [port]` | Kirim 5 HEARTBEAT via UDP ke 127.0.0.1 | 14550 |
| `./build/link_demo recv [port]` | Cetak pesan yang diterima via UDP | 14550 |
| `./build/link_demo cmd [port]` | Kirim COMMAND_LONG 520 via TCP, tunggu COMMAND_ACK 5 detik | 5760 |

Kode keluar `cmd`: `0` diterima, `1` gagal koneksi/kirim, `2` ditolak, `3` tidak ada ACK.

## Catatan SITL

**Tidak ada COMMAND_ACK di port 5760.** Tiap port serial TCP SITL hanya melayani satu klien,
dan 5760 sudah dipakai MAVProxy. Pakai port yang kosong:

```bash
./build/link_demo cmd 5762
```

Untuk memakai 5760, jangan hanya menutup MAVProxy: `sim_vehicle.py` akan ikut mematikan SITL saat
MAVProxy keluar. Hentikan `sim_vehicle.py`, lalu jalankan ulang tanpa MAVProxy:

```bash
sim_vehicle.py -v ArduCopter -f quad --no-mavproxy
./build/link_demo cmd      # di terminal lain
```

Tanpa MAVProxy tidak ada keluaran UDP, jadi `recv` di 14550 tidak menerima apa pun.

**Telemetri dobel di `recv`.** `sim_vehicle.py` sudah mengirim ke `127.0.0.1:14550` secara default.
Menambahkan `--out=127.0.0.1:14550` membuat MAVProxy mengirim dua kali. Jalankan tanpa opsi itu,
atau di konsol MAVProxy gunakan `output list` lalu `output remove <nomor>`.
