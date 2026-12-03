
# PID Tuning

## 1. Tujuan

Mengendalikan debit cairan agar mendekati setpoint dengan respons stabil.

## 2. Persamaan PID

u(t) = Kp e(t) + Ki integral(e(t)) + Kd de(t)/dt

Keterangan:
- e(t): selisih debit target dan debit aktual
- Kp: proportional gain
- Ki: integral gain
- Kd: derivative gain
- u(t): sinyal kendali PWM

## 3. Parameter Awal

| Parameter | Nilai |
|---|---:|
| Kp | 0.8 |
| Ki | 2.0 |
| Kd | 0.02 |
| Sampling time | 50 ms |
| PWM minimum | 0 |
| PWM maksimum | 255 |

Nilai tersebut hanya parameter awal untuk percobaan, bukan hasil tuning final.

## 4. Prosedur Tuning

1. Pastikan sensor dan pompa bekerja normal.
2. Mulai dengan Ki = 0 dan Kd = 0.
3. Naikkan Kp secara bertahap sampai respons cukup cepat.
4. Tambahkan Ki untuk mengurangi steady-state error.
5. Tambahkan Kd jika diperlukan untuk meredam perubahan cepat.
6. Periksa overshoot dan osilasi.
7. Ulangi pengujian pada beberapa setpoint debit.

## 5. Parameter yang Dicatat

- Rise time
- Settling time
- Overshoot
- Steady-state error
- PWM output
- Debit aktual

## 6. Anti-Windup

Output PWM dibatasi pada rentang 0 sampai 255.

Integral dibatasi secara kondisional ketika output mencapai batas saturasi untuk mencegah integral windup.

## 7. Evaluasi

PID dianggap memadai jika debit aktual dapat mengikuti setpoint dengan stabil dan volume akhir tetap berada dalam toleransi yang ditentukan.
