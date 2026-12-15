void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200); //baud rate
  delay(2000);

  Serial.println("XIAO ESP32S3 - Biologger");
  Serial.println("Task A1: Communication test");

}

void loop() {
  // put your main code here, to run repeatedly:
  Serial.print("Uptime (ms): ");
  Serial.println(millis());

  delay(1000);
}
