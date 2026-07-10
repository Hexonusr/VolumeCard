#define VAL A0                                        //Defines input source for volume regulator

void setup() {
  Serial.begin(115200);                               //Opens serial port 
  pinMode(VAL, INPUT);
}

void loop() {
  int volume = map(analogRead(VAL), 0, 1023, 0, 100); //Remaps value from 10-bit to 0to100 value
  Serial.println(volume);                             //Send "volume" value to COM port
}
