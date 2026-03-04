#include <Arduino.h>
#include "USBHost_t36.h"

USBHost myusb;
USBHub hub(myusb);

// Declare objects for all 5 EG25-G interfaces using BigBuffer (512-byte support)
USBSerial_BigBuffer serialDiag(myusb);   // Interface 0: Diagnostics
USBSerial_BigBuffer serialNMEA(myusb);   // Interface 1: GPS NMEA
USBSerial_BigBuffer serialAT(myusb);     // Interface 2: AT Commands (What you want)
USBSerial_BigBuffer serialModem(myusb);  // Interface 3: Modem/PPP
USBSerial_BigBuffer serialQMI(myusb);    // Interface 4: QMI/RMNet

void setup() {
  Serial.begin(115200);
  myusb.begin();
  
  Serial.println("Waiting for EG25-G AT port...");
  
  // Wait specifically for the AT command interface to be populated
  while (!serialAT) {
    myusb.Task();
  }
  
  Serial.println("EG25-G Connected!");
  serialAT.begin(115200); // Start serial on the AT command interface
  
  // Test connection
  serialAT.println("ATI"); 
}

void loop() {
  myusb.Task();
  
  // Send data from Quectel AT port to Arduino Serial Monitor
  while (serialAT.available()) {
    Serial.write(serialAT.read());
  }
  
  // Send data from Arduino Serial Monitor to Quectel AT port
  while (Serial.available()) {
    serialAT.write(Serial.read());
  }
}