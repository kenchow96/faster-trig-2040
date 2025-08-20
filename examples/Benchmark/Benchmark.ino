#include <Arduino.h>
#include <faster_trig.h>
#include <math.h>  // For sinf, cosf

// Number of iterations for the benchmark. Increase for more stable results.
const int ITERATIONS = 10000;

// Use volatile to prevent the compiler from optimizing away the function calls
volatile float result_f;
volatile q1_31_t result_q;

void setup() {
  Serial.begin(115200);
  // Wait for serial port to connect.
  while (!Serial) {
    delay(10);
  }
  delay(2000);  // Extra delay to ensure serial monitor is open

  Serial.println("--- RP2040 Trigonometric Functions Benchmark ---");
  Serial.print("Number of iterations per function: ");
  Serial.println(ITERATIONS);
  Serial.println("Measuring average CPU cycles per call.");
  Serial.println("--------------------------------------------");

  // --- Benchmark fast_sin_q16() ---
  uint64_t start_time_fsq = rp2040.getCycleCount64();
  for (int i = 0; i < ITERATIONS; i++) {
    q16_16_t angle = ((int64_t)i * TWO_PI_Q16_16) / ITERATIONS;
    result_q = fast_sin_q16(angle);
  }
  uint64_t end_time_fsq = rp2040.getCycleCount64();
  uint64_t total_time_fsq = end_time_fsq - start_time_fsq;
  float avg_time_fsq = (float)total_time_fsq / ITERATIONS;

  // --- Benchmark fast_sin() ---
  uint64_t start_time_fs = rp2040.getCycleCount64();
  for (int i = 0; i < ITERATIONS; i++) {
    float angle = (float)i * (2.0f * PI / ITERATIONS);
    result_f = fast_sin(angle);
  }
  uint64_t end_time_fs = rp2040.getCycleCount64();
  uint64_t total_time_fs = end_time_fs - start_time_fs;
  float avg_time_fs = (float)total_time_fs / ITERATIONS;

  // --- Benchmark sinf() ---
  uint64_t start_time_sf = rp2040.getCycleCount64();
  for (int i = 0; i < ITERATIONS; i++) {
    float angle = (float)i * (2.0f * PI / ITERATIONS);
    result_f = sinf(angle);
  }
  uint64_t end_time_sf = rp2040.getCycleCount64();
  uint64_t total_time_sf = end_time_sf - start_time_sf;
  float avg_time_sf = (float)total_time_sf / ITERATIONS;

  // --- Benchmark sin() ---
  uint64_t start_time_s = rp2040.getCycleCount64();
  for (int i = 0; i < ITERATIONS; i++) {
    float angle = (float)i * (2.0f * PI / ITERATIONS);
    result_f = sin(angle);
  }
  uint64_t end_time_s = rp2040.getCycleCount64();
  uint64_t total_time_s = end_time_s - start_time_s;
  float avg_time_s = (float)total_time_s / ITERATIONS;

  // --- Benchmark fast_cos_q16() ---
  uint64_t start_time_fcq = rp2040.getCycleCount64();
  for (int i = 0; i < ITERATIONS; i++) {
    q16_16_t angle = ((int64_t)i * TWO_PI_Q16_16) / ITERATIONS;
    result_q = fast_cos_q16(angle);
  }
  uint64_t end_time_fcq = rp2040.getCycleCount64();
  uint64_t total_time_fcq = end_time_fcq - start_time_fcq;
  float avg_time_fcq = (float)total_time_fcq / ITERATIONS;

  // --- Benchmark fast_cos() ---
  uint64_t start_time_fc = rp2040.getCycleCount64();
  for (int i = 0; i < ITERATIONS; i++) {
    float angle = (float)i * (2.0f * PI / ITERATIONS);
    result_f = fast_cos(angle);
  }
  uint64_t end_time_fc = rp2040.getCycleCount64();
  uint64_t total_time_fc = end_time_fc - start_time_fc;
  float avg_time_fc = (float)total_time_fc / ITERATIONS;

  // --- Benchmark cosf() ---
  uint64_t start_time_cf = rp2040.getCycleCount64();
  for (int i = 0; i < ITERATIONS; i++) {
    float angle = (float)i * (2.0f * PI / ITERATIONS);
    result_f = cosf(angle);
  }
  uint64_t end_time_cf = rp2040.getCycleCount64();
  uint64_t total_time_cf = end_time_cf - start_time_cf;
  float avg_time_cf = (float)total_time_cf / ITERATIONS;

  // --- Print Results ---
  Serial.println("Sine Functions:");
  Serial.print("  fast_sin_q16() average cycles: ");
  Serial.println(avg_time_fsq, 2);
  Serial.print("  fast_sin()     average cycles: ");
  Serial.println(avg_time_fs, 2);
  Serial.print("  sinf()         average cycles: ");
  Serial.println(avg_time_sf, 2);
  Serial.print("  sin()         average cycles: ");
  Serial.println(avg_time_s, 2);
  Serial.println();

  Serial.println("Cosine Functions:");
  Serial.print("  fast_cos_q16() average cycles: ");
  Serial.println(avg_time_fcq, 2);
  Serial.print("  fast_cos()     average cycles: ");
  Serial.println(avg_time_fc, 2);
  Serial.print("  cosf()         average cycles: ");
  Serial.println(avg_time_cf, 2);
  Serial.println();

  float sin_speedup = avg_time_sf / avg_time_fsq;
  float cos_speedup = avg_time_cf / avg_time_fcq;

  Serial.println("--- Conclusion ---");
  Serial.print("fast_sin_q16 is ~");
  Serial.print(sin_speedup, 2);
  Serial.println("x faster than sinf().");

  Serial.print("fast_cos_q16 is ~");
  Serial.print(cos_speedup, 2);
  Serial.println("x faster than cosf().");
  Serial.println("--------------------------------------------");
  Serial.println("Benchmark finished.");
}

void loop() {
  // Nothing to do here
}
