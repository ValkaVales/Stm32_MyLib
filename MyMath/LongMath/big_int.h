#pragma once

#include "Common/consts.h"
#include "Common/types.h"
#include "Radio/Serializer/my_serializer.h"
#include "Radio/Serializer/my_deserializer.h"

typedef i64 BIType;

const int BIGINT_LEN_MAX  = 100;//150;// 128;
const int BIGINT_BPU      = 8 * sizeof(BIType) - 1;
const int BIGINT_BPU2     = 4 * sizeof(BIType);
const BIType BIGINT_LO_MASK  = 0x00000000ffffffff;
const BIType BIGINT_MASK     = 0x7fffffffffffffff;

//#define MONTGOMERY_MUL
//#define SIGNED_BIGINT

class BigInt
{
#ifdef SIGNED_BIGINT
private:
  enum class Sign
  {
    PLUS = 0,
    MINUS
  };
#endif

private:
  int len;
  bool is_valid;
#ifdef SIGNED_BIGINT
  Sign sign;
#endif
  BIType val[BIGINT_LEN_MAX];

#ifdef MONTGOMERY_MUL
  // for Montgomery exp
  BigInt *R,*R1,*m,*n1;
  int N;
#endif

public:
  BigInt();
  BigInt( BIType a );
  BigInt( BigInt const& a );
  BigInt( char const * s, int radix );
  ~BigInt();

  inline bool isValid() const { return is_valid; }
  inline bool isZero () const { return len == 0 || (len == 1 && val[0] == 0); }
  inline bool isEven () const { return len == 0 || (val[0] & 1) == 0; }
  inline bool isOdd  () const { return !isEven(); }

#ifdef SIGNED_BIGINT
  inline bool isNegative() const { return sign == Sign::MINUS; }
#endif
  
  inline int getLen() const { return len; }
  inline BIType getVal( int i ) const { return val[i]; }

  void set( BIType a );
  void set( char const * s, int radix );
  void copyFrom( BigInt const& a );

  void print( int radix, char const * name = NULL );
  void printRaw( char const * name = NULL );

  inline void inc() { sub( 1 ); }
  inline void dec() { add( 1 ); }

  int bitsNum() const;
  inline bool checkBit( int i ) const { return (val[i / BIGINT_BPU] & ((BIType)1 << (i % BIGINT_BPU))) != 0; }

  void add( BigInt const& a );
  void sub( BigInt const& a );
  void add( BIType a );
  void sub( BIType a );

  void shiftLeft();
  void bigShiftLeft();
  void shiftRight();
  void shiftRight( int x );

  void pow( int power );
  void powModP( BigInt power, BigInt const& p );

  int compare( BigInt const& a ) const;
  inline bool eq( BigInt const& a ) const { return compare( a ) == 0; }

  void mul( BigInt const& b );
  void mul( BigInt const& b, int keep );
  void div( BigInt const& b, BigInt& rem );
  void calcRemainder( BigInt const& b );
  void divInt( BIType b, BIType& rem );

#ifdef MONTGOMERY_MUL
  void initModExp   ( BigInt const& M );
  void modExp       ( BigInt const& e );
#endif

  //void modExpSimple ( BigInt const& e, BigInt const& M );

  static BIType greatestCommonDivisor( BigInt const& a, BigInt const& b );

#ifdef SIGNED_BIGINT
  void signMul( BigInt const& b );
  void signDiv( BigInt const& b, BigInt& rem );
  void signSub( BigInt const& a );
  void modInverse( BigInt const& m );
#endif

  void serialize  ( MySerializer   & serializer );
  void deserialize( MyDeserializer & ds );

protected:
  //static void monMul(BigInt &x, BigInt &y, BigInt& m, BigInt& n1, int N);
};

