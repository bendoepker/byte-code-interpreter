#include "bytecode.h"

typedef union {
    double f;
    u64 i;
} DDX;

#define DOUBLE(x) ((union{double f; u64 i;}){.f = (x)}).i

int main() {
    u64 bcl[] = {
        MOVRI, 0, 0,
        MOVRI, 1, 10,
        CMPGTEI, 0, 1,
        TJMP, 19,
        PUSHI, 0,
        PRNTI, 0,
        INCRI, 0,
        JMP, 6,
        MOVRI, 2, 69,
        PRNTI, 2,
        POPI, 3,
        PRNTI, 3,
        STOP
    };

    Bytecode bc = {
        .bc = bcl,
        .length = sizeof(bcl) / sizeof(u64)
    };

    execute_bytecode(&bc);
}
