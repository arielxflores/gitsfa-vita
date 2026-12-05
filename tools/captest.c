// captest (b132, GitHub #5): load a map's collision with its <map>.gclip and shoot rays at the walls that stop bullets only up
// to a height (version 2 caps): below the cap a ray must stop at the wall, above it pass (or stop further on).
// usage: captest MAP.gcol      (MAP.gclip beside it)
#include <stdio.h>
#define CAPTEST
#include "player.h"
int main(int argc, char **argv) {
	if (argc < 2) return 2;
	if (load_col(argv[1]) < 0) { printf("captest: cannot load %s\n", argv[1]); return 1; }
	printf("captest: %d triangles, %u walls opened, %u capped\n", nctri, col_nclip, col_ncap);
	int nb = 0, ok = 0, bad = 0;
	for (int i = col_cap0; i < nctri && i - col_cap0 < 256; i++) {   // each cut copy and its wall
		Tri *u = &ctris[i], *t = &ctris[col_cap_src[i - col_cap0]];
		// aim at the copy's middle, and 150 cm above the cap (kept under the wall's top), from 200 cm in front of the wall
		V3 m = vmul(vadd(vadd(u->a, u->b), u->c), 1 / 3.f); float zc = u->zmax;
		V3 lo = vadd(m, vmul(t->n, 200)), hi = lo; hi.z = fminf(zc + 150, t->zmax - 20); V3 d = vmul(t->n, -1);
		// the high shot must cross the wall itself (inside its triangle) for the test to mean anything
		V3 e1 = vsub(t->b, t->a), e2 = vsub(t->c, t->a), pv = vcross(d, e2); float det = vdot(e1, pv); if (fabsf(det) < 1e-6f) continue;
		V3 tv = vsub(hi, t->a); float uu = vdot(tv, pv) / det; V3 qv = vcross(tv, e1); float vv = vdot(d, qv) / det; int crosses = !(uu < 0 || vv < 0 || uu + vv > 1);
		float hlo = raycast(lo, d, 400, NULL, NULL), hhi = raycast(hi, d, 400, NULL, NULL);
		int lo_ok = hlo > 0 && hlo < 205, hi_ok = !crosses || !(hlo > 0 && hhi > 0 && fabsf(hhi - 200) < 3 && raycast_mask(hi, d, 400, TF_BULLET, NULL) > 0 && fabsf(raycast_mask(hi, d, 400, TF_BULLET, NULL) - 200) < 3);
		int good = lo_ok && hi_ok; nb++; good ? ok++ : bad++;
		printf("  wall at %.0f %.0f, z to %.0f, cap %.0f: below the cap %.0f cm (a hit by 200), above (z %.0f%s) %.0f cm (none or not this wall) %s\n",
			m.x, m.y, t->zmax, zc, hlo, hi.z, crosses ? "" : ", beside the wall", hhi, good ? "ok" : "WRONG");
	}
	printf("captest: %d cut copies shot at: %d ok, %d wrong\n", nb, ok, bad);
	return bad != 0;
}
