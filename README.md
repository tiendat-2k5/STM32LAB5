# Lab 5: Cooperative Scheduler for Microcontrollers

## 1. Introduction
This project implements a **Cooperative Scheduler** for embedded systems, specifically designed for the ARM Cortex-M3 (STM32) environment. The scheduler serves as a lightweight operating system that allows multiple tasks to be called periodically or on a one-shot basis without the overhead of a full RTOS.

Compared to the traditional **Super Loop Architecture**, this scheduler provides:
* **Precise Timing:** Executes tasks at specific intervals regardless of other tasks' durations.
* **Reliability:** Decouples task timing (Update) from task execution (Dispatch) to prevent missing timer ticks.
* **Low Resource Usage:** Consumes only about 17 bytes of memory per task.

---

## 2. System Architecture

### The Task Data Structure
The core of the scheduler is the `sTask` structure:
* **pTask:** A function pointer to the task.
* **Delay:** Ticks remaining until the next execution.
* **Period:** Interval between subsequent runs (0 for one-shot tasks).
* **RunMe:** A flag incremented by the scheduler when a task is due.
* **TaskID:** A unique identifier for task management.



### API Functions
1.  `SCH_Init()`: Initializes the task array and hardware timer.
2.  `SCH_Add_Task()`: Adds a task to the queue and returns its ID.
3.  `SCH_Update()`: The ISR function (called every 10ms) that manages task delays.
4.  `SCH_Dispatch_Tasks()`: The main loop function that executes ready tasks.
5.  `SCH_Delete_Task()`: Removes a task from the queue based on its ID.

---

## 3. Lab Requirements

The implementation must fulfill the following requirements:

### Functional Requirements
* **Periodic Execution:** Implement 5 distinct tasks running at intervals of **0.5s, 1.0s, 1.5s, 2.0s, and 2.5s**.
* **Timer Tick:** Configure a regular **10ms** hardware timer tick.
* **Timestamping:** Log task execution with timestamps accurate to 10ms.

### Performance Constraints
* **Update Efficiency:** The `SCH_Update` function (running in the ISR) must **not** use $O(n)$ searches to maintain system stability.
* **Concurrency:** The system must support multiple concurrent timeouts.
* **Ordering:** Callbacks must be delivered in the correct chronological order.

---

## 4. Advanced Features (Optional)
* **Power Management:** MCU enters "Idle Mode" via `SCH_Go_To_Sleep()` to reduce power consumption by ~50% between tasks (not do anything).
* **Watchdog Timer:** Integrated `Watchdog_Refresh` to reset the system if the scheduler hangs (dont have).
* **Error Reporting:** Global error codes (`Error_code_G`) to track task overflows or deletion failures (false alarm).

