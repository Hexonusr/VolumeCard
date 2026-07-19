#define VAL A0       //Defines input source for volume regulator
#define SPEED 9600   //Speed for Serial port
#define TRASHHOLD 2  //Trashhold for debounce
#define BUTTON 5

int lastValue = 0;
bool flag = 1;
bool mute_flag = 1;

void setup() {
  Serial.begin(SPEED);  //Opens serial port
  pinMode(VAL, INPUT);
  pinMode(BUTTON, INPUT_PULLUP);
}

void loop() {
  bool button_signal = !digitalRead(BUTTON);
  int volume = map(analogRead(VAL), 0, 1023, 0, 100);
  if (abs(volume - lastValue) >= TRASHHOLD) {  //Debouncing potentiometr and wil ssend value only after changing pot's position
    lastValue = volume;                        //Renew lastValue for correct work
    Serial.print(volume);                      //Send "volume" value to COM port
    Serial.println("%");                       //Adds "%" symbol tfor correct sound value
  }

  if (button_signal && flag) {
    (mute_flag) ? Serial.println("0%") : Serial.println(String(lastValue) + "%");
    flag = !flag;
  }
  if (!button_signal && !flag) {
    flag = !flag;
    mute_flag = !mute_flag;
  }
}