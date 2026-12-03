//defines.h
// Write 8 bits (1 byte) into a specific position of a 32-bit register
#define WRITEBYTE(WORD,STARTBIT,BYTE)\
WORD=((WORD&~((u32)0xFF<<STARTBIT))|((u32)BYTE<<STARTBIT))


// Read a single bit from a register (returns 0 or 1)
#define READBIT(WORD,BIT) ((WORD>>BIT)&1)

// Set a specific bit in a register to 1
#define SETBIT(WORD,BIT) ((WORD)|=(1<<BIT))

// Write 4 bits (nibble) into a specific position of a register
#define WRITENIBBLE(WORD,STARTBIT,BYTE)\
(WORD=((WORD&~(0XF<<STARTBIT))|((BYTE)<<STARTBIT)))

// Read 4 bits (nibble) from a specific position of a register
#define READNIBBLE(WORD,STARTBIT)((WORD>>STARTBIT)&0X0F)




