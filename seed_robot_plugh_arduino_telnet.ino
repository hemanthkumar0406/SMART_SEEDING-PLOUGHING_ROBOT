#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd (0x27, 16, 2);

unsigned char rcv, count, gchr, gchr1, robos = 's';
int sti = 0;
String inputString = "";         // a string to hold incoming data
boolean stringComplete = false;  // whether the string is complete

int m11 = 7;
int m12 = 6;
int m21 = 5;
int m22 = 4;

int m31 = 8;
int m32 = 9;
int m41 = 10;
int m42 = 11;

void okcheck()
{
  unsigned char rcr;
  do {
    rcr = Serial.read(); 
  } while (rcr != 'K');
}

void setup() 
{
  Serial.begin(115200); 
  serialEvent();
  lcd.init();
  lcd.backlight();

  pinMode(m11, OUTPUT); 
  pinMode(m12, OUTPUT);
  pinMode(m21, OUTPUT); 
  pinMode(m22, OUTPUT); 

  pinMode(m31, OUTPUT); 
  pinMode(m32, OUTPUT);
  pinMode(m41, OUTPUT); 
  pinMode(m42, OUTPUT); 

  lcd.setCursor(0, 0);
  lcd.print("WELCOME TO THE");
  lcd.setCursor(4, 1);
  lcd.print("PROJECT");
  delay(1000);
  lcd.clear();

  digitalWrite(m11, 0); 
  digitalWrite(m12, 0);
  digitalWrite(m21, 0); 
  digitalWrite(m22, 0); 
  
  digitalWrite(m31, 0); 
  digitalWrite(m32, 0);
  digitalWrite(m41, 0); 
  digitalWrite(m42, 0); 

  lcd.print("Wifi init");

  Serial.write("AT\r\n");         delay(500); okcheck();
  Serial.write("ATE0\r\n");       delay(500); okcheck();
  Serial.write("AT+CWMODE=3\r\n");    delay(500); okcheck();
  Serial.write("AT+CIPMUX=1\r\n"); delay(500);         okcheck();
  Serial.write("AT+CIPSERVER=1,23\r\n");         delay(500); okcheck();


  lcd.clear();
  lcd.print("Waiting For");
  lcd.setCursor(0, 1);
  lcd.print("Connection");
  do {
    rcv = Serial.read();
  } while (rcv != 'C');


  lcd.clear();
  lcd.print("Connected");
  delay(2000);
  lcd.clear();
  
}

void loop() 
{
  lcd.setCursor(0, 0);
  lcd.print("ready to recive cmd"); //4,0
  delay(1000);
  if (stringComplete)
  {
    if (gchr == '1')
    { 
      gchr = 'x';
      robos = 'm';
      digitalWrite(m11, HIGH); 
      digitalWrite(m12, LOW); 
      digitalWrite(m21, HIGH); 
      digitalWrite(m22, LOW); 
      lcd.setCursor(0, 1);
      lcd.print("Forward....!");
      Serial.write("AT+CIPSEND=0,9\r\n"); delay(500);
      Serial.write("\r\nForward\r\n"); delay(500);
    }

    if (gchr == '2')
    { 

      gchr = 'x';
      robos = 'm';
      digitalWrite(m11, LOW); 
      digitalWrite(m12, HIGH); 
      digitalWrite(m21, LOW); 
      digitalWrite(m22, HIGH); 
      lcd.setCursor(0, 1);
      lcd.print("Backward....!");
      Serial.write("AT+CIPSEND=0,10\r\n"); delay(500);
      Serial.write("\r\nBackward\r\n"); delay(500);
    }

    if (gchr == '3')
    { 
      gchr = 'x';
      robos = 'm';
      digitalWrite(m11, HIGH); 
      digitalWrite(m12, LOW); 
      digitalWrite(m21, LOW); 
      digitalWrite(m22, HIGH); 
      lcd.setCursor(0, 1);
      lcd.print("Right....!");
      Serial.write("AT+CIPSEND=0,7\r\n"); delay(500);
      Serial.write("\r\nRight\r\n"); delay(500);
    }

    if (gchr == '4')
    {
      gchr = 'x';
      robos = 'm';
      digitalWrite(m11, LOW); 
      digitalWrite(m12, HIGH); 
      digitalWrite(m21, HIGH); 
      digitalWrite(m22, LOW); 
      lcd.setCursor(0, 1);
      lcd.print("Left....!");
      Serial.write("AT+CIPSEND=0,6\r\n"); delay(500);
      Serial.write("\r\nLeft\r\n"); delay(500);
    }

    if (gchr == '5')
    { 
      gchr = 'x';
      robos = 's';
      digitalWrite(m11, LOW); 
      digitalWrite(m12, LOW); 
      digitalWrite(m21, LOW); 
      digitalWrite(m22, LOW); 
      lcd.setCursor(0, 1);
      lcd.print("Stop....!");
      Serial.write("AT+CIPSEND=0,6\r\n"); delay(500);
      Serial.write("\r\nstop\r\n"); delay(500);
    }

    if (gchr == '6')
    { 
      gchr = 'x';
      robos = 's';
      digitalWrite(m31, HIGH); 
      digitalWrite(m32, LOW); 
      lcd.setCursor(0, 1);
      lcd.print("seeding on...!");
      Serial.write("AT+CIPSEND=0,9\r\n"); delay(500);
      Serial.write("\r\nseed on\r\n"); delay(500);
    }

    if (gchr == '7')
    { 
      gchr = 'x';
      robos = 's';
      digitalWrite(m31, LOW); 
      digitalWrite(m32, LOW); 
      lcd.setCursor(0, 1);
      lcd.print("seeding off...!");
      Serial.write("AT+CIPSEND=0,10\r\n"); delay(500);
      Serial.write("\r\nseed off\r\n"); delay(500);
    }

    if (gchr == '8')
    { 
      gchr = 'x';
      robos = 's';
      digitalWrite(m41, HIGH); 
      digitalWrite(m42, LOW);
      delay(500); 
      digitalWrite(m41, LOW); 
      digitalWrite(m42, LOW);
      lcd.setCursor(0, 1);
      lcd.print("plugh on...!");
      Serial.write("AT+CIPSEND=0,10\r\n"); delay(500);
      Serial.write("\r\nplugh on\r\n"); delay(500);
    }

    if (gchr == '9')
    { 
      gchr = 'x';
      robos = 's';
      digitalWrite(m41, LOW); 
      digitalWrite(m42, HIGH);
      delay(500); 
      digitalWrite(m41, LOW); 
      digitalWrite(m42, LOW);
      lcd.setCursor(0, 1);
      lcd.print("Plugh off...!");
      Serial.write("AT+CIPSEND=0,11\r\n"); delay(500);
      Serial.write("\r\nplugh off\r\n"); delay(500);
    }
    inputString = "";
    stringComplete = false;
  }
}

void serialEvent()
{
  while (Serial.available())
  {
    char inChar = (char)Serial.read();
    if (inChar == '*')
    { sti = 1;
      inputString += inChar; 
    }
    if (sti == 1)
    {
      inputString += inChar;
    }
    if (inChar == '#')
    { sti = 0;
      gchr = inputString[2];
      stringComplete = true;
    }
  }
}
