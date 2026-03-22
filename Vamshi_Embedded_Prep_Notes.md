# Embedded Firmware Engineer — Interview Prep & Career Roadmap
### Musini Vamshi Kumar | Started: March 2026

---

## 📍 Current Position (Honest Assessment)

- **Experience:** 3 years 2 months at iLenSys Technologies
- **Actual hands-on:** Arduino IDE, PyQt5 desktop apps, Python tooling, some hardware debugging
- **Resume says:** STM32, FreeRTOS, SPI/I2C — need to back this up with real depth
- **Current CTC:** 5 LPA | **Target:** 12–18 LPA (18+ long term)
- **Biggest asset:** IEC 62304 exposure at ThermoFisher Scientific — rare at 3 years
- **Job situation:** Employed at iLenSys, actively switching

---

## 🎯 Career Path Decision

**Chosen path: Embedded Firmware + Python tooling (Full-product engineer)**
- Don't abandon Python/PyQt — it's a differentiator
- Strengthen bare-metal C and RTOS depth
- Target niche: Medical device firmware (IEC 62304 is rare and valuable)

---

## 🗓️ 3-Month Dual Track Plan

### Track A — Get Shortlisted (Resume + Applications)
### Track B — Pass Technical Rounds (Skills + Code)

---

### Month 1 — Fix the Filter

**Track A:**
- [x] Rewrite resume bullets with numbers and outcomes
- [x] Update LinkedIn headline and experience section
- [x] Update Naukri profile and resume
- [ ] Apply to 3–5 targeted roles per day
- [ ] Set up job alerts on Naukri (STM32, embedded Linux, IEC 62304)

**Track B:**
- [ ] Embedded C fundamentals (volatile, const, static)
- [ ] Bit manipulation (set/clear/toggle/check)
- [ ] Memory layout (stack, heap, BSS, data segment)
- [ ] Write circular buffer from scratch

---

### Month 2 — Apply Smarter + Go Deeper

**Track A:**
- [ ] Target medical device companies (IEC 62304 angle)
- [ ] Target industrial IoT and refrigeration companies
- [ ] Tailor resume keywords per JD (20 min per application)
- [ ] GitHub repo with at least 1 clean project

**Track B:**
- [ ] SPI/I2C/UART — explain from register level
- [ ] FreeRTOS — mutex vs semaphore, task priorities, ISR design
- [ ] Debug scenario practice: "sensor not responding on SPI"
- [ ] Practice answering out loud — record yourself

---

### Month 3 — Project + Interview Sprint

**Track A:**
- [ ] One strong GitHub project (FreeRTOS scheduler in pure C)
- [ ] Write README that explains what + why + how
- [ ] Update portfolio site with new project

**Track B:**
- [ ] 3 mock interviews per week (record yourself)
- [ ] Boot sequence: what happens when STM32 starts
- [ ] DMA: what it is, when and why to use it
- [ ] Endianness: detect it programmatically in C
- [ ] "Tell me about Novasync" — practice 5-min pitch

---

## 🛠️ Setup Completed ✓

| Tool | Status |
|---|---|
| VS Code + C/C++ extensions | ✅ Done |
| GCC 15.2.0 (MinGW-w64) | ✅ Done |
| Git 2.53.0 | ✅ Done |
| GitHub repo: `embedded-practice` | ✅ Done |
| First C file compiled and pushed | ✅ Done |
| Resume rebuilt (strong base) | ✅ Done |
| LinkedIn updated | ✅ Done |
| Naukri profile updated | ✅ Done |

---

## 📁 GitHub Repo Structure

```
embedded-practice/
├── c-fundamentals/
│   ├── bit_manipulation.c      ✅ Done
│   ├── circular_buffer.c       ⬜ Next
│   ├── state_machine.c         ⬜ Todo
│   └── memory_layout.c         ⬜ Todo
├── rtos-concepts/
│   └── notes.md                ⬜ Todo
├── protocols/
│   └── notes.md                ⬜ Todo
└── README.md
```

**Repo URL:** github.com/vamshikumar819/embedded-practice

---

## 💻 Daily Workflow Commands

```bash
# Navigate to your repo
cd c:\embedded-practice

# After writing/editing any file — push to GitHub
git add .
git commit -m "your message here"
git push

# Compile and run a C file
cd c-fundamentals
gcc bit_manipulation.c -o bit_manipulation.exe
bit_manipulation.exe
```

---

## 📚 Topic 1: Bit Manipulation ✅

**File:** `c-fundamentals/bit_manipulation.c`

### The Four Operations

```c
// Set bit N
*reg |= (1U << n);

// Clear bit N
*reg &= ~(1U << n);

// Toggle bit N
*reg ^= (1U << n);

// Check bit N (returns 1 or 0)
return (*reg >> n) & 1U;
```

### Why volatile?
- Tells compiler: "something outside your control can change this variable"
- Without it: compiler optimises away repeated reads of hardware registers
- Always use `volatile` for memory-mapped hardware registers

### Interview questions on this topic:
- "Write a function to set bit 5 of a register"
- "How do you check if a number is even or odd using bitwise?"
- "What is the difference between `1 << n` and `1U << n`?"

---

## 📚 Topic 2: volatile, const, static in C ⬜ (Next)

### volatile
- Tells compiler not to optimise reads/writes to this variable
- Use for: hardware registers, ISR-shared variables, memory-mapped I/O
```c
volatile uint32_t *GPIO_REG = (volatile uint32_t *)0x40020000;
```

### const
Three different uses:
```c
const int x = 5;         // value cannot change
int * const p = &x;      // pointer cannot change (address fixed)
const int * p = &x;      // value pointed to cannot change
```

### static
Two completely different meanings:
```c
// Inside a function — persists across calls
void count() {
    static int x = 0;  // initialised only once
    x++;
}

// At file scope — hidden from other files (private to this file)
static int helper_var = 0;
```

---

## 📚 Topic 3: Memory Layout ⬜ (Todo)

```
High address  ┌─────────────┐
              │    Stack    │  ← local variables, function calls (grows down)
              │      ↓      │
              │             │
              │      ↑      │
              │    Heap     │  ← malloc/free (grows up)
              ├─────────────┤
              │     BSS     │  ← uninitialised global/static variables
              ├─────────────┤
              │    Data     │  ← initialised global/static variables
              ├─────────────┤
Low address   │    Text     │  ← your code (read only)
              └─────────────┘
```

### Interview questions:
- "Where does a global variable live?" → Data or BSS segment
- "Where does a local variable live?" → Stack
- "Where does malloc live?" → Heap
- "Where does a static local variable live?" → BSS or Data (not stack!)

---

## 📚 Topic 4: Circular Buffer ⬜ (Next to code)

A fixed-size buffer that wraps around. Used everywhere in embedded — UART receive buffers, sensor data queues, log buffers.

### Interface to implement:
```c
void  cb_init(CircularBuffer *cb, uint8_t *buf, uint32_t size);
int   cb_push(CircularBuffer *cb, uint8_t data);   // returns -1 if full
int   cb_pop(CircularBuffer *cb, uint8_t *data);   // returns -1 if empty
int   cb_is_full(CircularBuffer *cb);
int   cb_is_empty(CircularBuffer *cb);
```

---

## 📚 Topic 5: FreeRTOS Concepts ⬜ (Todo)

### Key concepts to know:
- **Task:** independent thread of execution with its own stack
- **Queue:** safe data passing between tasks
- **Mutex:** mutual exclusion — only one task at a time (has priority inheritance)
- **Binary semaphore:** signalling between tasks/ISR (no priority inheritance)
- **Watchdog task:** monitors system health, resets if something hangs

### Classic interview question:
*"Two tasks write to the same variable without protection — what happens?"*
→ Race condition. Data corruption. Use a mutex.

---

## 📚 Topic 6: Communication Protocols ⬜ (Todo)

### SPI
- 4 wires: MOSI, MISO, SCLK, CS
- Master controls clock always
- Full duplex, fast
- CS goes LOW to select slave

### I2C
- 2 wires: SDA, SCL
- Master controls clock
- Half duplex
- 7-bit address to select slave (up to 127 devices on same bus)
- Has ACK/NACK mechanism

### UART
- 2 wires: TX, RX
- No clock — both sides agree on baud rate
- Asynchronous
- Point to point only

### Debug scenario: "Sensor not responding on I2C"
1. Check power supply to sensor
2. Check pull-up resistors on SDA/SCL
3. Capture with logic analyser — is master sending correct address?
4. Check for ACK — is slave acknowledging?
5. Check datasheet — correct address? correct register?

---

## 🏢 Companies to Target

### Medical Device (strongest angle — IEC 62304)
- Siemens Healthineers India
- Becton Dickinson
- GE Healthcare India
- Philips India
- Honeywell India

### Industrial IoT / Refrigeration (your domain)
- Emerson India
- Danfoss India
- Johnson Controls
- Carrier India

### Embedded Product Companies Hyderabad
- L&T Technology Services
- Tata Elxsi
- Cyient
- KPIT Technologies
- Bosch India

---

## 📝 Applications Log

| Date | Company | Role | Expected CTC | Notice Period | Status |
|---|---|---|---|---|---|
| 18 Mar 2026 | Vconnectech Systems | Embedded Firmware Engineer | 12 LPA | 60 days | Applied ✓ |

---

## 🎤 Interview Prep — Questions to Practice

### Embedded C
- [ ] What is volatile and when do you use it?
- [ ] Difference between const int *p and int * const p
- [ ] What is a static variable inside a function?
- [ ] Where does a global variable live in memory?
- [ ] What happens if two tasks access the same variable without a mutex?

### Protocols
- [ ] Explain SPI communication step by step
- [ ] What is I2C clock stretching?
- [ ] How does UART work without a clock?
- [ ] "Sensor not responding on SPI — debug it"

### RTOS
- [ ] Mutex vs binary semaphore — when to use which?
- [ ] What is priority inversion?
- [ ] How does FreeRTOS task scheduling work?
- [ ] What is a watchdog timer?

### Coding (write on paper/whiteboard)
- [ ] Set/clear/toggle/check a bit — done ✅
- [ ] Implement circular buffer
- [ ] Implement a state machine (door lock example)
- [ ] Reverse bits of a uint32_t
- [ ] Check if a number is power of 2

---

## 🛒 Hardware to Buy (Month 2)

| Item | Where | Cost |
|---|---|---|
| STM32F103C8T6 Blue Pill | Robu.in | ₹350 |
| ST-Link V2 programmer | Robu.in | ₹400 |
| MPU6050 (I2C sensor) | Robu.in | ₹150 |
| DHT22 (temp/humidity) | Robu.in | ₹200 |
| Logic Analyser 8ch | Amazon India | ₹500 |
| Breadboard + jumper wires | Robu.in | ₹200 |
| **Total** | | **~₹1800** |

**Don't buy yet — wait until Month 2 after finishing pure-C fundamentals.**

---

## 📖 Resources

### Courses
- [ ] Fastbit Embedded Brain Academy — "Embedded Systems Programming on ARM Cortex-M" (Udemy, buy on sale ₹499)

### Books
- [ ] *Making Embedded Systems* — Elecia White (PDF)
- [ ] *The C Programming Language* — Kernighan & Ritchie (reference)

### Websites
- freertos.org/Documentation
- onlinegdb.com (quick C compiler)
- godbolt.org (see compiler output)
- robu.in (hardware)

### YouTube
- Fastbit Embedded Brain Academy
- Mitch Davis (bare-metal STM32)
- Low Level Learning (C and systems)

---

*Last updated: March 2026 | This is a living document — update it as you progress*
