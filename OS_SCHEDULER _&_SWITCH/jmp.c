#include <stdio.h>
#include <setjmp.h>
//Context switch saves the current state of the process and CPU and loads the new process for executing
//TASK1: [setjmp(ctx1) -> 0] -> enters if -> calles longjmp(ctx2,1)
//TASK2: setjmp(ctx2) -> returns back to  1 -> continues the code
//it switches the focus from task1 to task2 adn repeats
jmp_buf ctx1, ctx2;
void task1(void);
void task2(void);
void task1() {
     printf("Task 1 start\n");
     //when the setjmp finishes saving the state it returns 0 and enters the if statement
    if (setjmp(ctx1) == 0) {
       
        // longjmp  returns execution to the point where the setjmp(ctx2)  was called (in task2)
        // and restores the CPU state and stack pointer so the program 
        // continues as if setjmp has returned with a value of 1
        longjmp(ctx2,1);
    }
     printf("Task 1 resumed\n");
}
void task2() {
     printf("Task 2 start\n");
     //saves the state of ctx2
    if (setjmp(ctx2) == 0) {
        //returns back to ctx1
        longjmp(ctx1,1);
    }
     printf("Task 2 resumed\n");
}