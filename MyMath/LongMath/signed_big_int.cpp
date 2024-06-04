#include "big_int.h"

#ifdef SIGNED_BIGINT

void BigInt::signSub( BigInt const& a )
{
  // sign operations
  if ( sign == Sign::PLUS && a.sign == Sign::PLUS )
  {
    if ( compare( a ) < 0 )
    {
      BigInt t( a );
      t.sub( *this );

      copyFrom( t );
      sign = Sign::MINUS;
    } else
    {
      sub( a );
      sign = Sign::PLUS;
    }
    return;
  }

  if ( sign == Sign::PLUS && a.sign == Sign::MINUS )
  {
    add( a );
    sign = Sign::PLUS;
    return;
  }

  if ( sign == Sign::MINUS && a.sign == Sign::PLUS )
  {
    add( a );
    sign = Sign::MINUS;
    return;
  }

  if ( sign == Sign::MINUS && a.sign == Sign::MINUS )
  {
    if ( compare( a ) < 0 )
    {
      BigInt t( a );
      t.sub( *this );

      copyFrom( a );
      sign = Sign::PLUS;
    } else
    {
      sub( a );
      sign = Sign::MINUS;
      if ( isZero() )
        sign = Sign::PLUS;
    }
  }
}


void BigInt::signMul( BigInt const& b )
{
  int flag = 0;
  if ( sign != b.sign )
    flag = 1;

  mul( b, BIGINT_LEN_MAX * 64 );

  sign = flag ? Sign::MINUS : Sign::PLUS;
}

void BigInt::signDiv( BigInt const& b, BigInt& rem )
{
  int flag = 0;
  if ( sign != b.sign ) flag = 1;

  div( b, rem );

  sign = flag ? Sign::MINUS : Sign::PLUS;
}


void BigInt::modInverse( BigInt const& m )
{
  BigInt j( 1 );
  BigInt i( 0 );
  BigInt b( m );
  BigInt c( *this );
  BigInt x;
  BigInt y;

  while ( !c.isZero() )
  {
    x.copyFrom( b );
    x.signDiv( c, y );
    b.copyFrom( c );
    c.copyFrom( y );
    y.copyFrom( j );

    j.signMul( x );
    i.signSub( j );
    j.copyFrom( i );

    i.copyFrom( y );
  }

  if ( i.isNegative() )
  {
    // i += m;
    j.copyFrom( m );
    j.sub( i );
    j.sign = Sign::PLUS;

    copyFrom( j );

    return;
  }

  copyFrom( i );
}

#endif // SIGNED_BIGINT
