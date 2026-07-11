#define VAL A0                                        //Defines input source for volume regulator
#define SPEED 9600                                    //Speed for Serial port
#define TRASHHOLD 0.005                               //Trashhold for debounce
double lastValue = 0.00;



void setup() {
  Serial.begin(SPEED);                               //Opens serial port 
  pinMode(VAL, INPUT);
}

void loop() {
  double volume = dmap((double)analogRead(VAL), 0.00, 1023.00, 0.00, 100.00) / 100; //Remaps value from 10-bit to 0.00-1.00 value
  if (abs(volume - lastValue) >= TRASHHOLD ) {                                      //Debouncing potentiometr and wil ssend value only after changing pot's position
    lastValue = volume;                                                             //Renew lastValue for correct work
    Serial.println(volume);                                                         //Send "volume" value to COM port
  }

}

double dmap(double x, double in_min, double in_max, double out_min, double out_max) //Function to map double value 
{
  return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}