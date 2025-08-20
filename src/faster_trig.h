#ifndef FASTER_TRIG_H
#define FASTER_TRIG_H

#include <Arduino.h>
#include <stdint.h>

// A 32-bit signed fixed-point number with 16 integer bits and 16 fractional bits (Q16.16).
// This format is ideal for representing angles and general values, leveraging the RP2040's 32-bit architecture.
typedef int32_t q16_16_t;

// A 32-bit signed fixed-point number with 1 integer bit and 31 fractional bits (Q1.31).
// This is used for the output of sin/cos, representing values in the range [-1.0, 1.0) with high precision.
typedef int32_t q1_31_t;


// --- Primary High-Performance Fixed-Point API ---

/**
 * @brief Calculates sine from a fixed-point angle. THIS IS THE FASTEST VERSION.
 * The input angle is a q16_16_t value where 1.0 represents 1 radian.
 * To convert from radians (float), multiply by (1 << 16).
 * Example: _PI * (1 << 16)
 * 
 * @param angle_q16_16 A q16_16_t fixed-point angle in radians.
 * @return q1_31_t The sine of the angle as a Q1.31 fixed-point value.
 */
q1_31_t fast_sin_q16(q16_16_t angle_q16_16);

/**
 * @brief Calculates cosine from a fixed-point angle. THIS IS THE FASTEST VERSION.
 * The input angle is a q16_16_t value where 1.0 represents 1 radian.
 * To convert from radians (float), multiply by (1 << 16).
 * 
 * @param angle_q16_16 A q16_16_t fixed-point angle in radians.
 * @return q1_31_t The cosine of the angle as a Q1.31 fixed-point value.
 */
q1_31_t fast_cos_q16(q16_16_t angle_q16_16);


// --- Helper macros for converting between float and fixed-point ---
#define FLOAT_TO_Q16_16(f) ((q16_16_t)((f) * (1 << 16)))
#define Q1_31_TO_FLOAT(q) ((float)(q) / (float)(1 << 31))
#define PI_Q16_16 (0x3243F) // PI in Q16.16 format
#define TWO_PI_Q16_16 (0x6487F) // 2*PI in Q16.16 format
#define HALF_PI_Q16_16 (0x19220) // PI/2 in Q16.16 format


// --- Compatibility API (Slower due to float conversions) ---

/**
 * @brief Calculates the sine of an angle using a hardware-accelerated lookup table.
 * NOTE: This version is slower due to float-to-fixed-point conversions.
 * For maximum performance, use fast_sin_q16().
 * 
 * @param angle_rad Angle in radians (float).
 * @return float The sine of the angle.
 */
float fast_sin(float angle_rad);

/**
 * @brief Calculates the cosine of an angle using a hardware-accelerated lookup table.
 * NOTE: This version is slower due to float-to-fixed-point conversions.
 * For maximum performance, use fast_cos_q16().
 * 
 * @param angle_rad Angle in radians (float).
 * @return float The cosine of the angle.
 */
float fast_cos(float angle_rad);

#endif // FASTER_TRIG_H
