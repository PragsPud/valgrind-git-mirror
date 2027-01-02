// See https://bugs.kde.org/show_bug.cgi?id=531254
#include <stddef.h>
#include "valgrind.h"

static char pool[256] __attribute__((aligned(16)));
char* interior;

int main(void)
{
   // this is _not_ word aligned on either 32bit or 64bit
   char* block = pool + 2;

   VALGRIND_MALLOCLIKE_BLOCK(block, 128, 0, 0);
   // this will trigger the "newarray" heuristic
   interior = block + sizeof(size_t);
}


