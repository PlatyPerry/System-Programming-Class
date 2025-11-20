#ifndef F12_H
#define F12_H

// pointer types for interface slots
typedef void (*f12_void_void_f)(void);
typedef int  (*f12_int_void_f)(void);

// runtime representation of interface f12
typedef struct
{
    f12_void_void_f f1;
    f12_int_void_f  f2;
} f12;

/*
 * f12 *f = f12_bind(char *module, char *errmsg);
 *   Attempt to load lib<module>.so and bind it to interface f12.
 *   On success: return malloc()'d f12*, slots filled with function
 *               pointers to f1 and f2.
 *   On failure: copy message into errmsg and return NULL.
 */
f12 *f12_bind(char *module, char *errmsg);

#endif
