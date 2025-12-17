# ThreadForce Bakery — Concurrent Resource Simulation

## Overview

ThreadForce Bakery is a multithreaded C simulation of an office bakery where
multiple **customers** and **chefs** compete for limited shared resources.
The program models real-world constraints using **POSIX threads, mutexes,
and semaphores**, ensuring correct synchronization without deadlocks or race
conditions.

This project was **designed and implemented entirely by me** as part of the  
**CS3 – Operating Systems & Networks (Monsoon 2025)** coursework at IIIT Hyderabad.
This repository contains a cleaned, standalone public version.

**Authorship:** All design decisions, synchronization logic, and implementation
were written by me. No external code or templates were used.

---

## System Model

**Resources**

- Shop capacity: 25 customers
- Sofa capacity: 4 customers
- Chefs: 4 (each can bake or accept payment)
- Ovens: 4
- Cash register: 1 (mutual exclusion)

**Customer flow**

```
enter → sit → request cake → pay → leave
```

**Chef flow**

```
bake cake → accept payment (priority)
```

**Timing rules**

- Customer actions: 1 second
- Chef actions (bake / payment): 2 seconds
- Actions are atomic (non-interruptible)

---

## Synchronization Guarantees

- ≤ 25 customers inside at any time
- ≤ 4 customers seated on sofa
- ≤ 4 cakes baked concurrently
- Only **one payment** processed at a time
- Oldest waiting customer is served first
- Chefs always prioritize accepting payment over baking
- No deadlocks, starvation, or race conditions

---

## File Structure

```
.
├── Makefile
├── README.md
├── bakery.h
├── main.c
├── customer.c
├── chef.c
└── utils.c
```

---

## Build & Run

### Compile

```bash
make clean && make
```

### Run (stdin input)

```bash
./bakery
```

**Example input:**

```
21 Customer 1245
22 Customer 2356
23 Customer 3157
<EOF>
```

**Output**

The program prints timestamped actions in the required format:

```
<time> <Customer/Chef> <id> <action>
```

Exact timestamps and chef IDs may vary due to thread scheduling,
but all constraints and ordering rules are preserved.

---

## Notes

- Designed as a pure synchronization exercise
- No busy waiting
- Uses mutexes + semaphores correctly
- Deterministic logic with nondeterministic scheduling

---

**ThreadForce Bakery — where one wrong lock can deadlock the office.**
