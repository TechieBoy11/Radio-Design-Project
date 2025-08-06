/*
  LiquidCrystal Library - Hello World

 Demonstrates the use a 16x2 LCD display.  The LiquidCrystal
 library works with all LCD displays that are compatible with the
 Hitachi HD44780 driver. There are many of them out there, and you
 can usually tell them by the 16-pin interface.

 This sketch prints "Hello World!" to the LCD
 and shows the time.

  The circuit:
 * LCD RS pin to digital pin 10
 * LCD Enable pin to digital pin 9
 * LCD D4 pin to digital pin 8
 * LCD D5 pin to digital pin 7
 * LCD D6 pin to digital pin 6
 * LCD D7 pin to digital pin 5
 * LCD R/W pin to ground
 * LCD VSS pin to ground
 * LCD VCC pin to 5V
 * 10K resistor:
 * ends to +5V and ground
 * wiper to LCD VO pin (pin 3)

 Library originally added 18 Apr 2008
 by David A. Mellis
 library modified 5 Jul 2009
 by Limor Fried (http://www.ladyada.net)
 example added 9 Jul 2009
 by Tom Igoe
 modified 22 Nov 2010
 by Tom Igoe
 modified 24 may 2022
 by Logan Johnson

 This example code is in the public domain.

 http://www.arduino.cc/en/Tutorial/LiquidCrystalHelloWorld

*/

#include <RFM69.h>
#include <SPI.h>
#include <RFM69registers.h>
#include <Wire.h>
#include <LiquidCrystal.h>

#define NETWORKID 100 // The same on all nodes that talk to each other
#define NODEID 3 // The unique identifier of this node
#define RECEIVER 2 // The recipient of packets
#define FREQUENCY RF69_915MHZ
#define IS_RFM69HCW true // set to 'true' if you are using an RFM69HCW module
#define SERIAL_BAUD 115200
#define RFM69_CS 4 //chip select
#define RFM69_IRQ 3 //interrupt pin
#define RFM69_IRQN 1 // Pin 3 is IRQ 1!
#define RFM69_RST 2 //reser pin
RFM69 radio = RFM69(RFM69_CS, RFM69_IRQ, IS_RFM69HCW);


#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128 // OLED display width, in pixels
#define SCREEN_HEIGHT 64 // OLED display height, in pixels

// Declaration for an SSD1306 display connected to I2C (SDA, SCL pins)
// The pins for I2C are defined by the Wire-library. 
// On an arduino UNO:       A4(SDA), A5(SCL)
// On an arduino MEGA 2560: 20(SDA), 21(SCL)
// On an arduino LEONARDO:   2(SDA),  3(SCL), ...
#define OLED_RESET     4 // Reset pin # (or -1 if sharing Arduino reset pin)
#define SCREEN_ADDRESS 0x3C ///< See datasheet for Address; 0x3D for 128x64, 0x3C for 128x32
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

#define NUMFLAKES     10 // Number of snowflakes in the animation example

#define LOGO_HEIGHT   16
#define LOGO_WIDTH    16

//tempature variables
float vRead=0;
float in=0;
float v=0;
float Vin=0;
float vt=0;
float Rtemp;
float temp=299.15;
float b=0;
char tempf=0;
float tempIn = 0;

// initialize the library by associating any needed LCD interface pin
// with the arduino pin number it is connected to
const int rs = 10, en = 9, d4 = 8, d5 = 7, d6 = 6, d7 = 5;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

static const unsigned char PROGMEM logo_bmp[] =
{ 0b00000000, 0b11000000,
  0b00000001, 0b11000000,
  0b00000001, 0b11000000,
  0b00000011, 0b11100000,
  0b11110011, 0b11100000,
  0b11111110, 0b11111000,
  0b01111110, 0b11111111,
  0b00110011, 0b10011111,
  0b00011111, 0b11111100,
  0b00001101, 0b01110000,
  0b00011011, 0b10100000,
  0b00111111, 0b11100000,
  0b00111111, 0b11110000,
  0b01111100, 0b11110000,
  0b01110000, 0b01110000,
  0b00000000, 0b00110000 };

void setup() {
Serial.begin(SERIAL_BAUD);
Serial.println("Arduino RFM69HCW Receiver");
// Hard Reset the RFM module
pinMode(RFM69_RST, OUTPUT);
digitalWrite(RFM69_RST, HIGH);
delay(100);
digitalWrite(RFM69_RST, LOW);
delay(100);
// Initialize radio
radio.initialize(FREQUENCY,NODEID,NETWORKID);
if (IS_RFM69HCW) {
radio.setHighPower(); // Only for RFM69HCW & HW!
}
radio.setPowerLevel(20); // power output ranges from 0 (5dBm) to 31 (20dBm)
//radio.setLNA(110);
radio.setFrequency(915000000);
Serial.print("\nListening at ");
Serial.print(FREQUENCY==RF69_433MHZ ? 433 : FREQUENCY==RF69_915MHZ ? 915 : 868);
Serial.println(" MHz");
Serial.println("before");
  if(!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;); // Don't proceed, loop forever
  }
Serial.println("after");
  // Show initial display buffer contents on the screen --
  // the library initializes this with an Adafruit splash screen.
  display.display();
  delay(1000); // Pause for 2 seconds

  // Clear the buffer
  display.clearDisplay();
  Serial.println("end");
  
 // set up the LCD's number of columns and rows:
  lcd.begin(16, 2);
 // Print a message to the LCD.
 lcd.setCursor(4, 0);
  lcd.print("Welcome");
  delay(1000);
  lcd.clear();

}

void loop() {
//check if something was received (could be an interrupt from the radio)
if (radio.receiveDone())
{
//print message received to serial
//Serial.print('[');Serial.print(radio.SENDERID);Serial.print("] ");
//Serial.print((char*)radio.DATA);
//Serial.print(" [RX_RSSI:");Serial.print(radio.RSSI);Serial.print("] ");
//Serial.println(" ");
tempReadIn();

tempDisplay(radio.DATA);
radio.readAllRegs();
}
radio.receiveDone(); //put radio in RX mode
Serial.flush(); //make sure all serial data is clocked out before sleeping the MCU
}

void tempDisplay(char* temp) {
 lcd.clear();

  lcd.setCursor(0, 0);
  //temp = temp / 10;
  lcd.print("Outside: ");
// loop converts char* into 
/*
if (temp[4] == 0){      //deals with 3 digit case
  int hun = temp[0] ;
    lcd.write(hun);
  int ten = temp[1];
    lcd.write(ten);
  int one = temp[2];
    lcd.write(one);
    lcd.print(".");
  int dec = temp[3];
    lcd.write(dec);
}
else{
  int ten = temp[1];
    lcd.write(ten);
  int one = temp[2];
    lcd.write(one);
    lcd.print(".");
  int dec = temp[3];
    lcd.write(dec);
}
  */
  //char full[] = {*(temp + 2), *(temp + 1), *(temp + 0)};
  //Displayes temp readings on display
  lcd.write(temp);
  lcd.print((char)223);
  lcd.print("F");
  //Inside
  lcd.setCursor(0, 2);
  lcd.print("Inside: ");
  lcd.print(tempIn);
  lcd.print((char)223);
  lcd.print("F");
  display.display();
}

void tempReadIn(){
  //Reads in inputs
vRead=(analogRead(A0)); //V drop of the thermister
in= analogRead(A1);     //V input
//Converts inputs to volteges
vt=vRead*(5);
vt=vt/(1023);
Vin=in*(5);
Vin=Vin/(1023);
//Converts voltage drop into resistance
Rtemp=(vt*10000)/(Vin-vt);
//Converts the resistance into a tepature (k)
temp =  ((1007747)/(3380+298.15*log(Rtemp/10000)));
//Converts temp units to fahrenheit
tempIn =((temp-273.15)*(1.8))+32;
//tempIn = tempf;
}
