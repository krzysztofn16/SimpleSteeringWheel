#ifndef TASKS_H
#define TASKS_H

void check_buttons(void);
void send_can_task(void);
void read_button_task(void);

#define task1 check_buttons
#define task2 send_can_task
#define task3 read_button_task

#endif // TASKS_H