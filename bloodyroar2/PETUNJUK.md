# Bloody Roar II untuk S60v3 (E72, E63) – v1.0

Port native: program gamenya diterjemahkan ke kode ARM, bukan emulator.

## Pasang
1. Pasang `dist/BloodyRoar2_S60v3.sisx` (Nokia E6: `BloodyRoar2_E6_640x480.sisx`).
2. Di kartu memori buat folder `Data\broar2`.
3. Salin `BRoar2.cdz` (263 MB, dibuat dari disc sendiri dengan `tools/cdz/pack.py`, lihat README) ke `E:\Data\broar2\`. File `Bloody Roar II.bin` yang asli juga bisa, tapi 2x lebih besar. Cukup salah satu.
4. Buka **Bloody Roar II** → PLAY GAME.

## Tombol
| Tombol HP | Tombol PS1 |
|---|---|
| Panah | D-pad |
| OK, S atau 5 | X: tendang (pilih menu) |
| A | Kotak: pukul |
| D | Bulat: berubah jadi binatang |
| E | Segitiga: pukul + tendang (kembali di menu) |
| R | R1: tangkis |
| W | L1: pukul + tendang + binatang |
| Q / T | L2 / R2: geser kiri / kanan |
| Soft key kiri | Start: pause, lewati film |
| Spasi | simpan / muat state |
| Tombol panggil | FPS |

Fungsi tombol bisa dilihat dan diganti di OPTIONS → CONTROLLER CONFIG. Tombol HP diganti di Key Settings pada launcher.

## Launcher
- **Frame Skip** AUTO: gambar dilewati hanya kalau HP terlambat. 30 FPS: pertarungan dikunci rata 30 gambar per detik. Keduanya tidak membuat game melambat.
- **Dithering** OFF: lebih cepat. ON: warna lebih halus.
- **3D Reso** AUTO: 320x240, turun sendiri kalau HP tidak kuat. Bisa dikunci ke 320, 256 atau 192. Tulisan dan bar tenaga tetap tajam.

## Simpanan
OPTIONS → MEMORY CARD menyimpan pengaturan dan rekor. Isinya ada di `Data\broar2\card`, state di `Data\broar2\states`. State hanya cocok dengan versi program yang membuatnya.

## Kalau ada masalah
Kirim `Data\broar2\log.txt` (dan `crash.txt` kalau ada).
