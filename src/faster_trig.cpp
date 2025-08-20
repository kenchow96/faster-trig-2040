#include "faster_trig.h"
#include "hardware/interp.h"
#include "pico/stdlib.h"

// A larger lookup table for increased precision, as space is not a concern.
// We will store 512 samples for the first quadrant (0 to PI/2).
#define LUT_SIZE 512
// The full circle (2*PI) is mapped to an integer range of 0 to (LUT_SIZE * 4 - 1).
#define FULL_CIRCLE_LUT_SIZE (LUT_SIZE * 4)

// Pre-calculated sine lookup table for the first quadrant [0, PI/2].
// Values are stored in Q1.31 format (1 sign bit, 31 fractional bits).
// This provides the maximum possible precision for a 32-bit signed integer representing [-1.0, 1.0).
static const q1_31_t sin_lut_q1_31[LUT_SIZE] = {
    0, 1046, 2092, 3138, 4184, 5230, 6275, 7321, 8366, 9411, 10456, 11501, 12545, 13589, 14632, 15675,
    16718, 17760, 18802, 19843, 20884, 21924, 22964, 23999, 25038, 26075, 27111, 28147, 29182, 30216, 31249, 32281,
    33312, 34342, 35371, 36399, 37426, 38452, 39477, 40501, 41524, 42545, 43566, 44585, 45603, 46620, 47636, 48650,
    49663, 50675, 51686, 52695, 53703, 54710, 55715, 56719, 57722, 58723, 59723, 60722, 61719, 62715, 63710, 64703,
    65695, 66685, 67674, 68662, 69648, 70633, 71616, 72598, 73579, 74558, 75536, 76512, 77487, 78461, 79433, 80404,
    81373, 82341, 83307, 84272, 85235, 86197, 87157, 88116, 89073, 90029, 90983, 91936, 92887, 93837, 94785, 95732,
    96677, 97621, 98563, 99504, 100443, 101381, 102317, 103251, 104184, 105115, 106045, 106973, 107900, 108825, 109748, 110670,
    111590, 112509, 113426, 114341, 115255, 116167, 117078, 117987, 118894, 119799, 120703, 121605, 122506, 123405, 124302, 125198,
    126092, 126984, 127875, 128764, 129651, 130537, 131420, 132302, 133182, 134061, 134937, 135812, 136685, 137556, 138426, 139294,
    140160, 141024, 141887, 142748, 143607, 144464, 145320, 146173, 147025, 147875, 148724, 149570, 150415, 151258, 152100, 152939,
    153777, 154613, 155447, 156279, 157109, 157938, 158764, 159589, 160412, 161233, 162052, 162869, 163685, 164498, 165310, 166120,
    166928, 167734, 168538, 169340, 170141, 170939, 171736, 172531, 173324, 174115, 174904, 175691, 176477, 177260, 178042, 178822,
    179600, 180376, 181150, 181922, 182693, 183461, 184228, 184993, 185756, 186517, 187276, 188034, 188789, 189543, 190295, 191045,
    191793, 192539, 193284, 194026, 194767, 195506, 196243, 196978, 197711, 198443, 199172, 199900, 200626, 201350, 202072, 202792,
    203511, 204227, 204942, 205655, 206366, 207075, 207783, 208488, 209192, 209894, 210594, 211292, 211988, 212683, 213375, 214066,
    214755, 215442, 216127, 216810, 217492, 218171, 218849, 219525, 220199, 220871, 221541, 222209, 222876, 223540, 224203, 224864,
    225523, 226180, 226835, 227488, 228139, 228789, 229436, 230082, 230726, 231368, 232008, 232646, 233283, 233917, 234550, 235181,
    235810, 236437, 237062, 237685, 238307, 238926, 239544, 240160, 240774, 241386, 241996, 242605, 243212, 243817, 244420, 245021,
    245621, 246218, 246814, 247408, 248000, 248590, 249178, 249765, 250349, 250932, 251513, 252092, 252669, 253244, 253818, 254389,
    254959, 255527, 256093, 256657, 257219, 257779, 258338, 258894, 259449, 260002, 260553, 261102, 261649, 262195, 262738, 263280,
    263820, 264358, 264894, 265428, 265961, 266491, 267020, 267547, 268072, 268595, 269116, 269636, 270153, 270669, 271183, 271695,
    272205, 272714, 273220, 273725, 274228, 274729, 275228, 275725, 276221, 276714, 277206, 277696, 278184, 278670, 279155, 279637,
    280118, 280597, 281074, 281549, 282022, 282494, 282963, 283431, 283897, 284361, 284823, 285283, 285742, 286198, 286653, 287106,
    287557, 288006, 288453, 288899, 289342, 289784, 290224, 290662, 291098, 291532, 291965, 292396, 292825, 293252, 293677, 294101,
    294522, 294942, 295360, 295776, 296190, 296602, 297013, 297421, 297828, 298233, 298636, 299037, 299436, 299834, 300229, 300623,
    301015, 301405, 301793, 302180, 302564, 302947, 303328, 303707, 304084, 304459, 304833, 305205, 305575, 305943, 306310, 306674,
    307037, 307398, 307757, 308114, 308470, 308823, 309175, 309525, 309874, 310220, 310565, 310908, 311249, 311588, 311926, 312262,
    312596, 312928, 313259, 313588, 313915, 314240, 314564, 314886, 315206, 315525, 315842, 316157, 316470, 316782, 317092, 317399,
    317705, 318009, 318312, 318612, 318911, 319208, 319503, 319797, 320088, 320378, 320666, 320953, 321237, 321520, 321801, 322081,
    322358, 322634, 322908, 323180, 323451, 323720, 323987, 324252, 324516, 324778, 325038, 325296, 325553, 325808, 326061, 326313,
    326563, 326811, 327057, 327302, 327545, 327786, 328026, 328264, 328500, 328735, 328968, 329200, 329430, 329658, 329884, 330109,
    330332, 330553, 330773, 330991, 331207, 331422, 331635, 331846, 332056, 332264, 332470, 332675, 332878, 333079, 333279, 333477
};

// --- Optimized Fixed-Point Arithmetic and Hardware Interpolator Usage ---

// Fixed-point Q-format definitions
#define Q16_16_SHIFT 16
#define Q1_31_SHIFT 31
#define Q16_16_TO_Q1_31(x) ((x) << (Q1_31_SHIFT - Q16_16_SHIFT))
#define Q1_31_TO_Q16_16(x) ((x) >> (Q1_31_SHIFT - Q16_16_SHIFT))

// Optimized sine lookup using hardware interpolator
q1_31_t optimized_sin_lookup(uint32_t scaled_angle) {
    // Extract index and fraction
    uint32_t index = scaled_angle >> 21; // Top 11 bits
    uint32_t frac = (scaled_angle >> 13) & 0xFF; // Next 8 bits

    // Configure hardware interpolator
    interp0->accum[0] = frac << 24; // Set fraction in ACCUM0
    interp0->base[0] = sin_lut_q1_31[index]; // Set y0
    interp0->base[1] = sin_lut_q1_31[index + 1]; // Set y1

    // Perform interpolation
    return interp0->pop[0]; // Read interpolated result
}

// Optimized sine function
q1_31_t fast_sin_q16_optimized(q16_16_t angle_q16_16) {
    uint64_t temp = (uint64_t)angle_q16_16 * 685473;
    uint32_t scaled_angle = temp >> 16;
    return optimized_sin_lookup(scaled_angle);
}

// Optimized cosine function
q1_31_t fast_cos_q16_optimized(q16_16_t angle_q16_16) {
    return fast_sin_q16_optimized(angle_q16_16 + HALF_PI_Q16_16);
}


// --- Compatibility API (Slower due to float conversions) ---

float fast_sin(float angle_rad) {
    // 1. Normalize angle to [0, 2*PI)
    float remainder = fmodf(angle_rad, 2.0f * PI);
    if (remainder < 0) {
        remainder += 2.0f * PI;
    }
    // 2. Convert float to Q16.16 fixed-point
    q16_16_t angle_q16 = FLOAT_TO_Q16_16(remainder);
    // 3. Call the fast fixed-point sine function
    q1_31_t sin_q31 = fast_sin_q16(angle_q16);
    // 4. Convert the Q1.31 result back to float
    return Q1_31_TO_FLOAT(sin_q31);
}

float fast_cos(float angle_rad) {
    // Use the fast fixed-point cosine function internally
    return Q1_31_TO_FLOAT(fast_cos_q16(FLOAT_TO_Q16_16(angle_rad)));
}


// --- Hardware Initializer ---

// This helper struct ensures the interpolator is configured before main() runs.
struct interp_init_helper {
    interp_init_helper() {
        // Manually configure lane 0 for BLEND mode with signed inputs.
        // This is more robust than using a config struct which varies between SDK versions.
        // It directly sets the required bits in the control register.
        interp0->ctrl[0] = SIO_INTERP0_CTRL_LANE0_BLEND_BITS | SIO_INTERP0_CTRL_LANE0_SIGNED_BITS;
    }
};
static interp_init_helper _;

// Restore original function names as wrappers for optimized versions
q1_31_t fast_sin_q16(q16_16_t angle_q16_16) {
    return fast_sin_q16_optimized(angle_q16_16);
}

q1_31_t fast_cos_q16(q16_16_t angle_q16_16) {
    return fast_cos_q16_optimized(angle_q16_16);
}