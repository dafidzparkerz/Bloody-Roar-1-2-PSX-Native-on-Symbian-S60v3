# Bloody Roar untuk S60v3 (E72, E63) – v1.0

Port native: program gamenya diterjemahkan ke kode ARM, bukan emulator.

## Pasang
1. Pasang `dist/BloodyRoar_S60v3.sisx` (Nokia E6: `BloodyRoar_E6_640x480.sisx`).
2. Di kartu memori buat folder `Data\broar`.
3. Salin `BRoar.cdz` (262 MB, dibuat dari disc sendiri dengan `tools/cdz/pack.py`, lihat README) ke `E:\Data\broar\`. File `Bloody Roar (Track 1).bin` yang asli juga bisa, tapi 2x lebih besar. Cukup salah satu.
4. Buka **Bloody Roar** → PLAY GAME.

## Tombol
| Tombol HP | Tombol PS1 |
|---|---|
| Panah | D-pad |
| OK, S atau 5 | X (pilih menu) |
| A | Kotak |
| D | Bulat |
| E | Segitiga (kembali di menu) |
| W / R / Q / T | L1 / R1 / L2 / R2 |
| Soft key kiri | Start: pause, lewati film |
| Spasi | simpan / muat state |
| Tombol panggil | FPS |

Pukulan, tendangan, dan berubah jadi binatang bisa dilihat dan diganti di OPTIONS → GAME OPTIONS → CONTROLLER CONFIG. Tombol HP diganti di Key Settings pada launcher.

## Launcher
- **Frame Skip** AUTO: menggambar sebanyak yang HP mampu (30–60 fps). **30 FPS**: di pertarungan selalu 30 gambar per detik, geraknya lebih rata. Di kedua pilihan kecepatan game tetap normal, tidak slow motion.
- **Dithering** OFF: lebih cepat. ON: warna lebih halus.
- **3D Reso** AUTO: 320x240, turun sendiri kalau HP tidak kuat. Bisa dikunci ke 320, 256 atau 192. Tulisan dan bar tenaga tetap tajam.

## Simpanan
OPTIONS → MEMORY CARD menyimpan pengaturan dan rekor. Isinya ada di `Data\broar\card`, state di `Data\broar\states`. State hanya cocok dengan versi program yang membuatnya.

## Kalau ada masalah
Kirim `Data\broar\log.txt` (dan `crash.txt` kalau ada).
