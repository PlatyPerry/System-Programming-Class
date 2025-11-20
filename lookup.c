/*
 * lookup: helper to search for a function symbol in a dl
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dlfcn.h>

#include "lookup.h"

void *lookup_function(pkg_info *info, char *funcname)
{
    // try plain name first
    void *p = dlsym(info->dl, funcname);
    if (p != NULL)
    {
        return p;
    }

    // then try module_foo
    char fullname[1024];
    snprintf(fullname, sizeof(fullname), "%s_%s", info->module, funcname);
    p = dlsym(info->dl, fullname);
    if (p != NULL)
    {
        return p;
    }

    // failure
    snprintf(info->errmsg, 1024,
             "No symbol '%s' or '%s' in %s",
             funcname, fullname, info->libname);
    return NULL;
}
