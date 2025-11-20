#ifndef LOOKUP_H
#define LOOKUP_H

// pkg_info: information record about what we're binding to/from..
typedef struct
{
    void *dl;        // result of dlopen on libname
    char *module;    // name of the module we're binding to
    char *interface; // (unused here, but useful for extensions)
    char *errmsg;    // pointer to space for error message
    char *libname;   // name of the library we're binding to
} pkg_info;

// look within info->dl for funcname or module_funcname.
// return pointer if found, NULL and set errmsg otherwise.
void *lookup_function(pkg_info *info, char *funcname);

#endif
