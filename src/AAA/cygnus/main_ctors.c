/* Cygnus libgcc2 constructor/destructor driver for resident startup.
 * The empty ctor/dtor lists terminate at the start of .data. */
typedef int (*Initializer)(void);
extern Initializer __ctors[], __ctors_end[], __dtors[], __dtors_end[];
extern int atexit(void (*fn)(void));
typedef void (*AtexitFn)(void (*fn)(void));

void __do_global_dtors(void)
{
    Initializer *p;
    for (p = __dtors; p < __dtors_end; p++)
        (*p)();
}

void __do_global_ctors(void)
{
    Initializer *p;
    for (p = __ctors_end; p > __ctors; )
        (*--p)();
    ((AtexitFn)atexit)(__do_global_dtors);
}

void __main(void)
{
    static int initialized;
    if (!initialized) {
        initialized = 1;
        __do_global_ctors();
    }
}
