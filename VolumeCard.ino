#define VAL A0       //Input source for volume regulator
#define SPEED 9600   //Speed for Serial port
#define BUTTON 5     //Input source for mute button

int lastValue;

void setup() {
  Serial.begin(SPEED);            //Opens serial port
  pinMode(VAL, INPUT);            //Input mode for volume regulator
  pinMode(BUTTON, INPUT_PULLUP);  //Input mode for mute btton.
}

void loop() {
  set_volume(VAL);  
  mute(BUTTON);
}

void set_volume(int volume_pin) {                                 //Function for volume regulation
  int volume = map(analogRead(volume_pin), 0, 1023, 0, 100);      //Change potentiomrter readings to 0-100 range
  int trashhold = 2;                                              //Trasholdfor debouncing

  if (abs(volume - lastValue) >= trashhold) {                     //Debouncing potentiometr and wil ssend value only after changing pot's position
    lastValue = volume;                                           //Renew lastValue for correct work
    Serial.print(volume);                                         //Send "volume" value to COM port
    Serial.println("%");                                          //Adds "%" symbol tfor correct sound value
  }
}

void mute(int button_pin) {                                                         //Mute button function
  static bool flag = 1;                                                             //Flag for one-off button trigger 
  static bool mute_flag = 1;                                                        //Flag formuting
  bool button_signal = !digitalRead(button_pin);                                    //Reading button signal

  if (button_signal && flag) {                                                      //If button pressed for first time - mute; for second time - unmute  
    (mute_flag) ? Serial.println("0%") : Serial.println(String(lastValue) + "%");
    flag = !flag;                                                                   //After one press - stops performing conditional body
  }
  if (!button_signal && !flag) {                                                    //Change flags when button released
    flag = !flag;
    mute_flag = !mute_flag;
  }
}