int pin=7;
unsigned long period_high;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  pinMode(pin, INPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  period_high=pulseIn(pin,HIGH);
  Serial.println("perdiod_high: ");
  Serial.println(period_high);
  delay(1000);
}
