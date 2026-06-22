#include <stdint.h>
#include "params.h"
#include "ntt.h"

#define KYBER_ROOT_OF_UNITY 17
#define KYBER_NINV 3303

static unsigned int brv7(unsigned int k) {
  unsigned int r = 0;
  unsigned int i;

  for(i = 0; i < 7; ++i) {
    r = (r << 1) | (k & 1);
    k >>= 1;
  }

  return r;
}

static int16_t modq(int32_t a) {
  a %= KYBER_Q;
  if(a < 0)
    a += KYBER_Q;
  return (int16_t)a;
}

static int16_t powmod(int16_t base, unsigned int exp) {
  int64_t result = 1;
  int64_t b = base;

  while(exp != 0) {
    if(exp & 1)
      result = result * b % KYBER_Q;
    b = b * b % KYBER_Q;
    exp >>= 1;
  }

  return (int16_t)result;
}

int16_t ntt_zeta(unsigned int k) {
  return powmod(KYBER_ROOT_OF_UNITY, brv7(k));
}

static int16_t ntt_mul(int16_t a, int16_t b) {
  return modq((int32_t)a * b);
}

static int16_t ntt_add(int16_t a, int16_t b) {
  return modq((int32_t)a + b);
}

static int16_t ntt_sub(int16_t a, int16_t b) {
  return modq((int32_t)a - b);
}

/*************************************************
* Name:        ntt
*
* Description: Inplace number-theoretic transform (NTT) in Rq
*              input is in standard order, output is in bitreversed order
*
* Arguments:   - int16_t r[256]: pointer to input/output vector of elements
*                                of Zq
**************************************************/
void ntt(int16_t r[256]) {
  unsigned int len, start, j, k;
  int16_t t, zeta;

  k = 1;
  for(len = 128; len >= 2; len >>= 1) {
    for(start = 0; start < 256; start = j + len) {
      zeta = ntt_zeta(k++);
      for(j = start; j < start + len; ++j) {
        t = ntt_mul(zeta, r[j + len]);
        r[j + len] = ntt_sub(r[j], t);
        r[j] = ntt_add(r[j], t);
      }
    }
  }
}

/*************************************************
* Name:        invntt
*
* Description: Inplace inverse number-theoretic transform in Rq.
*              Input is in bitreversed order, output is in standard order
*
* Arguments:   - int16_t r[256]: pointer to input/output vector of elements
*                                of Zq
**************************************************/
void invntt(int16_t r[256]) {
  unsigned int start, len, j, k;
  int16_t t, zeta;

  k = 128;
  for(len = 2; len <= 128; len <<= 1) {
    for(start = 0; start < 256; start = j + len) {
      zeta = modq(-ntt_zeta(--k));
      for(j = start; j < start + len; ++j) {
        t = r[j];
        r[j] = ntt_add(t, r[j + len]);
        r[j + len] = ntt_sub(t, r[j + len]);
        r[j + len] = ntt_mul(zeta, r[j + len]);
      }
    }
  }

  for(j = 0; j < 256; ++j)
    r[j] = ntt_mul(r[j], KYBER_NINV);
}

/*************************************************
* Name:        basemul
*
* Description: Multiplication of polynomials in Zq[X]/(X^2-zeta)
*              used for multiplication of elements in Rq in NTT domain
*
* Arguments:   - int16_t r[2]:       pointer to the output polynomial
*              - const int16_t a[2]: pointer to the first factor
*              - const int16_t b[2]: pointer to the second factor
*              - int16_t zeta:       integer defining the reduction polynomial
**************************************************/
void basemul(int16_t r[2],
             const int16_t a[2],
             const int16_t b[2],
             int16_t zeta)
{
  r[0] = ntt_add(ntt_mul(ntt_mul(a[1], b[1]), zeta),
                 ntt_mul(a[0], b[0]));
  r[1] = ntt_add(ntt_mul(a[0], b[1]),
                 ntt_mul(a[1], b[0]));
}
