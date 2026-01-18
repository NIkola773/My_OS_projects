This is an os scheduler  simulator (ROUND ROBIN ALG) with a context switch, it functions as shown below
it has a lot of comments in the code so i will just provide  a -
visual representation of how it works

///repeat///
   ^
scheduler_tick() //runs the tasks (current_task)
   ^
current_task
   ^
scheduler_pick_next() //picks the next task for running
   ^
runqueue
   ^
scheduler_add() //add tasks into a queue for later runnng 
   ^
tasks[] //create an array of tasks

///

 As for the context switch:

   TASK1: [setjmp(ctx1) -> 0] -> enters if -> calls longjmp(ctx2,1)
   TASK2: setjmp(ctx2) -> returns back to  1 -> continues the code

   

   

   

   

   
