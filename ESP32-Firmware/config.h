
#ifndef CONFIG_H
#define CONFIG_H

// ================= PIN ESP32 =================
#define FLOW_SENSOR_PIN 18
#define PUMP_PWM_PIN    25
#define PUMP_ENABLE_PIN 26

// RS485
#define RS485_RX_PIN 16
#define RS485_TX_PIN 17
#define RS485_DE_RE_PIN 4

// ================= SENSOR =================
#define PULSES_PER_LITER 450.0f

// ================= PID =================
#define PID_SAMPLE_TIME_MS 50

// Nilai awal, wajib dituning pada mesin aktual
#define PID_KP 0.8f
#define PID_KI 2.0f
#define PID_KD 0.02f

#define PWM_MIN 0
#define PWM_MAX 255

// ================= FLOW SENSOR =================
#define FLOW_TIMEOUT_MS 2000

// ================= MODBUS =================
#define MODBUS_SLAVE_ID 1
#define MODBUS_BAUDRATE 9600

// Holding register index
#define REG_VOLUME_SETPOINT 0
#define REG_FLOW_SETPOINT   1
#define REG_VOLUME_ACTUAL   2
#define REG_FLOW_ACTUAL     3
#define REG_STATUS          4
#define REG_ALARM           5
#define REG_COMMAND         6
#define REG_PWM_OUTPUT      7

#endif
