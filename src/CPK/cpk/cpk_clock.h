#if !defined(CPK_CLOCK_H)
#define CPK_CLOCK_H

/* Split both factors into quotients and remainders so the conversion
 * does not need the full ticks * frequency product. */
#define SCALE(x, y, d) \
    (((x) / (d)) * (y) + (((y) / (d)) * ((x) % (d)) + \
     (((y) % (d)) * ((x) % (d))) / (d)))

#endif
