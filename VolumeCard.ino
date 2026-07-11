#define VAL A0                                        //Defines input source for volume regulator
#define SPEED 115200                                  //Spped for Serial port


void setup() {
  Serial.begin(SPEED);                               //Opens serial port 
  pinMode(VAL, INPUT);
}

void loop() {
  double volume = fmap((double)analogRead(VAL), 0.00, 1023.00, 0.00, 100.00) / 100; //Remaps value from 10-bit to 0to100 value
  //float volume = pre_volume / 100.00;
  Serial.println(volume);                             //Send "volume" value to COM port
}

double fmap(double x, double in_min, double in_max, double out_min, double out_max)
{
  return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}