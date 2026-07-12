#define VAL A0       //Defines input source for volume regulator
#define SPEED 9600   //Speed for Serial port
#define TRASHHOLD 2  //Trashhold for debounce
int lastValue = 0;


void setup() {
  Serial.begin(SPEED);  //Opens serial port
  pinMode(VAL, INPUT);
}

void loop() {
  int volume = map(analogRead(VAL), 0, 1023, 0, 100);
  if (abs(volume - lastValue) >= TRASHHOLD) {  //Debouncing potentiometr and wil ssend value only after changing pot's position
    lastValue = volume;                        //Renew lastValue for correct work
    Serial.print(volume);                      //Send "volume" value to COM port
    Serial.println("%");                       //Adds "%" symbol tfor correct sound value
  }
}