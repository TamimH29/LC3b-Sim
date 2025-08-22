;test lshf and rshfl, jsr
        .ORIG x4000
        LEA R0, TEN
        LEA R5, LIST1
        LDW R5, R5, #0
        LEA R6, LIST2
        LDW R6, R6, #0

        LDW R1, R0, #0
        AND R2, R2, #0

LOOP    LSHF R3, R1, #2
        JSR STOREQUAD
        RSHFL R4, R1, #1
        JSR STOREHALF
        ADD R2, R2, #1
        ADD R1, R1, #-1
        BRZ DONE
        BR LOOP

STOREQUAD   STW R3, R5, #0
            ADD R5, R5, #2
            RET 

STOREHALF   STW R4, R6, #0
            ADD R6, R6, #2
            RET

DONE    HALT

TEN   .FILL x000A
LIST1 .FILL x3000       ;40, 36, 32, 28, 24, 20, 16, 12, 8, 4, 0 in hex
LIST2 .FILL x3100       ;5, 4, 4, 3, 3, 2, 2, 1, 1, 0 in hex

.END