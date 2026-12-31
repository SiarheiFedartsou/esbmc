#include <assert.h>

typedef unsigned lanes __attribute__((vector_size(8)));
extern lanes nondet_lanes(void);

int main(void)
{
  lanes v = nondet_lanes();
  lanes mask = nondet_lanes();

  // Both operands use the previous vector, doubling the paths to its input.
  for (unsigned i = 0; i < 31; ++i)
    v = v ^ (v & mask);

  assert((v[0] & mask[0]) == 0);
}
