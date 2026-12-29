%include "io.inc"
CPU 386

section .data
N       dd 1000000
X       dd 10
counter dd 0

section .text
global CMAIN
CMAIN:
    mov ebp, esp; for correct debugging
    mov eax,0  ; eax contient la somme des carés du nombre
    mov ecx,[N]  ; ecx contient la valeur N
    mov edx ,0  ; edx contient la valeur apres la virgule de la division par 10
    mov ebx, 0  ; ebx contient le carré de edx
    
    

    
first:  
   mov eax,ecx ; move ecx dans eax
   jmp divise ; jump au label divise

      
a:  
    cmp ecx,0 
    je end ; verifie si N vaut 0
    mov eax, 0
    jmp first 
   
   
   
b:
    cmp ecx,0
    je end
    loop a


cond1: 
   mov ebx,0
   cmp eax,4
   je increment ; verifie si eax vaut 4
   cmp eax,1
   je b
   jmp cond2
 
cond2:
   cmp eax,16
   je increment ; verifie si eax vaut 16
   jmp cond3
   
 
cond3:
   cmp eax,37
   je increment ; verifie si eax vaut 37
   jmp cond4


cond4:
   cmp eax,58
   je increment ; verifie si eax vaut 58
   jmp cond5
   
cond5:
   cmp eax,89
   je increment ; verifie si eax vaut 89
   jmp cond6
   
cond6:
   cmp eax,145
   je increment ; verifie si eax vaut 145
   jmp cond7
   
cond7:
   cmp edx,20
   je increment ; verifie si eax vaut 20
   jmp cond8
   
cond8:
   cmp eax,42
   je increment ; verifie si eax vaut 42
   jmp divise
    
   
increment:
   inc dword[counter] ; increment counter de +1
   loop a
   
divise:
    mov edx,0
    div dword[X] ; divise eax par 10
    imul dx,dx
    add ebx,edx ; addition edx dans ebx
    cmp eax,0 
    jg divise ; verifie si eax, qui est le nombre avant la virgule, egal a 0
    mov eax,ebx 
    mov edx,0
    mov ebx,0
    jmp cond1
   

   
   
end:   
    PRINT_DEC 4,[counter]                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                             
    xor eax, eax
    ret