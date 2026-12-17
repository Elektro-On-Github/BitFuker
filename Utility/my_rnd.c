#include <stdint.h>

uint32_t my_rnd(void) {
    // con static sta in ram, cosi ogni volta che runni my_rand() il seed non si resetta
    // btw il seed sarebbe la roba dentro x
    //comunque e' meglio usare uint32_t invece che int perche' e' un unsigned a 32bit, quindi non fa overflow (semmai si resetta)
    static uint32_t x = 123456789;

    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;

    return x;
}