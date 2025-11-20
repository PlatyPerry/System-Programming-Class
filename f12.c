/*
 * interface f12: manually translated into plain C using libdl
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dlfcn.h>

#include "f12.h"
#include "lookup.h"

f12 *f12_bind(char *module, char *errmsg)
{
    char libname[1024];
    snprintf(libname, sizeof(libname), "lib%s.so", module);

    void *dl = dlopen(libname, RTLD_NOW);
    if (dl == NULL)
    {
        snprintf(errmsg, 1024,
                 "f12_bind: dlopen of %s failed: %s",
                 libname, dlerror());
        return NULL;
    }

    f12 *in = malloc(sizeof(*in));
    if (in == NULL)
    {
        strcpy(errmsg, "f12_bind: malloc() failed");
        return NULL;
    }

    pkg_info info;
    info.dl      = dl;
    info.module  = module;
    info.interface = "f12";
    info.errmsg  = errmsg;
    info.libname = libname;

    in->f1 = (f12_void_void_f) lookup_function(&info, "f1");
    if (in->f1 == NULL)
    {
        free(in);
        return NULL;
    }

    in->f2 = (f12_int_void_f) lookup_function(&info, "f2");
    if (in->f2 == NULL)
    {
        free(in);
        return NULL;
    }

    return in;
}
