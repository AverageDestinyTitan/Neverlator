#include <intrin.h>
#include <cstdlib>
#include <Windows.h>
#include <qtypes.h>
#include <cstdint>

typedef uint8_t ubyte;
typedef int8_t sbyte;
typedef uint16_t ushort;

namespace utilFunctions{
inline ushort pack2USHORT(ubyte arg1, ubyte arg2, ubyte = 0) noexcept{
    return(ushort)( (arg1 << 8) | (arg2) );
}


};


inline void NO_OP(ubyte = 0,ubyte = 0,ubyte = 0)noexcept{return;} // PC is incremented by the loop anyways.

void PAUSE(ubyte arg1 = 0, ubyte arg2 = 0, ubyte arg3 = 0)noexcept{
    ushort cycles = utilFunctions::pack2USHORT(arg1, arg2);
    if(cycles == 0) return;
    for(ushort i = 0; i < cycles; i++){_mm_pause();}
}

