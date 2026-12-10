*This project was created as part of the 42 curriculum by tmontezu.*

## Description

Codexion is a project inspired by the classic *Dining Philosophers Problem*.

The goal is to simulate multiple coders (threads) that need to share limited resources (dongles) to perform their tasks.

The project focuses on managing threads and synchronizing access to shared resources while avoiding concurrency problems such as deadlocks, starvation and race conditions.

It also implements FIFO and EDF scheduling algorithms to organize access to dongles, as well as a cooldown system and burnout detection.

Through this project, we learn how to work with threads, mutexes and condition variables in a concurrent program.

## Instructions

### Compilation

To compile the project, run:

```bash
make
```

This will generate the `codexion` executable.

### Execution

Run the program using the following syntax:

```bash
./codexion number_of_coders time_to_burnout time_to_compile time_to_debug time_to_refactor number_of_compiles_required dongle_cooldown scheduler
```

### Arguments

| Argument | Description |
|---|---|
| `number_of_coders` | Number of coders (threads). |
| `time_to_burnout` | Maximum time allowed without compiling (in milliseconds). |
| `time_to_compile` | Time needed to compile (in milliseconds). |
| `time_to_debug` | Time needed to debug (in milliseconds). |
| `time_to_refactor` | Time needed to refactor (in milliseconds). |
| `number_of_compiles_required` | Number of successful compilations required for each coder. |
| `dongle_cooldown` | Time a dongle must wait before becoming available again (in milliseconds). |
| `scheduler` | Scheduling algorithm: `fifo` or `edf`. |

### Example

```bash
./codexion 5 2000 200 200 200 10 0 fifo
```

This example starts a simulation with 5 coders, a burnout limit of 2000 ms, 200 ms for each activity, 10 required compilations, no dongle cooldown and FIFO scheduling.

### Cleaning

To remove the generated object files and executable, run:

```bash
make clean
make fclean
```

## Blocking cases handled

The Codexion project handles several concurrency-related problems:

- **Deadlock prevention:** The program coordinates access to dongles to prevent coders from getting stuck waiting indefinitely for resources.
- **Starvation prevention:** The scheduling system uses FIFO or EDF to determine which waiting coder gets priority. This helps organize access to shared dongles.
- **Cooldown handling:** After a dongle is released, it must wait for the configured cooldown period before becoming available again.
- **Precise burnout detection:** The monitor checks whether a coder has exceeded its allowed time without compiling.
- **Log serialization:** Logging is synchronized to prevent messages from different threads from being mixed together.

## Thread synchronization mechanisms

The project uses POSIX thread synchronization primitives to coordinate concurrent execution and protect shared resources.

- **pthread_mutex_t:** Mutexes protect shared data and ensure that only one thread at a time can access critical sections. They are used to protect dongle access, logging operations and shared coder state.
- **pthread_cond_t:** Condition variables allow threads to wait until a resource becomes available. When a dongle is released or the simulation needs to stop, waiting threads can be notified.
- **Custom event implementation:** The project uses its own request scheduling logic to coordinate access to dongles according to FIFO or EDF priorities.

**Race condition prevention:**

Mutexes protect shared variables and resources from simultaneous unsynchronized access. For example, the dongle mutex protects its request queue and availability state, while the logging mutex prevents multiple threads from writing to the output simultaneously.

**Thread-safe communication:**

The monitor observes the coders' shared state using synchronization mechanisms. When the simulation stops, waiting threads are notified so they can finish safely.

## Resources

AI used for README translation, testing, and documentation  
- https://youtu.be/VSkvwzqo-Pk?si=qWgKKyFVkJxMWy95
- https://youtu.be/oq29KUy29iQ?si=lV59wGXS9YSYftjp
- https://youtu.be/jHRUxUMT4dc?si=FrB3pwyHcKno3rj8