/**
 * @file    buffer.cpp
 * @author  Markus Maier
 *
 * @copyright Copyright under CC-BY-NC-SA license https://creativecommons.org/licenses/by-nc-sa/4.0/
 */

#include "buffer.h"

buffer::buffer( void )
{
   writeBuf = eBuffer_elems_0;
}

tBuffer* buffer::getWriteBuffer( void )
{
   tBuffer *b;

   if( writeBuf == eBuffer_elems_0 )
   {
      b = &buf[eBuffer_elems_0];
   }
   else
   {
      b = &buf[eBuffer_elems_1];
   }

   return b;
}

void buffer::switchWriteBuffer()
{
   if( writeBuf == eBuffer_elems_0 )
   {
      writeBuf = eBuffer_elems_1;
   }
   else
   {
      writeBuf = eBuffer_elems_0;
   }
}

tBuffer* buffer::getReadBuffer( void )
{
   tBuffer *b;

   if( writeBuf == eBuffer_elems_0 )
   {
      b = &buf[eBuffer_elems_1];
   }
   else
   {
      b = &buf[eBuffer_elems_0];
   }

   return b;
}

void buffer::enableDebugInfo( void )
{
    debugInfoEnabled = true;
}

void buffer::disableDebugInfo( void )
{
    debugInfoEnabled = false;
}
