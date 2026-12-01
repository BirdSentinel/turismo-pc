/*
 * LIBGTE's internal sine table, which rsin and rcos read.
 */
#ifndef _GTE_INT_H_
#define _GTE_INT_H_

/*
 * Quarter-wave sine table (defined in sincos.c), angle 4096 per turn, value in 4096ths:
 * round(sin(i * 2*pi / 4096) * 4096) for i = 0..1024 (0..90 deg).
 */
extern short rsin_tbl[1025];

#endif /* _GTE_INT_H_ */
