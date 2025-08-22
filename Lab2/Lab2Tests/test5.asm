; test rsfha sign

    .ORIG x3000

    AND R0, R0, #0
    ADD R1, R0, #-6

LOOP    RSHFA R1, R1, #1
        ADD R2, R1, #1
        BRz DONE
        BR LOOP

DONE HALT

    .END