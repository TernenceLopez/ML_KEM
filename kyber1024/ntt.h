#ifndef NTT_H
#define NTT_H

#include <stdint.h>
#include "params.h"

#define ntt_zeta KYBER_NAMESPACE(_ntt_zeta)
int16_t ntt_zeta(unsigned int k);

#define ntt KYBER_NAMESPACE(_ntt)
void ntt(int16_t poly[256]);

#define invntt KYBER_NAMESPACE(_invntt)
void invntt(int16_t poly[256]);

#define basemul KYBER_NAMESPACE(_basemul)
void basemul(int16_t r[2],
             const int16_t a[2],
             const int16_t b[2],
             int16_t zeta);

#endif
