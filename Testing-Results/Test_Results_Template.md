
# Testing Results

## 1. Tujuan Pengujian

Menilai akurasi volume, kestabilan debit, respons PID, dan keandalan komunikasi sistem.

## 2. Spesifikasi Pengujian

Target volume: 250 mL

Toleransi target: ±5 mL

Target debit: 1.5 L/min

Sampling time: 50 ms

## 3. Hasil Pengujian Volume

| Percobaan | Target (mL) | Aktual (mL) | Error (mL) | Error (%) |
|---|---:|---:|---:|---:|
| 1 | 250 | - | - | - |
| 2 | 250 | - | - | - |
| 3 | 250 | - | - | - |
| 4 | 250 | - | - | - |
| 5 | 250 | - | - | - |
| 6 | 250 | - | - | - |
| 7 | 250 | - | - | - |
| 8 | 250 | - | - | - |
| 9 | 250 | - | - | - |
| 10 | 250 | - | - | - |

## 4. Rumus Error

Error volume:

e = V_target - V_actual

Persentase error:

Error (%) = |V_target - V_actual| / V_target * 100%

## 5. Pengujian Gangguan

| No. | Gangguan | Respons yang Diharapkan | Hasil |
|---|---|---|---|
| 1 | Tekanan cairan turun | PID menyesuaikan PWM | Belum diuji |
| 2 | Sensor terputus | Pompa berhenti dan alarm aktif | Belum diuji |
| 3 | Komunikasi terputus | Sistem masuk kondisi aman | Belum diuji |
| 4 | Emergency Stop aktif | Energi aktuator terputus | Belum diuji |
| 5 | Tangki kosong | Pengisian dihentikan | Belum diuji |

## 6. Kesimpulan

Isi berdasarkan data aktual setelah seluruh pengujian selesai.

Jangan mengisi hasil pengujian dengan angka perkiraan.
