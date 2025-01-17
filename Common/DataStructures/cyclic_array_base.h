#pragma once

#include "Common/types.h"


class CyclycArrayBase
{
private:
  u16 total_size;
  u16 i1;
  u16 i2;
  u16 count;

public:
  CyclycArrayBase( u16 size );

  void resetIndices();

  inline u16 totalSize() const { return total_size; }
  inline u16 curCount () const { return count     ; }

  inline bool isEmpty() const { return count == 0; }
  inline bool isFull () const { return count == total_size; }

  inline u16 startIdx() const { return i1; }
  inline u16 endIdx  () const { return i2; }

protected:
  void elemPushed();
  void elemPoped();
};

