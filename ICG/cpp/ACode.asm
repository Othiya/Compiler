.MODEL SMALL
.STACK 1000H

.DATA
CR EQU 0DH
LF EQU 0AH
number DB "00000$"

.CODE

main PROC
MOV AX,@DATA
MOV DS,AX
PUSH BP
MOV BP,SP
SUB SP,2

L1:


L2:

MOV AX,[BP-2]
MOV DX, AX
MOV AX,0
CMP DX, AX
JG L3
PUSH 0
JMP L4

L3:

PUSH 1

L4:

POP AX
CMP AX,0
JNE L6

L9:

MOV AX,[BP-2]
MOV DX, AX
MOV AX,10
CMP DX, AX
JL L10
PUSH 0
JMP L11

L10:

PUSH 1

L11:


L5:

POP AX
CMP AX, 0
JNE L6
JMP L7

L6:

PUSH 1
JMP L8

L7:

PUSH 0


L8:

POP AX
CMP AX,0
JE L12
MOV AX,100
MOV [BP-2],AX
JMP L13

L12:

MOV AX,200
MOV [BP-2],AX

L13:


L14:

MOV AX,[BP-2]
MOV DX, AX
MOV AX,20
CMP DX, AX
JG L15
PUSH 0
JMP L16

L15:

PUSH 1

L16:

POP AX
CMP AX,0
JE L19

L21:

MOV AX,[BP-2]
MOV DX, AX
MOV AX,30
CMP DX, AX
JL L22
PUSH 0
JMP L23

L22:

PUSH 1

L23:


L17:

POP AX
CMP AX, 0
JNE L18
JMP L19

L18:

PUSH 1
JMP L20

L19:

PUSH 0


L20:

POP AX
CMP AX,0
JE L24
MOV AX,300
MOV [BP-2],AX
JMP L25

L24:

MOV AX,400
MOV [BP-2],AX

L25:


L26:

MOV AX,[BP-2]
MOV DX, AX
MOV AX,40
CMP DX, AX
JG L27
PUSH 0
JMP L28

L27:

PUSH 1

L28:

POP AX
CMP AX,0
JE L31

L33:

MOV AX,[BP-2]
MOV DX, AX
MOV AX,50
CMP DX, AX
JL L34
PUSH 0
JMP L35

L34:

PUSH 1

L35:


L29:

POP AX
CMP AX, 0
JNE L30
JMP L31

L30:

PUSH 1
JMP L32

L31:

PUSH 0


L32:

POP AX
CMP AX,0
JNE L37

L40:

MOV AX,[BP-2]
MOV DX, AX
MOV AX,60
CMP DX, AX
JL L41
PUSH 0
JMP L42

L41:

PUSH 1

L42:

POP AX
CMP AX,0
JE L45

L47:

MOV AX,[BP-2]
MOV DX, AX
MOV AX,70
CMP DX, AX
JG L48
PUSH 0
JMP L49

L48:

PUSH 1

L49:


L43:

POP AX
CMP AX, 0
JNE L44
JMP L45

L44:

PUSH 1
JMP L46

L45:

PUSH 0


L46:


L36:

POP AX
CMP AX, 0
JNE L37
JMP L38

L37:

PUSH 1
JMP L39

L38:

PUSH 0


L39:

POP AX
CMP AX,0
JE L50
MOV AX,500
MOV [BP-2],AX
JMP L51

L50:

MOV AX,600
MOV [BP-2],AX

L51:

MOV AX,[BP-2]
CALL print_output
CALL new_line

L52:

ADD SP,2
POP BP
MOV AH, 01h
INT 21h
MOV AX,4CH
INT 21H
main ENDP









; Function to print a new line
new_line PROC
    PUSH AX
    PUSH DX
    MOV AH, 02H
    MOV DL, CR
    INT 21H
    MOV DL, LF
    INT 21H
    POP DX
    POP AX
    RET
new_line ENDP

; Function to print the number in AX
print_output PROC
    PUSH AX
    PUSH BX
    PUSH CX
    PUSH DX
    PUSH SI
    
    ; Initialize variables
    MOV CX, 0      ; Counter for digits
    MOV BX, 10     ; Divisor
    
    ; Handle case when AX is 0
    CMP AX, 0
    JNE convert
    MOV DL, '0'
    MOV AH, 02H
    INT 21H
    JMP done_print
    
convert:
    ; Convert each digit to ASCII and push to stack
    CMP AX, 0
    JE print_digits
    XOR DX, DX
    DIV BX         ; AX = AX / 10, DX = remainder
    ADD DL, '0'    ; Convert to ASCII
    PUSH DX
    INC CX
    JMP convert
    
print_digits:
    ; Pop and print each digit
    CMP CX, 0
    JE done_print
    POP DX
    MOV AH, 02H
    INT 21H
    DEC CX
    JMP print_digits
    
done_print:
    POP SI
    POP DX
    POP CX
    POP BX
    POP AX
    RET
print_output ENDP

END main
