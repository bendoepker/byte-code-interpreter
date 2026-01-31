#ifndef BYTECODE_H
#define BYTECODE_H

#include <stdint.h>
#include <stddef.h>

typedef uint8_t     u8;
typedef uint16_t    u16;
typedef uint32_t    u32;
typedef uint64_t    u64;
typedef int8_t      i8;
typedef int16_t     i16;
typedef int32_t     i32;
typedef int64_t     i64;

enum Opcode : u64 {
    /* Stop execution */
    STOP = 0,   // Stop                     -- terminate execution of the bytestream with code 0
    ESTOP,      // Emergency stop           -- terminate execution of the bytestream with code 1

    /* Integer Arithmetic */
    ADDI,       // Add (reg1) (reg2)        -- adds values from (reg1) and (reg2) and puts them in the result register
    SUBI,       // Subtract (reg1) (reg2)   -- subtracts values from (reg1) and (reg2) and puts the result in the result register
    MULI,       // Multiply (reg1) (reg2)   -- multiplies values from (reg1) and (reg2) and puts the result in the result register
    DIVI,       // Divide (reg1) (reg2)     -- divides (reg1) by (reg2) and puts the result in the result register
    INCRI,      // Increment (reg)          -- increments the value in a register, the result stays in that register
    DECRI,      // Decrement (reg)          -- decrements the value in a register, the result stays in that register

    /* Floating point Arithmetic */
    ADDF,       // Add (reg1) (reg2)        -- adds values from (reg1) and (reg2) and puts them in the result register
    SUBF,       // Subtract (reg1) (reg2)   -- subtracts values from (reg1) and (reg2) and puts the result in the result register
    MULF,       // Multiply (reg1) (reg2)   -- multiplies values from (reg1) and (reg2) and puts the result in the result register
    DIVF,       // Divide (reg1) (reg2)     -- divides (reg1) by (reg2) and puts the result in the result register
    INCRF,      // Increment (reg)          -- increments the value in a register, the result stays in that register
    DECRF,      // Decrement (reg)          -- decrements the value in a register, the result stays in that register

    /* Push / Pop a value onto the stack */
    PUSHI,      // Push (reg)               -- Pushes the value from (reg) onto the stack
    PUSHF,      // Push (reg)               -- Pushes the value from (reg) onto the stack
    POPI,       // Pop (reg)                -- Pops a value from the stack and puts it into (reg)
    POPF,       // Pop (reg)                -- Pops a value from the stack and puts it into (reg)

    /* Stack manipulation */
    LOADI,      // Load (reg) (spo)         -- Loads a value from the stack at (spo) offset from the stack pointer into (reg)
    STOREI,     // Store (reg) (spo)        -- Stores a value on the stack at (spo) offset from the stack pointer from (reg)
    LOADF,      // Load (reg) (spo)         -- Loads a value from the stack at (spo) offset from the stack pointer into (reg)
    STOREF,     // Store (reg) (spo)        -- Stores a value on the stack at (spo) offset from the stack pointer from (reg)

    /* Typical move opcodes */
    /* Integer registers */
    MOVI,       // Move (reg)               -- moves value from result register to (reg)
    MOVRI,      // Move (reg) (int)         -- moves (int) into (reg)
    MOVRRI,     // Move (reg1) (reg2)       -- moves value from (reg2) to (reg1)
    /* Floating point registers */
    MOVF,       // Move (reg)               -- moves value from result register to (reg)
    MOVRF,      // Move (reg) (float)       -- moves (float) into (reg)
    MOVRRF,     // Move (reg1) (reg2)       -- moves value from (reg2) to (reg1)

    /* No operation */
    NOOP,       // No op                    -- does nothing

    /* Compare (not) equal */
    /* Integer */
    CMPEI,      // Cmpe (reg1) (reg2)       -- Compare (reg1) and (reg2) for equality, sets the cmpreg to the result
    CMPNEI,     // Cmpne (reg1) (reg2)      -- Compare (reg1) and (reg2) for inequality, sets the cmpreg to the result
    CMPLTI,     // Cmplt (reg1) (reg2)      -- Compare if (reg1) is less than (reg2), sets the cmpreg to the result
    CMPLTEI,    // Cmplte (reg1) (reg2)     -- Compare if (reg1) is less than or equal to (reg2), sets cmpreg to the result
    CMPGTI,     // Cmpgt (reg1) (reg2)      -- Compare if (reg1) is greater than (reg2), sets the cmpreg to the result
    CMPGTEI,    // Cmpgte (reg1) (reg2)     -- Compare if (reg1) is greater than (reg2), sets the cmpreg to the result
    /* Floating point */
    CMPEF,      // Cmpe (reg1) (reg2)       -- Compare (reg1) and (reg2) for equality, sets the cmpreg to the result
    CMPNEF,     // Cmpne (reg1) (reg2)      -- Compare (reg1) and (reg2) for inequality, sets the cmpreg to the result
    CMPLTF,     // Cmplt (reg1) (reg2)      -- Compare if (reg1) is less than (reg2), sets the cmpreg to the result
    CMPLTEF,    // Cmplte (reg1) (reg2)     -- Compare if (reg1) is less than or equal to (reg2), sets cmpreg to the result
    CMPGTF,     // Cmpgt (reg1) (reg2)      -- Compare if (reg1) is greater than (reg2), sets the cmpreg to the result
    CMPGTEF,    // Cmpgte (reg1) (reg2)     -- Compare if (reg1) is greater than (reg2), sets the cmpreg to the result

    TJMP,       // Tjmp (pos)               -- Test cmpreg and jump to (pos) in the bytestream if true
    JMP,        // Jmp (pos)                -- jump to (pos) in the bytestream

    /* Print the integer or double register */
    PRNTI,      // Print (reg)              -- Print the contents of (reg)
    PRNTF,      // Print (reg)              -- Print the contents of (reg)
};

typedef struct {
    u64 *bc;
    u64 length;
    u64 position;
} Bytecode;

u32 execute_bytecode(Bytecode *bc);

#endif //BYTECODE_H
