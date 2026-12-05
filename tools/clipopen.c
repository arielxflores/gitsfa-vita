// clipopen: which player walls of a map stop no bullet on the PC - "invisible walls" (GitHub #5, b126).
// The .gcol's player collision (world_colp.nif coc_player: PLAYER|BULLET in make_map.py) is a hull: boxes around railings,
// walls up to the sky around bomb sites, a sign post's box. Bullets on the PC hit the bullet meshes (world_colb.nif cob_*).
// The port let the hull stop bullets too, so that a visible surface without a bullet mesh behind it still stops them. Here,
// for every vertical hull wall, points over its area (one per 20 x 20 cm, 8..96, a fixed R2 sequence) are tested: a point
// "needs the wall" when a visible solid surface of the map (the .gmap's opaque / alpha-tested meshes) lies within 10 cm of
// it, facing the same way within 45 deg, and no bullet mesh does. A wall where under 10 % of its points need it stops the
// player only: its bit is set in <map>.gclip (engine: player.h load_col clears TF_BULLET on those triangles).
// usage: clipopen MAP.gcol MAP.gmap OUT.gclip      (raw files, as make_map.py writes them; not the GLZ1-packed copies)
// OUT: "GCLP", u32 version 2, u32 triangle count (the .gcol's), the bitset (bit i of byte i/8: triangle i opens), padded to 4;
// then (b132) u32 caps and per cap u32 triangle, f32 height: a kept wall stops bullets only below that height (triangle order)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
typedef struct { double x, y, z; } D3;
static D3 d3(double x, double y, double z) { D3 r = { x, y, z }; return r; }
static D3 sub(D3 a, D3 b) { return d3(a.x - b.x, a.y - b.y, a.z - b.z); }
static D3 add(D3 a, D3 b) { return d3(a.x + b.x, a.y + b.y, a.z + b.z); }
static D3 mul(D3 a, double s) { return d3(a.x * s, a.y * s, a.z * s); }
static double dot(D3 a, D3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
static D3 cross(D3 a, D3 b) { return d3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x); }
typedef struct { D3 a, b, c, n; double mnx, mny, mxx, mxy; int src; } STri;   // src 0 bullet mesh, 1 visible surface
static unsigned char *slurp(const char *p, long *n) {
	FILE *f = fopen(p, "rb"); if (!f) return NULL; fseek(f, 0, SEEK_END); *n = ftell(f); fseek(f, 0, SEEK_SET);
	unsigned char *d = malloc(*n + 16); if (!d || fread(d, 1, *n, f) != (size_t)*n) { fclose(f); free(d); return NULL; } fclose(f); return d;
}
static unsigned u32(const unsigned char *p) { unsigned v; memcpy(&v, p, 4); return v; }
static double ptri(D3 p, const STri *t) {   // distance from p to the triangle
	D3 ab = sub(t->b, t->a), ac = sub(t->c, t->a), ap = sub(p, t->a);
	double d1 = dot(ab, ap), d2 = dot(ac, ap); if (d1 <= 0 && d2 <= 0) return sqrt(dot(ap, ap));
	D3 bp = sub(p, t->b); double d3_ = dot(ab, bp), d4 = dot(ac, bp); if (d3_ >= 0 && d4 <= d3_) return sqrt(dot(bp, bp));
	double vc = d1 * d4 - d3_ * d2; if (vc <= 0 && d1 >= 0 && d3_ <= 0) { double v = d1 / (d1 - d3_); D3 q = add(t->a, mul(ab, v)); D3 e = sub(p, q); return sqrt(dot(e, e)); }
	D3 cp = sub(p, t->c); double d5 = dot(ab, cp), d6 = dot(ac, cp); if (d6 >= 0 && d5 <= d6) return sqrt(dot(cp, cp));
	double vb = d5 * d2 - d1 * d6; if (vb <= 0 && d2 >= 0 && d6 <= 0) { double w = d2 / (d2 - d6); D3 q = add(t->a, mul(ac, w)); D3 e = sub(p, q); return sqrt(dot(e, e)); }
	double va = d3_ * d6 - d5 * d4; if (va <= 0 && (d4 - d3_) >= 0 && (d5 - d6) >= 0) { double w = (d4 - d3_) / ((d4 - d3_) + (d5 - d6)); D3 q = add(t->b, mul(sub(t->c, t->b), w)); D3 e = sub(p, q); return sqrt(dot(e, e)); }
	double den = 1.0 / (va + vb + vc), v = vb * den, w = vc * den; D3 q = add(t->a, add(mul(ab, v), mul(ac, w))); D3 e = sub(p, q); return sqrt(dot(e, e));
}
#define CELL 100.0
#define TH 10.0
int main(int argc, char **argv) {
	if (argc < 4) { fprintf(stderr, "usage: clipopen MAP.gcol MAP.gmap OUT.gclip\n"); return 2; }
	long gn, mn; unsigned char *g = slurp(argv[1], &gn), *m = slurp(argv[2], &mn);
	if (!g || gn < 16 || memcmp(g, "GCOL", 4)) { fprintf(stderr, "clipopen: %s: not a .gcol\n", argv[1]); return 1; }
	if (!m || mn < 16 || memcmp(m, "GMAP", 4)) { fprintf(stderr, "clipopen: %s: not a .gmap\n", argv[2]); return 1; }
	unsigned ver = u32(g + 4), nv = u32(g + 8), nt = u32(g + 12); long o = 16;
	if (ver < 3) { fprintf(stderr, "clipopen: %s: version %u has no flags\n", argv[1], ver); return 1; }
	const float *V = (const float *)(g + o); o += (long)nv * 12; const unsigned *I = (const unsigned *)(g + o); o += (long)nt * 12;
	int ns = (int)u32(g + o); o += 4 + (long)ns * 24; const unsigned char *M = g + o;
	if (o + nt > gn) { fprintf(stderr, "clipopen: %s: truncated\n", argv[1]); return 1; }
	// sources: the bullet meshes (flags BULLET without PLAYER) and the visible solid surfaces
	int cap = 1 << 16, n = 0; STri *S = malloc(sizeof(STri) * cap);
	#define PUSH(A_, B_, C_, SRC_) do { D3 nn_ = cross(sub(B_, A_), sub(C_, A_)); double l_ = sqrt(dot(nn_, nn_)); if (l_ < 1e-6) break; \
		if (n == cap) { cap *= 2; S = realloc(S, sizeof(STri) * cap); } STri *t_ = &S[n++]; t_->a = A_; t_->b = B_; t_->c = C_; t_->n = mul(nn_, 1 / l_); t_->src = SRC_; \
		t_->mnx = fmin(A_.x, fmin(B_.x, C_.x)); t_->mxx = fmax(A_.x, fmax(B_.x, C_.x)); t_->mny = fmin(A_.y, fmin(B_.y, C_.y)); t_->mxy = fmax(A_.y, fmax(B_.y, C_.y)); } while (0)
	for (unsigned i = 0; i < nt; i++) { unsigned fl = M[i] >> 4; if ((fl & 1) || !(fl & 2)) continue;
		unsigned a = I[i * 3], b = I[i * 3 + 1], c = I[i * 3 + 2]; if (a >= nv || b >= nv || c >= nv) continue;
		D3 A = d3(V[a * 3], V[a * 3 + 1], V[a * 3 + 2]), B = d3(V[b * 3], V[b * 3 + 1], V[b * 3 + 2]), C = d3(V[c * 3], V[c * 3 + 1], V[c * 3 + 2]); PUSH(A, B, C, 0); }
	int ncob = n;
	{ unsigned mver = u32(m + 4), ntex = u32(m + 8), nrec = u32(m + 12); long p = 16; (void)mver;
	  for (unsigned t = 0; t < ntex; t++) { if (p + 6 > mn) break; int nm = m[p + 5]; p += 6; for (int k = 0; k < nm; k++) { p += 4 + (long)u32(m + p); } }
	  for (unsigned r = 0; r < nrec && p + 52 <= mn; r++) {
		unsigned mode = u32(m + p + 12), flags = u32(m + p + 16), rv = u32(m + p + 20), ri = u32(m + p + 24); p += 28 + 24; if (flags & 64) p += 8; p += 24;
		int st = 7 + !!(flags & 4) + !!(flags & 64); const float *RV = (const float *)(m + p); p += (long)rv * st * 4; const unsigned short *RI = (const unsigned short *)(m + p); p += (long)ri * 2 + (ri & 1 ? 2 : 0);
		if (p > mn) break;
		if ((flags & (2 | 8)) || mode == 2) continue;   // (no depth write, additive, blended: effects, not surfaces)
		for (unsigned k = 0; k + 2 < ri; k += 3) { unsigned a = RI[k], b = RI[k + 1], c = RI[k + 2]; if (a >= rv || b >= rv || c >= rv) continue;
			D3 A = d3(RV[a * st], RV[a * st + 1], RV[a * st + 2]), B = d3(RV[b * st], RV[b * st + 1], RV[b * st + 2]), C = d3(RV[c * st], RV[c * st + 1], RV[c * st + 2]); PUSH(A, B, C, 1); } } }
	// a grid over x, y (100 cm): each source in the cells its box (+10 cm) touches
	double x0 = 1e30, y0 = 1e30, x1 = -1e30, y1 = -1e30;
	for (unsigned i = 0; i < nv; i++) { x0 = fmin(x0, V[i * 3]); x1 = fmax(x1, V[i * 3]); y0 = fmin(y0, V[i * 3 + 1]); y1 = fmax(y1, V[i * 3 + 1]); }
	x0 -= 2 * CELL; y0 -= 2 * CELL; int gw = (int)((x1 - x0) / CELL) + 3, gh = (int)((y1 - y0) / CELL) + 3;
	int *cnt = calloc((size_t)gw * gh + 1, sizeof(int)), *start = NULL, *list = NULL;
	for (int pass = 0; pass < 2; pass++) {
		if (pass) { start = malloc(sizeof(int) * ((size_t)gw * gh + 1)); start[0] = 0; for (long c = 0; c < (long)gw * gh; c++) start[c + 1] = start[c] + cnt[c]; list = malloc(sizeof(int) * (start[(long)gw * gh] + 1)); memset(cnt, 0, sizeof(int) * (size_t)gw * gh); }
		for (int k = 0; k < n; k++) { const STri *t = &S[k];
			int cx0 = (int)((t->mnx - TH - x0) / CELL), cx1 = (int)((t->mxx + TH - x0) / CELL), cy0 = (int)((t->mny - TH - y0) / CELL), cy1 = (int)((t->mxy + TH - y0) / CELL);
			cx0 = cx0 < 0 ? 0 : cx0; cy0 = cy0 < 0 ? 0 : cy0; cx1 = cx1 >= gw ? gw - 1 : cx1; cy1 = cy1 >= gh ? gh - 1 : cy1;
			if ((long)(cx1 - cx0 + 1) * (cy1 - cy0 + 1) > 40000) continue;   // (a huge floor or sky: not a wall's surface)
			for (int y = cy0; y <= cy1; y++) for (int x = cx0; x <= cx1; x++) { long c = (long)y * gw + x; if (pass) list[start[c] + cnt[c]] = k; cnt[c]++; } } }
	// the hull walls
	int nbits = (nt + 7) / 8; unsigned char *bits = calloc(nbits + 4, 1); int walls = 0, open = 0; double open_m2 = 0, kept_m2 = 0;
	struct { unsigned tri; float z; } *caps = malloc(sizeof(*caps) * 4096); unsigned ncap = 0; double cap_m2 = 0;   // (b132)
	for (unsigned i = 0; i < nt; i++) {
		unsigned fl = M[i] >> 4, mat = M[i] & 15; if (!(fl & 1) || !(fl & 2) || mat != 0) continue;
		unsigned a = I[i * 3], b = I[i * 3 + 1], c = I[i * 3 + 2]; if (a >= nv || b >= nv || c >= nv) continue;
		D3 A = d3(V[a * 3], V[a * 3 + 1], V[a * 3 + 2]), B = d3(V[b * 3], V[b * 3 + 1], V[b * 3 + 2]), C = d3(V[c * 3], V[c * 3 + 1], V[c * 3 + 2]);
		D3 nn = cross(sub(B, A), sub(C, A)); double l = sqrt(dot(nn, nn)), area = l / 2; if (area < 100) continue; nn = mul(nn, 1 / l);
		if (fabs(nn.z) >= 0.3) continue;   // (floors, ramps, ceilings: as they were)
		walls++; int ns_ = (int)(area / 400); if (ns_ < 8) ns_ = 8; if (ns_ > 96) ns_ = 96; int need = 0; double ntop = -1e30;
		for (int s = 0; s < ns_; s++) {
			double r1 = fmod((s + 0.5) * 0.7548776662466927, 1.0), r2 = fmod((s + 0.5) * 0.5698402909980532, 1.0), sq = sqrt(r1);
			D3 P = add(add(mul(A, 1 - sq), mul(B, sq * (1 - r2))), mul(C, sq * r2));
			int cx = (int)((P.x - x0) / CELL), cy = (int)((P.y - y0) / CELL); if (cx < 0 || cy < 0 || cx >= gw || cy >= gh) continue;
			long cc = (long)cy * gw + cx; int vis = 0, bul = 0;
			for (int j = start[cc]; j < start[cc + 1] && !bul; j++) { const STri *t = &S[list[j]];
				if (fabs(dot(t->n, nn)) < 0.7071 || (t->src ? vis : bul)) continue;
				if (ptri(P, t) < TH) { if (t->src) vis = 1; else bul = 1; } }
			if (vis && !bul) { need++; if (P.z > ntop) ntop = P.z; } }
		if (need * 10 < ns_) { bits[i >> 3] |= (unsigned char)(1u << (i & 7)); open++; open_m2 += area / 1e4; } else kept_m2 += area / 1e4;
		// b132 (GitHub #5: bomb site A's wall "goes all the way up to the sky"): a kept wall that rises more than 2 m above the highest
		// point that needs it stops bullets only up to 1 m above that point (its cap; the engine cuts a copy of it there)
		if (need * 10 >= ns_ && ncap < 4096) { double zt = fmax(A.z, fmax(B.z, C.z)); if (zt - ntop > 200) { caps[ncap].tri = i; caps[ncap].z = (float)(ntop + 100); ncap++; cap_m2 += area / 1e4; } }
		if (getenv("CLIPOPEN_REPORT") && need * 10 >= ns_) { double zt = fmax(A.z, fmax(B.z, C.z)), zb = fmin(A.z, fmin(B.z, C.z));
			if (zt - ntop > 300) printf("kept wall %u: z %.0f..%.0f, needed up to %.0f (%.0f cm above), %.1f m2, at %.0f %.0f\n", i, zb, zt, ntop, zt - ntop, area / 1e4, (A.x + B.x + C.x) / 3, (A.y + B.y + C.y) / 3); }
	}
	FILE *f = fopen(argv[3], "wb"); if (!f) { fprintf(stderr, "clipopen: cannot write %s\n", argv[3]); return 1; }
	unsigned hd[3] = { 0, 2, nt }; memcpy(hd, "GCLP", 4); fwrite(hd, 4, 3, f); fwrite(bits, 1, (size_t)((nbits + 3) & ~3), f);
	fwrite(&ncap, 4, 1, f); fwrite(caps, sizeof(*caps), ncap, f); fclose(f);   // b132: version 2 - the caps (triangle, height), in triangle order
	const char *bn = argv[3]; for (const char *q = argv[3]; *q; q++) if (*q == '/' || *q == '\\') bn = q + 1;   // (the file's name, not its folder)
	printf("%s: %u triangles; %d bullet-mesh and %d visible source triangles; %d vertical player walls: %d stop the player only (%.0f m2), %d stop bullets too (%.0f m2), %u of those only up to their visible top (%.0f m2)\n",
		bn, nt, ncob, n - ncob, walls, open, open_m2, walls - open, kept_m2, ncap, cap_m2);
	free(g); free(m); free(S); free(cnt); free(start); free(list); free(bits); free(caps); return 0;
}
