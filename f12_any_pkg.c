/*
 * f12_any_pkg: try to access a package via interface "f12"
 */

#include <stdio.h>
#include <stdlib.h>

#include "f12.h"

int main(int argc, char **argv)
{
    if (argc < 2)
    {
        fprintf(stderr, "Usage: %s pkg1|pkg2|pkg3 ...\n", argv[0]);
        return 1;
    }

    for (int i = 1; argv[i] != NULL; i++)
    {
        char *module = argv[i];
        char errmsg[1024];

        printf("=== Trying module '%s' ===\n", module);

        f12 *f = f12_bind(module, errmsg);
        if (f == NULL)
        {
            fprintf(stderr, "Bind failed: %s\n\n", errmsg);
            continue;
        }

        // call through the interface slots
        f->f1();
        int n = f->f2();
        printf("f2 returned %d\n\n", n);

        free(f);
    }

    return 0;
}
