#ifndef REDUCE_H
#define REDUCE_H

#include <stdint.h>
#include "params.h"

#define MONT 2285 // 2^16 mod q
#define QINV 62209 // q^-1 mod 2^16
#define NINV 3316 // 256在mod Q意义下的逆元
#define INVNTT_F 2385 // R^2 * N^-1 mod Q

#define montgomery_reduce KYBER_NAMESPACE(_montgomery_reduce)
int16_t montgomery_reduce(int32_t a);

#define barrett_reduce KYBER_NAMESPACE(_barrett_reduce)
int16_t barrett_reduce(int16_t a);

#define csubq KYBER_NAMESPACE(_csubq)
int16_t csubq(int16_t x);

#endif
