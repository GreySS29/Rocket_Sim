#pragma once
#include "../Utility/Constants.h"

//claude
// Wave drag parameters for Falcon 9 (initial guesses, to be calibrated against telemetry).
// C_w is referenced to S_ref (stage cross-section area).
class WaveDrag {
    private:
    static constexpr quantity<one> M_cr  = 0.75 * one;   // critical Mach number
    static constexpr quantity<one> M_dd  = 0.86 * one;   // drag divergence Mach number
    static constexpr quantity<one> M_pic = 1.10 * one;   // Mach number of peak wave drag
    static constexpr quantity<one> M_c   = 1.30 * one;   // junction with the supersonic branch
    static constexpr quantity<one> C_pic = 0.25 * one;   // peak wave drag coefficient

    static constexpr quantity<one> C_dd = 0.12 * C_pic;  // value at M_dd
    static constexpr quantity<one> C_c  = 0.60 * C_pic;  // value at M_c

    // Derived constants, do not set manually
    // k: Lock-type growth factor so that C_w(M_dd) = C_dd
    static inline const quantity<one> k =
        C_dd / mp_units::pow<4>(M_dd - M_cr);
    // A: supersonic branch factor so that C_w(M_c) = C_c
    static inline const quantity<one> A =
        C_c * mp_units::sqrt(mp_units::pow<2>(M_c) - 1 * one);

    // Smoothstep blend from Ca at M = a to Cb at M = b (zero slope at both ends)
    quantity<one> smooth(const quantity<one>& a, const quantity<one>& b,
                                const quantity<one>& M,
                                const quantity<one>& Ca, const quantity<one>& Cb) {
        const auto s = (M - a) / (b - a);
        return Ca + (Cb - Ca) * (3 * mp_units::pow<2>(s) - 2 * mp_units::pow<3>(s));
    }

    public:
    // Wave drag coefficient as a function of Mach number
    quantity<one> calculate_wave_drag(const quantity<one>& M) {
        if (M <= M_cr)  return 0 * one;                                  // subcritical: no wave drag
        if (M <= M_dd)  return k * mp_units::pow<4>(M - M_cr);           // Lock-type growth
        if (M <= M_pic) return smooth(M_dd,  M_pic, M, C_dd,  C_pic);    // rise to peak
        if (M <= M_c)   return smooth(M_pic, M_c,   M, C_pic, C_c);      // decay after peak
        return A / mp_units::sqrt(mp_units::pow<2>(M) - 1 * one);        // supersonic branch
    }
};