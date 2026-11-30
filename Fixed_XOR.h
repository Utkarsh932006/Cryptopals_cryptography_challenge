#pragma once
#include "hex2base64.h"

#define salt = "686974207468652062756c6c277320657965";

static inline uint8_t *fixed_XOR(const uint8_t *feeded_string,
				 const uint8_t length,
				 const uint8_t *salting_string)
{
	if (!feeded_string || !salting_string || length == 0)
		return NULL;
	uint8_t *out = (uint8_t *)malloc(length);
	if (!out)
		return NULL;

	for (size_t i = 0; i < length; i++)
		out[i] = feeded_string[i] ^ salting_string[i];

	return out;
}