#include <ESP_I2S.h>

I2SClass I2S; //Inter-IC Sound interface

void setup() {
  Serial.begin(115200); // baud 

  I2S.setPinsPdmRx(42, 41); // Output (clock), Input(PDM)

  if (!I2S.begin(I2S_MODE_PDM_RX, 16000, // 	Receive PDM microphone data, sr 
                 I2S_DATA_BIT_WIDTH_16BIT, //	Bits per PCM sample
                 I2S_SLOT_MODE_MONO)) {
    Serial.println("Microphone initialization failed");
    while (true) delay(1000);
  }
}


void loop() {
  int16_t samples[1600]; // use 256 (16ms), or 1600 (100ms) to see a more "human" interpretable plot

  size_t bytes = I2S.readBytes(
    (char*)samples, sizeof(samples)
  );

  size_t n = bytes / sizeof(int16_t);
  if (n == 0) return;

  float sum = 0;
  float sum_sq = 0;
  int32_t peak = 0;

  for (size_t i = 0; i < n; i++) {
    int32_t x = samples[i];

    sum += x;
    sum_sq += (float)x * x;

    if (abs(x) > peak)
      peak = abs(x);
  }

  float mean = sum / n;
  float rms = sqrtf(sum_sq / n);

  Serial.print("Mean:");
  Serial.print(mean);

  Serial.print("\tRMS:");
  Serial.print(rms);

  Serial.print("\tPeak:");
  Serial.println(peak);
}