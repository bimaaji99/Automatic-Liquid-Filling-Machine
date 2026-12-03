
#include <Arduino.h>
#include <ModbusRTU.h>
#include "config.h"

ModbusRTU mb;

// ================= SENSOR =================
volatile uint32_t pulseCount = 0;
volatile uint32_t lastPulseUs = 0;
volatile uint32_t pulsePeriodUs = 0;

float flowRate = 0.0f;
float totalVolume = 0.0f;

// ================= PID =================
float kp = PID_KP;
float ki = PID_KI;
float kd = PID_KD;

float integral = 0.0f;
float previousError = 0.0f;
float previousMeasurement = 0.0f;

float pidOutput = 0.0f;
float flowSetpoint = 1.5f;

uint32_t lastPidTime = 0;
uint32_t lastFlowTime = 0;

bool filling = false;
bool sensorFault = false;

uint16_t alarmCode = 0;

// ================= ISR =================
void IRAM_ATTR flowPulseISR() {
  uint32_t now = micros();

  if (lastPulseUs != 0) {
    pulsePeriodUs = now - lastPulseUs;
  }

  lastPulseUs = now;
  pulseCount++;
}

// ================= PUMP =================
void setPumpPWM(int pwm) {
  pwm = constrain(pwm, PWM_MIN, PWM_MAX);

  if (pwm > 0 && filling && !sensorFault) {
    digitalWrite(PUMP_ENABLE_PIN, HIGH);
    analogWrite(PUMP_PWM_PIN, pwm);
  } else {
    analogWrite(PUMP_PWM_PIN, 0);
    digitalWrite(PUMP_ENABLE_PIN, LOW);
  }
}

// ================= FLOW CALCULATION =================
void calculateFlow() {
  uint32_t periodCopy;
  uint32_t lastPulseCopy;

  noInterrupts();
  periodCopy = pulsePeriodUs;
  lastPulseCopy = lastPulseUs;
  interrupts();

  uint32_t nowUs = micros();

  if (lastPulseCopy == 0 ||
      (uint32_t)(nowUs - lastPulseCopy) >
      FLOW_TIMEOUT_MS * 1000UL) {

    flowRate = 0.0f;
    return;
  }

  if (periodCopy > 0) {
    flowRate = 60000000.0f /
      (periodCopy * PULSES_PER_LITER);
  }
}

// ================= VOLUME =================
float calculateVolume() {
  uint32_t countCopy;

  noInterrupts();
  countCopy = pulseCount;
  interrupts();

  return (countCopy / PULSES_PER_LITER) * 1000.0f;
}

// ================= PID CONTROLLER =================
void runPID() {
  uint32_t now = millis();

  if (now - lastPidTime < PID_SAMPLE_TIME_MS) {
    return;
  }

  float dt = (now - lastPidTime) / 1000.0f;
  lastPidTime = now;

  if (dt <= 0.0f) return;

  if (!filling || sensorFault) {
    integral = 0.0f;
    previousError = 0.0f;
    pidOutput = 0.0f;
    setPumpPWM(0);
    return;
  }

  float error = flowSetpoint - flowRate;

  // Derivative on measurement untuk mengurangi derivative kick
  float derivative =
    -(flowRate - previousMeasurement) / dt;

  previousMeasurement = flowRate;

  float candidateIntegral =
    integral + error * dt;

  float rawOutput =
    kp * error +
    ki * candidateIntegral +
    kd * derivative;

  // Saturasi PWM dan anti-windup sederhana
  if ((rawOutput >= PWM_MIN && rawOutput <= PWM_MAX) ||
      (rawOutput > PWM_MAX && error < 0) ||
      (rawOutput < PWM_MIN && error > 0)) {
    integral = candidateIntegral;
  }

  rawOutput =
    kp * error +
    ki * integral +
    kd * derivative;

  pidOutput = constrain(rawOutput, PWM_MIN, PWM_MAX);

  setPumpPWM((int)pidOutput);
  previousError = error;
}

// ================= MODBUS =================
void setupModbus() {
  Serial2.begin(
    MODBUS_BAUDRATE,
    SERIAL_8N1,
    RS485_RX_PIN,
    RS485_TX_PIN
  );

  mb.begin(&Serial2, RS485_DE_RE_PIN);
  mb.slave(MODBUS_SLAVE_ID);

  for (uint16_t i = 0; i <= REG_PWM_OUTPUT; i++) {
    mb.addHreg(i, 0);
  }

  // Nilai default
  mb.Hreg(REG_VOLUME_SETPOINT, 250);
  mb.Hreg(REG_FLOW_SETPOINT, 150);
  mb.Hreg(REG_COMMAND, 0);
}

void updateModbusRegisters() {
  mb.Hreg(REG_VOLUME_ACTUAL,
          (uint16_t)constrain(totalVolume, 0, 65535));

  mb.Hreg(REG_FLOW_ACTUAL,
          (uint16_t)constrain(flowRate * 100.0f, 0, 65535));

  mb.Hreg(REG_STATUS, filling ? 1 : 0);
  mb.Hreg(REG_ALARM, alarmCode);
  mb.Hreg(REG_PWM_OUTPUT, (uint16_t)pidOutput);
}

// ================= PROCESS =================
void startFilling() {
  noInterrupts();
  pulseCount = 0;
  pulsePeriodUs = 0;
  lastPulseUs = 0;
  interrupts();

  totalVolume = 0;
  flowRate = 0;
  integral = 0;
  previousError = 0;
  previousMeasurement = 0;

  sensorFault = false;
  alarmCode = 0;
  filling = true;

  lastFlowTime = millis();
}

void stopFilling() {
  filling = false;
  pidOutput = 0;
  setPumpPWM(0);
  integral = 0;
}

void checkProcess() {
  uint16_t command =
    mb.Hreg(REG_COMMAND);

  uint16_t targetVolume =
    mb.Hreg(REG_VOLUME_SETPOINT);

  uint16_t targetFlow =
    mb.Hreg(REG_FLOW_SETPOINT);

  flowSetpoint = targetFlow / 100.0f;

  if (command == 1 && !filling) {
    startFilling();
  }

  if (command == 0 && filling) {
    stopFilling();
  }

  if (filling) {
    totalVolume = calculateVolume();

    // Stop ketika target volume tercapai
    if (targetVolume > 0 &&
        totalVolume >= targetVolume) {

      stopFilling();
      mb.Hreg(REG_COMMAND, 0);
    }

    // Sensor tidak mengirim pulsa ketika pompa aktif
    uint32_t lastPulseCopy;

    noInterrupts();
    lastPulseCopy = lastPulseUs;
    interrupts();

    if (lastPulseCopy == 0) {
      if (millis() - lastFlowTime > FLOW_TIMEOUT_MS) {
        sensorFault = true;
        alarmCode = 1;
        stopFilling();
      }
    } else {
      uint32_t elapsed =
        micros() - lastPulseCopy;

      if (elapsed > FLOW_TIMEOUT_MS * 1000UL) {
        sensorFault = true;
        alarmCode = 1;
        stopFilling();
      }
    }
  }
}

// ================= SETUP =================
void setup() {
  Serial.begin(115200);

  pinMode(FLOW_SENSOR_PIN, INPUT_PULLUP);
  pinMode(PUMP_PWM_PIN, OUTPUT);
  pinMode(PUMP_ENABLE_PIN, OUTPUT);

  setPumpPWM(0);

  attachInterrupt(
    digitalPinToInterrupt(FLOW_SENSOR_PIN),
    flowPulseISR,
    FALLING
  );

  setupModbus();

  lastPidTime = millis();

  Serial.println("Liquid Filling Controller Started");
}

// ================= LOOP =================
void loop() {
  mb.task();

  calculateFlow();

  checkProcess();

  runPID();

  totalVolume = calculateVolume();

  updateModbusRegisters();

  delay(1);
}
