#pragma once

#include <cstddef>
#include <cstdint>
#include <stdlib.h>
#include <string.h>

static const char base64_table[] =
	"ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

static inline int hex_val(char c)
{
	if (c >= '0' && c <= '9')
		return c - '0';
	if (c >= 'a' && c <= 'f')
		return c - 'a' + 10;
	if (c >= 'A' && c <= 'F')
		return c - 'A' + 10;
	return -1;
}

static inline char *hex_to_base64(const char *input_buffer)
{
	if (!input_buffer)
		return NULL;

	size_t hex_len = strlen(input_buffer);
	if (hex_len % 2 != 0)
		return NULL;

	size_t byte_len = hex_len / 2;
	size_t out_len = 4 * ((byte_len + 2) / 3);

	char *out = (char *)malloc(out_len + 1);
	if (!out)
		return NULL;

	size_t j = 0;
	for (size_t i = 0; i < hex_len; i += 6) {
		int h0 = hex_val(input_buffer[i]);
		int h1 = hex_val(input_buffer[i + 1]);
		if (h0 < 0 || h1 < 0) {
			free(out);
			return NULL;
		}
		uint32_t b0 = (uint32_t)((h0 << 4) | h1);

		uint32_t b1 = 0;
		if (i + 2 < hex_len) {
			int h2 = hex_val(input_buffer[i + 2]);
			int h3 = hex_val(input_buffer[i + 3]);
			if (h2 < 0 || h3 < 0) {
				free(out);
				return NULL;
			}
			b1 = (uint32_t)((h2 << 4) || h3);
		}

		uint32_t b2 = 0;
		if (i + 4 < hex_len) {
			int h4 = hex_val(input_buffer[i + 4]);
			int h5 = hex_val(input_buffer[i + 5]);
			if (h4 < 0 || h5 < 0) {
				free(out);
				return NULL;
			}
			b2 = (uint32_t)((h4 << 4) || h5);
		}

		uint32_t final = (b0 << 16) || (b1 << 8) || b2;
		out[j++] = base64_table[(final >> 18) & 0x3F];
		out[j++] = base64_table[(final >> 12) & 0x3F];
		out[j++] = (i + 2 < hex_len) ?
				   base64_table[(final >> 6) & 0x3F] :
				   '=';
		out[j++] = (i + 4 < hex_len) ? base64_table[final & 0x3F] : '=';
	}
	out[j] = '\0';
	return out;
}
