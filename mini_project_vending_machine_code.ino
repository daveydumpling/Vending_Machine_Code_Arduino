#include <Keypad.h>
#include <LiquidCrystal_I2C.h>
#include <Wire.h>
#include <Servo.h>

int data = 0;
int buzzer = 5;

LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo servo1;
Servo servo2;
Servo servo3;

const byte ROWS = 4;
const byte COLS = 4;
char hexaKeys[ROWS][COLS] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};

byte rowPins[ROWS] = {13, 12, 11, 10};
byte colPins[COLS] = {9, 8, 7, 6};

Keypad k = Keypad(makeKeymap(hexaKeys), rowPins, colPins, ROWS, COLS);

void setup() {
  Serial.begin(9600);
  lcd.begin(16, 2);                     
  lcd.backlight();
  lcd.setBacklight(HIGH);
  
  // Display the initial message
  lcd.setCursor(0, 0);
  lcd.print("Press 1, 2 or 3");

  // Attach the servos to their respective pins
  servo1.attach(2); // Attach servo1 to pin 2
  servo2.attach(3); // Attach servo2 to pin 3
  servo3.attach(4); // Attach servo3 to pin 4

  // Set servos to their initial positions
  servo1.write(0);
  servo2.write(0);
  servo3.write(0);

  pinMode(buzzer, OUTPUT); 
  digitalWrite(buzzer, LOW); 
}

void loop() {  
  char key_pressed = k.getKey();
  if (key_pressed) {
    Serial.println(key_pressed);

    // Clear the LCD if '*' is pressed
    if (key_pressed == '*') {
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Press 1, 2 or 3");
    } else {
      // Display selection message
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("You selected: ");
      lcd.setCursor(0, 1);
      
      // Display specific selection
      if (key_pressed == '1') {
        lcd.print("Option 1");
      } else if (key_pressed == '2') {
        lcd.print("Option 2");
      } else if (key_pressed == '3') {
        lcd.print("Option 3");
      } else {
        lcd.print("Invalid option");
        delay(2000);
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Press 1, 2 or 3");
        return; // Exit loop if invalid key
      }
      
      delay(2000);  // Display selection for 2 seconds

      // Clear LCD and activate servo
      lcd.clear();
      if (key_pressed == '1') {
        servo1.write(180);           // Rotate servo1 to 90 degrees
        delay(1000);                // Wait for 1 second
        servo1.write(0);            // Return servo1 to 0 degrees
      } else if (key_pressed == '2') {
        servo2.write(180);           // Rotate servo2 to 90 degrees
        delay(1000);                // Wait for 1 second
        servo2.write(0);            // Return servo2 to 0 degrees
      } else if (key_pressed == '3') {
        servo3.write(180);           // Rotate servo3 to 90 degrees
        delay(1000);                // Wait for 1 second
        servo3.write(0);            // Return servo3 to 0 degrees
      }

      // Display collection message
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Please collect ");
      lcd.setCursor(0, 1);
      lcd.print("your item ");

      delay(2000);  // Display message for 2 seconds

      {
  if (Serial.available() > 0) { 
    data = Serial.read(); // Reads the data from the serial port
    
    if (data == '1') { 
      digitalWrite(buzzer, HIGH); // Turn LED OFF
      servo1.write(180);           // Rotate servo1 to 90 degrees
      delay(1000);                // Wait for 1 second
      servo1.write(0); 
    }
    else if (data == '2') { 
      digitalWrite(buzzer, HIGH); // Turn LED OFF
      servo2.write(180);           // Rotate servo1 to 90 degrees
      delay(1000);                // Wait for 1 second
      servo1.write(0); 
    }
    else if (data == '3') { 
      digitalWrite(buzzer, HIGH); // Turn LED OFF
      servo3.write(180);           // Rotate servo1 to 90 degrees
      delay(1000);                // Wait for 1 second
      servo1.write(0); 
    }
  }
}

      // Reset LCD to initial prompt
      lcd.clear();
      lcd.setCursor(0,0); //00
      lcd.print("Press 1, 2 or 3");
    }
  }
}
