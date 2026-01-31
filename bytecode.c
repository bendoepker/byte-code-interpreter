#include "bytecode.h"
#include <stdio.h>
#include <stdlib.h>
#include <setjmp.h>
extern void *memcpy(void *restrict dest, const void *restrict src, size_t n);

#define NUM_REGISTERS 16

jmp_buf jenv = {0};

static inline enum Opcode get_next_op(Bytecode *bc) {
    if(bc->position > bc->length) longjmp(jenv, 0);
    // printf("Opcode: %ld\n", bc->bc[bc->position]);
    return bc->bc[bc->position++];
}

static inline float get_double(Bytecode *bc) {
    if(bc->position > bc->length) longjmp(jenv, 0);
     return((double*)bc->bc)[bc->position++];
}

static inline i64 get_int(Bytecode *bc) {
    if(bc->position > bc->length) longjmp(jenv, 0);
    return bc->bc[bc->position++];
}

static inline void stack_store(u64* stack, void* reg, u64 sp, u64 offset) {
    if(offset > sp) longjmp(jenv, 0);
    memcpy(&(stack[sp - offset]), reg, sizeof(u64));
}

static inline void stack_load(u64* stack, void* reg, u64 sp, u64 offset) {
    if(offset > sp) longjmp(jenv, 0);
    memcpy(reg, &(stack[sp - offset]), sizeof(u64));
}

u32 execute_bytecode(Bytecode *bc) {

    #define MiB(x) (1 * 1024 * 1024)
    u64     stack_max = MiB(1);
    #undef MiB
    u64     sp = 0;
    u64     *stack = malloc(sizeof(u64) * stack_max);
    if(!stack)
        return 1;

    u8      cmpreg = 0;
    i64     irreg = 0;
    i64     ireg[NUM_REGISTERS] = {0};
    double  freg[NUM_REGISTERS] = {0};
    double  frreg = 0;

    enum Opcode cur_op = get_next_op(bc);
    if(setjmp(jenv)) {
        cur_op = ESTOP;
        printf("Process aborted");
    }

    for(;;) {
        i64 idx1 = 0, idx2 = 0, idx3 = 0;
        switch(cur_op) {
/* Move opcodes */
            case MOVI:
                ireg[get_int(bc)] = irreg;
                break;
            case MOVRI:
                idx1 = get_int(bc);
                ireg[idx1] = get_int(bc);
                break;
            case MOVRRI:
                idx1 = get_int(bc);
                ireg[idx1] = ireg[get_int(bc)];
                break;
            case MOVF:
                freg[get_int(bc)] = frreg;
                break;
            case MOVRF:
                idx1 = get_int(bc);
                freg[idx1] = get_double(bc);
                break;
            case MOVRRF:
                idx1 = get_int(bc);
                freg[idx1] = freg[get_int(bc)];
                break;

/* Stack Manipulation */
            case LOADI:
                idx1 = get_int(bc);
                stack_load(stack, ireg + idx1, sp, get_int(bc));
                break;
            case STOREI:
                idx1 = get_int(bc);
                stack_store(stack, ireg + idx1, sp, get_int(bc));
                break;
            case PUSHI:
                sp++;
                if(sp > stack_max) goto stack_overflow;
                idx1 = get_int(bc);
                memcpy(stack + sp, &ireg[idx1], sizeof(u64));
                break;
            case POPI:
                if(!sp) goto stack_underflow;
                idx1 = get_int(bc);
                memcpy(ireg + idx1, stack + sp, sizeof(u64));
                sp--;
                break;
            case LOADF:
                idx1 = get_int(bc);
                stack_load(stack, freg + idx1, sp, get_int(bc));
                break;
            case STOREF:
                idx1 = get_int(bc);
                stack_store(stack, freg + idx1, sp, get_int(bc));
                break;
            case PUSHF:
                sp++;
                if(sp > stack_max) goto stack_overflow;
                idx1 = get_int(bc);
                memcpy(stack + sp, &freg[idx1], sizeof(u64));
                break;
            case POPF:
                if(!sp) goto stack_underflow;
                idx1 = get_int(bc);
                memcpy(freg + idx1, stack + sp, sizeof(u64));
                sp--;
                break;

/* Integer Arithmetic */
            case ADDI:
                irreg = ireg[get_int(bc)] + ireg[get_int(bc)];
                break;
            case SUBI:
                irreg = ireg[get_int(bc)] - ireg[get_int(bc)];
                break;
            case MULI:
                irreg = ireg[get_int(bc)] * ireg[get_int(bc)];
                break;
            case DIVI:
                irreg = ireg[get_int(bc)] / ireg[get_int(bc)];
                break;
            case INCRI:
                ireg[get_int(bc)]++;
                break;
            case DECRI:
                ireg[get_int(bc)]--;
                break;

/* Floating Point Arithmetic */
            case ADDF:
                frreg = freg[get_int(bc)] + freg[get_int(bc)];
                break;
            case SUBF:
                frreg = freg[get_int(bc)] - freg[get_int(bc)];
                break;
            case MULF:
                frreg = freg[get_int(bc)] * freg[get_int(bc)];
                break;
            case DIVF:
                frreg = freg[get_int(bc)] / freg[get_int(bc)];
                break;
            case INCRF:
                freg[get_int(bc)]++;
                break;
            case DECRF:
                freg[get_int(bc)]--;
                break;

/* Comparison Opcodes */
    /* Integer */
            case CMPEI:
                idx1 = get_int(bc);
                idx2 = get_int(bc);
                cmpreg = ireg[idx1] == ireg[idx2] ? 1 : 0;
                break;
            case CMPNEI:
                idx1 = get_int(bc);
                idx2 = get_int(bc);
                cmpreg = ireg[idx1] != ireg[idx2] ? 1 : 0;
                break;
            case CMPLTI:
                idx1 = get_int(bc);
                idx2 = get_int(bc);
                cmpreg = ireg[idx1] < ireg[idx2] ? 1 : 0;
                break;
            case CMPLTEI:
                idx1 = get_int(bc);
                idx2 = get_int(bc);
                cmpreg = ireg[idx1] <= ireg[idx2] ? 1 : 0;
                break;
            case CMPGTI:
                idx1 = get_int(bc);
                idx2 = get_int(bc);
                cmpreg = ireg[idx1] > ireg[idx2] ? 1 : 0;
                break;
            case CMPGTEI:
                idx1 = get_int(bc);
                idx2 = get_int(bc);
                cmpreg = ireg[idx1] >= ireg[idx2] ? 1 : 0;
                break;
    /* Floating Point */
            case CMPEF:
                idx1 = get_int(bc);
                idx2 = get_int(bc);
                cmpreg =freg[idx1] == freg[idx2] ? 1 : 0;
                break;
            case CMPNEF:
                idx1 = get_int(bc);
                idx2 = get_int(bc);
                cmpreg = freg[idx1] != freg[idx2] ? 1 : 0;
                break;
            case CMPLTF:
                idx1 = get_int(bc);
                idx2 = get_int(bc);
                cmpreg = freg[idx1] < freg[idx2] ? 1 : 0;
                break;
            case CMPLTEF:
                idx1 = get_int(bc);
                idx2 = get_int(bc);
                cmpreg = freg[idx1] <= freg[idx2] ? 1 : 0;
                break;
            case CMPGTF:
                idx1 = get_int(bc);
                idx2 = get_int(bc);
                cmpreg = freg[idx1] > freg[idx2] ? 1 : 0;
                break;
            case CMPGTEF:
                idx1 = get_int(bc);
                idx2 = get_int(bc);
                cmpreg = freg[idx1] >= freg[idx2] ? 1 : 0;
                break;

/* Jump Opcodes */
            case TJMP:
                idx1 = get_int(bc);
                if(cmpreg) {
                    bc->position = idx1;
                }
                break;
            case JMP:
                bc->position = get_int(bc);
                break;

/* Print register */
            case PRNTI:
                printf("%ld\n", ireg[get_int(bc)]);
                break;
            case PRNTF:
                printf("%f\n", freg[get_int(bc)]);
                break;

/* Placeholder */
            case NOOP:
                break;

/* Exit codes */
            case STOP:
                return 0;
stack_underflow:
                printf("Stack underflow detected, process aborting\n");
                cur_op = ESTOP;
                continue;
stack_overflow:
                printf("Stack overflow detected, process aborting\n");
            case ESTOP:
                return 1;
        }
        cur_op = get_next_op(bc);
    }
}
