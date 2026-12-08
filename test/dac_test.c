// SPDX-License-Identifier: GPL-2.0-only
/* Host test: sfp_dac_info() on synthetic A0h images (DAC lengths, active, optics, short buffers). */

#include <stdio.h>
#include <string.h>
#include "../src/sfp_core.h"

static int fails;

static void expect(const char *name, const sfp_u8 *id, size_t len, int want_len, int want_active)
{
	int act = -1, l = sfp_dac_info(id, len, &act);

	if (l == want_len && (want_len < 0 || act == want_active)) {
		printf("PASS %s\n", name);
		return;
	}
	printf("FAIL %s: len %d active %d, want %d/%d\n", name, l, act, want_len, want_active);
	fails++;
}

int main(void)
{
	sfp_u8 id[96];
	int m;
	static const int lens[] = { 1, 3, 7 };

	for (m = 0; m < 3; m++) {
		char n[32];

		memset(id, 0, sizeof(id));
		id[0] = 3; id[2] = 0x21; id[8] = 0x04; id[18] = lens[m];
		snprintf(n, sizeof(n), "passive DAC %d m", lens[m]);
		expect(n, id, sizeof(id), lens[m], 0);
	}
	memset(id, 0, sizeof(id));
	id[0] = 3; id[2] = 0x21; id[8] = 0x08; id[18] = 5;
	expect("active DAC 5 m", id, sizeof(id), 5, 1);

	memset(id, 0, sizeof(id));
	id[0] = 3; id[2] = 0x21; id[8] = 0x04;
	expect("DAC, length not declared", id, sizeof(id), 0, 0);

	memset(id, 0, sizeof(id));
	id[0] = 3; id[2] = 0x21; id[18] = 2;
	expect("connector 0x21 only", id, sizeof(id), 2, 0);

	memset(id, 0, sizeof(id));
	id[0] = 3; id[2] = 0x07; id[3] = 0x10; id[16] = 0x1e; id[17] = 0x0f; id[18] = 9;
	expect("SR optic, byte 18 ignored", id, sizeof(id), -1, 0);

	memset(id, 0, sizeof(id));
	id[0] = 3; id[2] = 0x07; id[6] = 1;
	expect("1000BASE-SX", id, sizeof(id), -1, 0);

	memset(id, 0, sizeof(id));
	expect("empty", id, sizeof(id), -1, 0);

	memset(id, 0, sizeof(id));
	id[0] = 3; id[2] = 0x21; id[8] = 0x04; id[18] = 3;
	expect("short buffer (12 B): length unknown", id, 12, 0, 0);
	return fails ? 1 : 0;
}
