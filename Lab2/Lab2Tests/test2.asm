;my mul_bytes program but loading numbers into memory

        .ORIG x3000
        LEA R0, MEM
        LDW R0, R0, #0
        LEA R1, NUM1
        LDW R1, R1, #0
        STB R1, R0, #0
        LEA R1, NUM1
        LDW R1, R1, #1
        STB R1, R0, #1

        AND R6, R6, #0  ;clear running total
        LEA R1, MEM     
        LDW R0, R1, #0  ;load x3100 into R0
        LDB R1, R0, #0  ;first num in R1
        LDB R2, R0, #1  ;second num in R2
        
        LEA R4, SHFTVAL 
        LDW R3, R4, #0  ;get x80 to use as mask to check if shift needed
        AND R4, R3, R2
        BRz NEXT1       ;if 0, don't shift
        LSHF R5, R1, #7 ;shift first num and load into R5
        ADD R6, R6, R5  ;add shifted amount to running total

NEXT1   RSHFL R3, R3, #1  ;right shift mask for next bit
        AND R4, R3, R2
        BRz NEXT2
        LSHF R5, R1, #6
        ADD R6, R6, R5

NEXT2   RSHFL R3, R3, #1
        AND R4, R3, R2
        BRz NEXT3
        LSHF R5, R1, #5
        ADD R6, R6, R5

NEXT3   RSHFL R3, R3, #1
        AND R4, R3, R2
        BRz NEXT4
        LSHF R5, R1, #4
        ADD R6, R6, R5

NEXT4   RSHFL R3, R3, #1
        AND R4, R3, R2
        BRz NEXT5
        LSHF R5, R1, #3
        ADD R6, R6, R5

NEXT5   RSHFL R3, R3, #1
        AND R4, R3, R2
        BRz NEXT6
        LSHF R5, R1, #2
        ADD R6, R6, R5

NEXT6   RSHFL R3, R3, #1
        AND R4, R3, R2
        BRz NEXT7
        LSHF R5, R1, #1
        ADD R6, R6, R5

NEXT7   RSHFL R3, R3, #1
        AND R4, R3, R2
        BRz STORE
        LSHF R5, R1, #0
        ADD R6, R6, R5

STORE   STB R6, R0, #2     ;after finish, store result byte
        RSHFL R6, R6, #8   ;shift top 8 bits to bottom 8
        BRnp OF            ;if nonzero result, overflow
        
        AND R4, R4, #0
        STB R4, R0, #3  ;store 0 for no overflow
        BR DONE

OF      AND R4, R4, #0
        ADD R4, R4, #1  
        STB R4, R0, #3  ;store 1 for overflow

DONE    HALT

MEM     .FILL x3100
SHFTVAL .FILL x0080
NUM1    .FILL #100
NUM2    .FILL #3

.END
