;test xor and not, also byte storage

    .ORIG x3000

    LEA R0, NUM
    LDW R1, R0, #0

    XOR R2, R1, #3
    NOT R3, R1

    STB R2, R0, #1
    STB R3, R0, #3

    HALT

NUM .FILL #14

;0x300e: 0x0d0e
;0x3010: 0x00f1
;N set in final condition

.END