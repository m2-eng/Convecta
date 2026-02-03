/**
 *  author  Markus Maier
 *  copyrights by Markus Maier
 */

#ifndef BUFFER_H
#define BUFFER_H

typedef struct sBuffer {
   double rpm;
} tBuffer;

typedef enum eBuffer_elems {
   eBuffer_elems_0 = 0,
   eBuffer_elems_1 = 1,
   eBuffer_elems_length = 2,
} tBuffer_elems;

class buffer
{
private:
   bool debugInfoEnabled = false;

   tBuffer buf[eBuffer_elems_length];
   tBuffer_elems writeBuf;

public:
   buffer();

   tBuffer* getWriteBuffer( void );
   void switchWriteBuffer();

   tBuffer* getReadBuffer( void );

   void enableDebugInfo(void);
   void disableDebugInfo(void);
};

#endif
