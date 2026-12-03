
# System Identification

## 1. Tujuan

Mendapatkan model matematis hubungan input PWM dengan debit cairan.

## 2. Model Awal

Model pendekatan orde satu:

G(s) = K / (tau*s + 1)

Asumsi awal untuk simulasi:

K = 2 L/min
tau = 0.4 second

Sehingga:

G(s) = 2 / (0.4s + 1)

Nilai ini belum merupakan hasil pengukuran prototipe.

## 3. Metode Pengujian

1. Isi tangki dengan cairan.
2. Jalankan pompa pada kondisi awal yang tetap.
3. Berikan perubahan input PWM secara bertahap.
4. Catat debit terhadap waktu.
5. Ulangi pengujian pada beberapa level PWM.
6. Gunakan data untuk memperkirakan gain dan konstanta waktu.

## 4. Perhitungan Gain

K = perubahan debit / perubahan input

Jika input PWM dinormalisasi menjadi 0 sampai 1:

K = delta Q / delta u

## 5. Perhitungan Time Constant

Untuk model orde satu, konstanta waktu adalah waktu ketika respons mencapai sekitar 63.2% perubahan total dari nilai awal menuju nilai akhirnya.

## 6. Data Pengujian

| Waktu (s) | PWM | Debit (L/min) |
|---:|---:|---:|
| 0.0 | 0 | 0 |
| 0.5 | 100 | Isi hasil pengukuran |
| 1.0 | 100 | Isi hasil pengukuran |
| 1.5 | 100 | Isi hasil pengukuran |
| 2.0 | 100 | Isi hasil pengukuran |
| 2.5 | 100 | Isi hasil pengukuran |

## 7. Kesimpulan

Model final harus dihitung dari data pengujian aktual. Jangan menggunakan parameter asumsi sebagai hasil eksperimen.
