#include "segment3f.h"


Segment3F::Segment3F()
{
}

Segment3F::Segment3F( Real x1, Real y1, Real z1,  Real x2, Real y2, Real z2 )
  : p1 ( x1, y1, z1 )
  , p2 ( x2, y2, z2 )
{
}

