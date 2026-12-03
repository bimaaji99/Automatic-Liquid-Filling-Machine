
# Modbus Register Map

Komunikasi:
- Protocol: Modbus RTU
- Physical layer: RS485
- Baud rate: 9600
- Data bits: 8
- Parity: None
- Stop bits: 1
- ESP32 Slave ID: 1

## Holding Registers

| Register | Index ESP32 | Data | Satuan |
|---|---:|---|---|
| 40001 | 0 | Target volume | mL |
| 40002 | 1 | Target flow | 0.01 L/min |
| 40003 | 2 | Volume aktual | mL |
| 40004 | 3 | Debit aktual | 0.01 L/min |
| 40005 | 4 | Status proses | 0/1 |
| 40006 | 5 | Kode alarm | Integer |
| 40007 | 6 | Command | 0=STOP, 1=RUN |
| 40008 | 7 | PWM output | 0-255 |

## Catatan

Nomor register 40001 dan seterusnya adalah notasi referensi Modbus. Beberapa software PLC menggunakan offset alamat 0-based, sehingga alamat aktual harus diverifikasi saat konfigurasi komunikasi.

PLC berperan sebagai Modbus master/client dan ESP32 sebagai Modbus slave/server.
