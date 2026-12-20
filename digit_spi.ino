#include <Wire.h>
#include <ADXL345.h>

const long SERIAL_BAUD       = 9600;
const int  READ_INTERVAL_MS  = 500;
const int ACTIVITY_THRESHOLD   = 75;
const int INACTIVITY_THRESHOLD = 75;
const int INACTIVITY_TIME_SEC  = 10;
const int TAP_THRESHOLD        = 50;  
const int TAP_DURATION         = 15;  
const int DOUBLE_TAP_LATENCY   = 80;  
const int DOUBLE_TAP_WINDOW    = 200; 
const int FREE_FALL_THRESHOLD  = 7;  
const int FREE_FALL_DURATION   = 45;  

void configureActivity() {
  accelerometer.setActivityThreshold(ACTIVITY_THRESHOLD);
  accelerometer.setInactivityThreshold(INACTIVITY_THRESHOLD);
  accelerometer.setTimeInactivity(INACTIVITY_TIME_SEC);

  accelerometer.setActivityX(1);
  accelerometer.setActivityY(1);
  accelerometer.setActivityZ(1);

  accelerometer.setInactivityX(1);
  accelerometer.setInactivityY(1);
  accelerometer.setInactivityZ(1);
}

void configureTap() {
  accelerometer.setTapDetectionOnX(0);
  accelerometer.setTapDetectionOnY(0);
  accelerometer.setTapDetectionOnZ(1);

  accelerometer.setTapThreshold(TAP_THRESHOLD);
  accelerometer.setTapDuration(TAP_DURATION);
  accelerometer.setDoubleTapLatency(DOUBLE_TAP_LATENCY);
  accelerometer.setDoubleTapWindow(DOUBLE_TAP_WINDOW);
}

void configureFreeFall() {
  accelerometer.setFreeFallThreshold(FREE_FALL_THRESHOLD);
  accelerometer.setFreeFallDuration(FREE_FALL_DURATION);
}

void configureInterrupts() {
  const byte interrupts[] = {
    ADXL345_INT_SINGLE_TAP_BIT,
    ADXL345_INT_DOUBLE_TAP_BIT,
    ADXL345_INT_FREE_FALL_BIT,
    ADXL345_INT_ACTIVITY_BIT,
    ADXL345_INT_INACTIVITY_BIT
  };

  for (int i = 0; i < 5; i++) {
    accelerometer.setInterruptMapping(interrupts[i], ADXL345_INT1_PIN);
    accelerometer.setInterrupt(interrupts[i], 1);
  }
}

void initAccelerometer() {
  accelerometer.powerOn();
  configureActivity();
  configureTap();
  configureFreeFall();
  configureInterrupts();
}

void printRawAxes() {
  int rawX, rawY, rawZ;
  accelerometer.readXYZ(&rawX, &rawY, &rawZ);

  Serial.print("Raw X, Y, Z: ");
  Serial.print(rawX);
  Serial.print(", ");
  Serial.print(rawY);
  Serial.print(", ");
  Serial.println(rawZ);
}

void printAccelerationG() {
  double accel[3];
  accelerometer.getAcceleration(accel);

  Serial.print("X = ");
  Serial.print(accel[0]);
  Serial.println(" g");

  Serial.print("Y = ");
  Serial.print(accel[1]);
  Serial.println(" g");

  Serial.print("Z = ");
  Serial.print(accel[2]);
  Serial.println(" g");
}

void setup() {
  Serial.begin(SERIAL_BAUD);
  initAccelerometer();
}

void loop() {
  printRawAxes();
  printAccelerationG();
  Serial.println("----------------------");
  delay(READ_INTERVAL_MS);
}