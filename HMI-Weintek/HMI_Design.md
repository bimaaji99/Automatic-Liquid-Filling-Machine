
# HMI Weintek Design

## Screen 1 - MAIN MENU

Objek:
- Project title
- START button
- STOP button
- SYSTEM STATUS
- PRODUCTION COUNTER
- ALARM INDICATOR

## Screen 2 - FILLING CONTROL

| Objek | Register | Fungsi |
|---|---|---|
| Volume Setpoint | 40001 | Input target mL |
| Flow Setpoint | 40002 | Input target debit |
| Actual Volume | 40003 | Tampilan volume aktual |
| Actual Flow | 40004 | Tampilan debit aktual |
| Process Status | 40005 | Status pengisian |
| Alarm Code | 40006 | Kode gangguan |

## Screen 3 - MONITORING

Tampilkan:
- Target volume
- Volume aktual
- Target debit
- Debit aktual
- PWM pompa
- Status komunikasi
- Status proses

## Screen 4 - ALARM

Contoh alarm:
- Alarm 1: Flow sensor timeout
- Alarm 2: Modbus communication error
- Alarm 3: Tank empty
- Alarm 4: Safety circuit not ready

## Komunikasi

HMI berkomunikasi dengan PLC Delta.

PLC berkomunikasi dengan ESP32 melalui Modbus RTU RS485.

Alamat objek HMI harus disesuaikan dengan alamat register PLC yang digunakan pada proyek aktual.
