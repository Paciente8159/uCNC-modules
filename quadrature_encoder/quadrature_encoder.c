#include "../../cnc.h"
#include "../encoder.h"
#include <stdint.h>
#include <stdbool.h>
#include <float.h>
#include <math.h>

#ifdef ENABLE_IO_MODULES

#if (UCNC_MODULE_VERSION < 11700 || UCNC_MODULE_VERSION > 99999)
#error "This module is not compatible with the current version of ÂµCNC"
#endif

// if paired with and encoder the the PULSE and DIR pins will be used as A and B pins
#ifdef QUAD_ENC

// this will store the encoder position count
// if defined as an incremental encoder the value range will be limited to 0 and g_settings.encoders_resolution[QUAD_ENC] - 1
static int32_t quad_enc_counter;

#define _QUAD_ENC_TYPE_(X) ENC##X##_TYPE
#define _QUAD_ENC_TYPE(X) _QUAD_ENC_TYPE_(X)
#define QUAD_ENC_TYPE(X) _QUAD_ENC_TYPE(X)

#define _QUAD_ENC_PULSE_(X) ENC##X##_PULSE
#define _QUAD_ENC_PULSE(X) _QUAD_ENC_PULSE_(X)
#define QUAD_ENC_PULSE(X) _QUAD_ENC_PULSE(X)

#define _QUAD_ENC_DIR_(X) ENC##X##_DIR
#define _QUAD_ENC_DIR(X) _QUAD_ENC_DIR_(X)
#define QUAD_ENC_DIR(X) _QUAD_ENC_DIR(X)

#define _QUAD_ENC_INDEX_(X) ENC##X##_INDEX
#define _QUAD_ENC_INDEX(X) _QUAD_ENC_INDEX_(X)
#define QUAD_ENC_INDEX(X) _QUAD_ENC_INDEX(X)

#ifndef QUAD_ENC_IO_A
#define QUAD_ENC_IO_A QUAD_ENC_PULSE(QUAD_ENC)
#endif
#ifndef QUAD_ENC_IO_B
#define QUAD_ENC_IO_B QUAD_ENC_DIR(QUAD_ENC)
#endif
#ifndef QUAD_ENC_IO_Z
#define QUAD_ENC_IO_Z QUAD_ENC_INDEX(QUAD_ENC)
#endif

#if (QUAD_ENC_IO_A == DIN0)
#define QUAD_IO_A_MASK DIN0_MASK
#endif
#if (QUAD_ENC_IO_A == DIN1)
#define QUAD_IO_A_MASK DIN1_MASK
#endif
#if (QUAD_ENC_IO_A == DIN2)
#define QUAD_IO_A_MASK DIN2_MASK
#endif
#if (QUAD_ENC_IO_A == DIN3)
#define QUAD_IO_A_MASK DIN3_MASK
#endif
#if (QUAD_ENC_IO_A == DIN4)
#define QUAD_IO_A_MASK DIN4_MASK
#endif
#if (QUAD_ENC_IO_A == DIN5)
#define QUAD_IO_A_MASK DIN5_MASK
#endif
#if (QUAD_ENC_IO_A == DIN6)
#define QUAD_IO_A_MASK DIN6_MASK
#endif
#if (QUAD_ENC_IO_A == DIN7)
#define QUAD_IO_A_MASK DIN7_MASK
#endif

#if (QUAD_ENC_IO_B == DIN0)
#define QUAD_IO_B_MASK DIN0_MASK
#endif
#if (QUAD_ENC_IO_B == DIN1)
#define QUAD_IO_B_MASK DIN1_MASK
#endif
#if (QUAD_ENC_IO_B == DIN2)
#define QUAD_IO_B_MASK DIN2_MASK
#endif
#if (QUAD_ENC_IO_B == DIN3)
#define QUAD_IO_B_MASK DIN3_MASK
#endif
#if (QUAD_ENC_IO_B == DIN4)
#define QUAD_IO_B_MASK DIN4_MASK
#endif
#if (QUAD_ENC_IO_B == DIN5)
#define QUAD_IO_B_MASK DIN5_MASK
#endif
#if (QUAD_ENC_IO_B == DIN6)
#define QUAD_IO_B_MASK DIN6_MASK
#endif
#if (QUAD_ENC_IO_B == DIN7)
#define QUAD_IO_B_MASK DIN7_MASK
#endif

#if (QUAD_ENC == ENC0 && defined(ENC0_IS_INCREMENTAL))
#define QUAD_ENC_IS_INCREMENTAL
#endif
#if (QUAD_ENC == ENC1 && defined(ENC1_IS_INCREMENTAL))
#define QUAD_ENC_IS_INCREMENTAL
#endif
#if (QUAD_ENC == ENC2 && defined(ENC2_IS_INCREMENTAL))
#define QUAD_ENC_IS_INCREMENTAL
#endif
#if (QUAD_ENC == ENC3 && defined(ENC3_IS_INCREMENTAL))
#define QUAD_ENC_IS_INCREMENTAL
#endif
#if (QUAD_ENC == ENC4 && defined(ENC4_IS_INCREMENTAL))
#define QUAD_ENC_IS_INCREMENTAL
#endif
#if (QUAD_ENC == ENC5 && defined(ENC5_IS_INCREMENTAL))
#define QUAD_ENC_IS_INCREMENTAL
#endif
#if (QUAD_ENC == ENC6 && defined(ENC6_IS_INCREMENTAL))
#define QUAD_ENC_IS_INCREMENTAL
#endif
#if (QUAD_ENC == ENC7 && defined(ENC7_IS_INCREMENTAL))
#define QUAD_ENC_IS_INCREMENTAL
#endif

/**
 * Compilation checks
 * Encoder pins A and B must be different
 * And the encoder type must be set to ENC_TYPE_CUSTOM
 *
 */

// PULSE and DIR pins must not be the same
#if (QUAD_ENC_IO_A == QUAD_ENC_IO_B)
#error "Quadrature A and B pins must be different"
#endif

// Must
#if (QUAD_ENC_TYPE(QUAD_ENC) != ENC_TYPE_CUSTOM)
#error "Quadrature encoder must be of type custom"
#endif

#define _quad_custom_read_(X) enc_custom_read_enc##X()
#define _quad_custom_read(X) _quad_custom_read_(X)
#define quad_custom_read(X) _quad_custom_read(X)

#ifndef quad_read
#define quad_read(X) quad_custom_read(X)
#endif

/**
 * with the type of encoder being set to custom the encoder read value will call a custom function
 * in this case it's enc_custom_read_enc<X> represented by the macro quad_read(X)
 * for example if QUAD_ENC is ENC0 this will be translated to enc_custom_read_enc0 as expected of encoder.c:210
 */
int32_t quad_read(QUAD_ENC)
{
  return quad_enc_counter;
}

#define QUAD_ENC_00 0
#define QUAD_ENC_01 QUAD_IO_A_MASK
#define QUAD_ENC_10 QUAD_IO_B_MASK
#define QUAD_ENC_11 (QUAD_IO_A_MASK | QUAD_IO_B_MASK)
#define QUAD_ENC_MASK (QUAD_IO_A_MASK | QUAD_IO_B_MASK)

/**
 * This called directly by the input on change ISR
 * This will track the quadrature position change and update the position counter
 */
bool quad_input_change(void *args)
{
  static uint8_t quad_prev_state = 0;
  uint8_t inputs = ((uint8_t *)args)[0];
  uint8_t diffs = ((uint8_t *)args)[1];

  if (diffs & QUAD_ENC_MASK)
  {
    uint8_t state =
        !!(inputs & QUAD_IO_A_MASK) |
        (!!(inputs & QUAD_IO_B_MASK) << 1);

    static const int8_t quad_table[16] = {
        0, 1, -1, 0,
        -1, 0, 0, 1,
        1, 0, 0, -1,
        0, -1, 1, 0};

    int32_t new_count = quad_enc_counter;
    new_count += quad_table[(quad_prev_state << 2) | state];
    quad_prev_state = state;

#ifdef QUAD_ENC_IS_INCREMENTAL
    if (new_count < 0)
    {
      new_count = g_settings.encoders_resolution[QUAD_ENC] - 1;
    }
    else if (new_count >= g_settings.encoders_resolution[QUAD_ENC])
    {
      new_count = 0;
    }
#endif

    quad_enc_counter = new_count;
    return EVENT_CONTINUE;
  }
}

CREATE_EVENT_LISTENER(input_change, quad_input_change);

DECL_MODULE(quadrature_encoder)
{
#ifdef ENABLE_IO_MODULES
  ADD_EVENT_LISTENER(input_change, quad_input_change);
#else
#error "IO module loop extensions are not enabled. Quadrature encoder extension will not work."
#endif
}

#endif
#endif