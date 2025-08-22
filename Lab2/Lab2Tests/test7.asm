    .ORIG x4000

    LEA R0, LIST
    LDW R0, R0, #0

    AND R4, R4, #0
    LEA R1, START
    
LOOP  LDB R2, R1, #0
    LSHF R3, R2, #1
    STB R3, R0, #0
    ADD R1, R1, #1
    ADD R0, R0, #1
    ADD R4, R4, #1
    ADD R5, R4, #-8

    BRN LOOP

    TRAP x25

START   .FILL x0017
        .FILL x12FF
        .FILL xAB45
        .FILL x2486

LIST    .FILL x5000

;0x5000: 0x002e
;0x5002: 0x24fe
;0x5004: 0x568a
;0x5006: 0x480c

.END