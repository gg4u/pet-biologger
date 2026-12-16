#include <ESP_I2S.h>

I2SClass I2S; //Inter-IC Sound interface

const int SAMPLE_RATE = 16000;
const int N = 1600;

int16_t samples[N];




void setup() {
  Serial.begin(115200); // baud 

  I2S.setPinsPdmRx(42, 41); // Output (clock), Input(PDM)

  if (!I2S.begin(I2S_MODE_PDM_RX, SAMPLE_RATE, // 	Receive PDM microphone data, sr 
                 I2S_DATA_BIT_WIDTH_16BIT, //	Bits per PCM sample
                 I2S_SLOT_MODE_MONO)) {
    Serial.println("Microphone initialization failed");
    while (true) delay(1000);
  }
}


void loop() {
  size_t bytes = I2S.readBytes(
    (char*)samples, sizeof(samples)
  );

  size_t n = bytes / sizeof(int16_t);
  if (n != N) return;

  double sum = 0;
  double sum_sq = 0;

// Remove the DC offset before computing RMS.
  for (size_t i = 0; i < n; i++) {
    double x = samples[i];
    sum += x;
    sum_sq += x * x;
  }

  double mean = sum / n;
  double rms = sqrt(fmax(0, sum_sq / n - mean * mean));

  // Express amplitude in dBFS (decibels relative to digital full scale).
  double dbfs = 20 * log10(fmax(rms, 1e-10) / 32768.0);

  Serial.print("Noise_dBFS:");
  Serial.println(dbfs, 2);
}