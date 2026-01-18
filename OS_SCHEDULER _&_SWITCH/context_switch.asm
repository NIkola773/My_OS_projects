#this makes it posible to call the context_switch function from the c file
.global context_switch

context_switch:
   pusha    #This saves the registers

   mov 36(%esp), %eax    # eax = &old->ctx
   mov %esp, (%eax) #save old esp

   mov  40(%esp), %eax     # eax = &new->ctx
   mov  (%eax), %esp       # load new ESP

   popa                    # restore registers
   ret