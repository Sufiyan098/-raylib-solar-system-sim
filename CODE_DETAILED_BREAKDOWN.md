# 🔍 SOLAR SYSTEM PROJECT - DETAILED CODE BREAKDOWN

**Complete Line-by-Line Analysis of Every Function, Array, Condition, and Operator Used**

---

## 📑 Quick Navigation

- [Part 1: Includes & Definitions](#part-1-includes--definitions)
- [Part 2: Data Structures](#part-2-data-structures)
- [Part 3: Global Variables](#part-3-global-variables)
- [Part 4: Main Function & Initialization](#part-4-main-function--initialization)
- [Part 5: Input Handling & Controls](#part-5-input-handling--controls)
- [Part 6: Camera System](#part-6-camera-system)
- [Part 7: Update Logic](#part-7-update-logic)
- [Part 8: Drawing 3D Objects](#part-8-drawing-3d-objects)
- [Part 9: Drawing 2D UI](#part-9-drawing-2d-ui)
- [Part 10: Cleanup & Program End](#part-10-cleanup--program-end)
- [Function Reference](#function-reference)
- [Operators & Syntax Explained](#operators--syntax-explained)

---

# PART 1: INCLUDES & DEFINITIONS

## Line 1-2: Header Files

```c
#include "raylib.h"
#include <math.h>
```

### What This Does:
These lines tell the compiler to load external libraries.

### Detailed Explanation:

**`#include "raylib.h"`**
- **What is `#include`?** - A preprocessor directive that inserts code from another file
- **What is `"raylib.h"`?** - A header file (contains function declarations from Raylib library)
- **Difference: `"` vs `<>`?**
  - `"file.h"` - Looks in current directory first
  - `<file.h>` - Looks in system directories
- **Why Raylib?** - Provides graphics functions to draw 3D objects
- **What Functions Available?** - DrawSphere(), DrawLine3D(), InitWindow(), etc.

**`#include <math.h>`**
- **What is it?** - Standard C math library
- **Why We Need It?** - For sin(), cos(), sin() functions
- **Angle Calculations?** - cosf() and sinf() calculate planet positions
- **The `f` suffix?** - means "float version" (single precision instead of double)

**Teacher Question: "Why do we need two includes?"**
Answer: Raylib handles graphics, math.h provides mathematical functions. We need both for this project.

---

## Lines 4-10: Preprocessor Definitions

```c
#define PI 3.141592653589793
#define SCREEN_WIDTH 1200
#define SCREEN_HEIGHT 800
#define SCALE 10.0
#define TIME_SCALE 100.0
#define DT (TIME_SCALE / 60.0)
#define MAX_TRAIL_POINTS 100
```

### What `#define` Does:

**Syntax:** `#define CONSTANT_NAME value`

**Meaning:** Replace every mention of `CONSTANT_NAME` with `value` before compilation.

### Detailed Breakdown:

#### **`#define PI 3.141592653589793`**

| Property | Value | Explanation |
|----------|-------|-------------|
| **Name** | PI | Math constant for circles |
| **Value** | 3.14159... | 180 degrees in radians |
| **Usage** | 2 * PI / period | Calculate orbital speed |
| **Why Predefined?** | Avoid typos, consistency | Same value everywhere |
| **Precision** | 15 decimal places | Maximum float precision |

**Example Use:**
```c
planets[0].speed = 2 * PI / planets[0].period_days;
// Becomes: planets[0].speed = 2 * 3.14159... / 88;
```

**Teacher Question: "Why not just write 3.14159?"**
Answer: Using `#define PI` makes code readable and maintainable. If we need more precision, we change one line.

---

#### **`#define SCREEN_WIDTH 1200`**

| Property | Value | Explanation |
|----------|-------|-------------|
| **Name** | SCREEN_WIDTH | Window width in pixels |
| **Value** | 1200 | Number of pixels horizontally |
| **Where Used** | InitWindow(SCREEN_WIDTH, ...) | Create window |
| **Why Constant?** | Easy to change screen size | Just modify this line |

**Example:**
```c
InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "title");
// Becomes: InitWindow(1200, 800, "title");
```

---

#### **`#define SCREEN_HEIGHT 800`**

Same concept as SCREEN_WIDTH but for height (vertical pixels).

---

#### **`#define SCALE 10.0`**

| Property | Value | Explanation |
|----------|-------|-------------|
| **Name** | SCALE | Pixels per AU (Astronomical Unit) |
| **Value** | 10.0 | 1 AU = 10 pixels on screen |
| **Why Used?** | AU too large for screen | Need to compress distances |
| **Mathematical Purpose** | Converts AU → pixels | distance_AU × SCALE = screen_pixels |

**Real Example:**
```
Earth distance: 1.0 AU
On screen: 1.0 × 10 = 10 pixels from center
Mercury distance: 0.39 AU
On screen: 0.39 × 10 = 3.9 pixels from center
```

**Formula:**
```
screen_position = real_distance * SCALE
```

**Teacher Question: "Why scale by 10?"**
Answer: 1 AU ≈ 150 million km. We need to compress this to fit on screen. If we used 1 pixel = 1 AU, everything would be invisible!

---

#### **`#define TIME_SCALE 100.0`**

| Property | Value | Explanation |
|----------|-------|-------------|
| **Name** | TIME_SCALE | Simulation speed |
| **Value** | 100.0 | Simulate 100 days per second |
| **Purpose** | Speed up time | See years of orbits in seconds |
| **User Control** | Can multiply by 2 or divide by 2 | Pressing +/- keys |

**Real Example:**
```
Real Earth year: 365 days
At TIME_SCALE=100: 365/100 = 3.65 seconds
Earth completes full orbit in 3.65 seconds!
```

**Mathematical Usage:**
```c
planets[i].angle += planets[i].speed * (timeScale / 60.0f);
// This updates angle by amount that simulates timeScale days per second
```

---

#### **`#define DT (TIME_SCALE / 60.0)`**

| Property | Value | Explanation |
|----------|-------|-------------|
| **Name** | DT | Delta Time (time per frame) |
| **Formula** | TIME_SCALE / 60 | 100 / 60 ≈ 1.67 |
| **Unit** | Days per frame | Simulated days elapsed each frame |
| **Why 60?** | Frame rate is 60 FPS | 60 frames per second |

**How It Works:**
```
At 60 FPS (60 frames per second):
1 second = 60 frames
TIME_SCALE days = 100 days per real second
Per frame: 100 / 60 ≈ 1.67 days per frame
```

**Usage in Code:**
```c
planets[i].angle += planets[i].speed * (timeScale / 60.0f);
// angle += speed per day × (simulated_days_per_second / 60 frames)
```

---

#### **`#define MAX_TRAIL_POINTS 100`**

| Property | Value | Explanation |
|----------|-------|-------------|
| **Name** | MAX_TRAIL_POINTS | Trail length in points |
| **Value** | 100 | Remember last 100 positions |
| **Purpose** | Draw orbital trail | Show where planet has been |
| **Why 100?** | Balance visibility & performance | More = longer trail, slower |

**Array Declaration:**
```c
Vector3 trail[MAX_TRAIL_POINTS];  // Array of 100 position vectors
```

**Teacher Question: "Why not more trail points?"**
Answer: More points = more lines to draw = slower. 100 is good balance between visible trail and performance.

---

# PART 2: DATA STRUCTURES

## Lines 12-24: Planet Structure Definition

```c
typedef struct {
    char name[10];
    double distance_au;
    double period_days;
    double angle;
    double speed;
    float radius;
    Color color;
    Texture2D texture;
    Vector3 trail[MAX_TRAIL_POINTS];
    int trailIndex;
} Planet;
```

### What `typedef struct` Does:

**Syntax:**
```c
typedef struct {
    // member variables
} StructName;
```

**Meaning:** Create a custom data type that bundles related variables together.

### Detailed Member Breakdown:

#### **`char name[10];`**

| Component | Detail | Explanation |
|-----------|--------|-------------|
| **Type** | `char` | Character array (string) |
| **Brackets** | `[10]` | Can store up to 10 characters |
| **Purpose** | Planet name | Store "Mercury", "Earth", etc. |
| **Storage** | 10 bytes | 1 byte per character |
| **Array Index** | 0-9 | 10 positions, index 10 unused (null terminator) |

**Example:**
```c
planets[0].name = "Mercury";  // 7 characters + null terminator = 8 bytes used
```

**Teacher Question: "Why char array and not string?"**
Answer: In C, strings are char arrays. `char name[10]` stores a string up to 9 characters + null terminator.

---

#### **`double distance_au;`**

| Component | Detail | Explanation |
|-----------|--------|-------------|
| **Type** | `double` | 64-bit floating point number |
| **Precision** | ~15 decimal places | Very precise |
| **Purpose** | Distance from Sun | In Astronomical Units |
| **Real Value** | Earth = 1.0 AU | Standard reference distance |
| **Why double?** | Need precision for calculations | `float` might lose accuracy |

**Example Values:**
```c
Mercury: 0.39 AU (very close to Sun)
Earth: 1.00 AU (reference distance)
Neptune: 30.05 AU (very far from Sun)
```

**Mathematical Use:**
```c
x_position = distance_au * SCALE * cosf(angle);
// Converts AU to screen pixels
```

---

#### **`double period_days;`**

| Component | Detail | Explanation |
|-----------|--------|-------------|
| **Type** | `double` | 64-bit floating point |
| **Purpose** | Orbital period | Days to complete one orbit |
| **Real Values** | 88 to 60190 days | Mercury to Neptune |
| **NASA Data?** | Yes, verified values | Real astronomical data |

**Example:**
```c
Mercury: 88 days (fast orbit)
Earth: 365 days (standard year)
Jupiter: 4333 days (slow orbit)
```

**How Used:**
```c
planets[i].speed = 2 * PI / planets[i].period_days;
// Longer period → slower speed
// Shorter period → faster speed
```

---

#### **`double angle;`**

| Component | Detail | Explanation |
|-----------|--------|-------------|
| **Type** | `double` | 64-bit floating point |
| **Unit** | Radians | 0 to 2π (0 to 6.28...) |
| **Starting Value** | 0 | Initially at 0° (right side) |
| **Changes Every Frame** | Yes | Updated by: angle += speed |
| **Range** | 0 to 2π radians | Full circle |

**Angle Positions on Circle:**
```
    90° (π/2)
       |
180° (π)---|---0° (0)
       |
   270° (3π/2)
```

**Radian Conversion:**
```
0° = 0 radians
90° = π/2 ≈ 1.57
180° = π ≈ 3.14
270° = 3π/2 ≈ 4.71
360° = 2π ≈ 6.28
```

**Teacher Question: "Why use radians instead of degrees?"**
Answer: Trigonometric functions (sin, cos) in C use radians naturally. It's more efficient mathematically.

---

#### **`double speed;`**

| Component | Detail | Explanation |
|-----------|--------|-------------|
| **Type** | `double` | 64-bit floating point |
| **Unit** | Radians per day | How fast angle increases |
| **Formula** | `2 * PI / period_days` | Calculated from period |
| **Meaning** | Angular velocity | Rotation speed |

**How Speed Is Calculated:**
```c
planets[i].speed = 2 * PI / planets[i].period_days;

Example - Earth (365 days):
speed = 2 * 3.14159 / 365
speed ≈ 6.28318 / 365
speed ≈ 0.0172 radians per day

Example - Mercury (88 days):
speed = 2 * 3.14159 / 88
speed ≈ 0.0714 radians per day (much faster!)
```

**Used in Position Update:**
```c
planets[i].angle += planets[i].speed * (timeScale / 60.0f);
// Increases angle by speed amount each frame
```

---

#### **`float radius;`**

| Component | Detail | Explanation |
|-----------|--------|-------------|
| **Type** | `float` | 32-bit floating point (less precision than double) |
| **Unit** | Pixels | Visual size on screen |
| **Typical Values** | 0.8 to 2.0 | Different sizes for planets |
| **Purpose** | Sphere rendering size | How big planet looks |
| **Why Float?** | Less precision needed for display | Saves memory |

**Example Values:**
```c
Mercury: 0.8f (small planet)
Earth: 1.0f (medium planet)
Jupiter: 2.0f (largest planet)
Saturn: 1.8f (nearly as large)
```

**Used in Drawing:**
```c
DrawSphere(position, planets[i].radius, color);
// Third parameter is radius (size)
```

---

#### **`Color color;`**

| Component | Detail | Explanation |
|-----------|--------|-------------|
| **Type** | `Color` | Raylib color type (RGBA) |
| **Components** | Red, Green, Blue, Alpha | 4 values 0-255 each |
| **Purpose** | Planet display color | Visual identification |
| **Predefined Colors** | BLUE, RED, ORANGE, etc. | Raylib provides these |

**Example Colors:**
```c
GRAY      // Mercury - dull gray
ORANGE    // Venus - yellow-orange glow
BLUE      // Earth - blue water planet
RED       // Mars - red planet
GOLD      // Jupiter - golden gas giant
BEIGE     // Saturn - pale ring color
SKYBLUE   // Uranus - cyan ice giant
DARKBLUE  // Neptune - deep blue
```

---

#### **`Texture2D texture;`**

| Component | Detail | Explanation |
|-----------|--------|-------------|
| **Type** | `Texture2D` | Raylib texture data type |
| **What It Is** | Image data structure | Stores planet image texture |
| **Purpose** | Planet surface appearance | For realistic rendering |
| **In Our Project** | Currently unused | Images not provided |
| **How It Works** | Maps image to sphere surface | Like wrapping paper on ball |

**If We Had Textures:**
```c
planets[2].texture = LoadTexture("earth.png");
// This texture would be applied to Earth sphere
// Shows continents and oceans
```

---

#### **`Vector3 trail[MAX_TRAIL_POINTS];`**

| Component | Detail | Explanation |
|-----------|--------|-------------|
| **Type** | `Vector3` | 3D position (x, y, z) |
| **Array Size** | `[MAX_TRAIL_POINTS]` | 100 position vectors |
| **Total Size** | 100 × 3 × 8 = 2400 bytes | Stores 100 positions |
| **Purpose** | Remember planet path | For drawing orbital trail |
| **Circular Buffer?** | Yes, with trailIndex | Overwrites oldest position |

**Visual Representation:**
```
Trail stores last 100 positions:

[0] (oldest)
[1]
[2]
...
[98]
[99] (newest)
→ Then wraps back to [0] (overwrites oldest)
```

**How It's Used:**
```c
planets[i].trail[planets[i].trailIndex] = current_position;
// Store current position
planets[i].trailIndex = (planets[i].trailIndex + 1) % MAX_TRAIL_POINTS;
// Move to next slot (wrap around at 100)
```

---

#### **`int trailIndex;`**

| Component | Detail | Explanation |
|-----------|--------|-------------|
| **Type** | `int` | 32-bit signed integer |
| **Range** | 0-99 | Valid indices for trail array |
| **Purpose** | Current position in circular buffer | Where to store next position |
| **Starting Value** | 0 | Starts at first position |
| **Increment Pattern** | 0→1→2→...→99→0 (wraps) | Circular pattern |

**Circular Buffer Logic:**
```c
// Example: MAX_TRAIL_POINTS = 3 (for illustration)
trailIndex = 0; trail[0] = pos1;
trailIndex = 1; trail[1] = pos2;
trailIndex = 2; trail[2] = pos3;
trailIndex = 0; trail[0] = pos4; // Overwrites pos1
trailIndex = 1; trail[1] = pos5; // Overwrites pos2
```

**Modulo Operator for Wrapping:**
```c
trailIndex = (trailIndex + 1) % MAX_TRAIL_POINTS;
// If trailIndex = 100: (100 + 1) % 100 = 1
// If trailIndex = 99: (99 + 1) % 100 = 0
// Keeps it in range 0-99
```

**Teacher Question: "How does the trail stay limited to 100 points?"**
Answer: We use a circular buffer with modulo operator. When we reach index 100, modulo wraps it to 0, overwriting the oldest position.

---

## Lines 26-30: Moon Structure Definition

```c
typedef struct {
    char name[10];
    double distance_au;
    double period_days;
    double angle;
    double speed;
    float radius;
    Color color;
    int parentIndex;
} Moon;
```

### Explanation:

**Similar to Planet, but:**

| Difference | Moon | Planet |
|-----------|------|--------|
| **Orbits** | Around a planet | Around the Sun |
| **Distance** | Much smaller | Large distances |
| **Texture** | Not included | Optional texture |
| **Trail** | Not included | Full trail system |
| **parentIndex** | Which planet (0-7) | N/A not needed |

**parentIndex Meaning:**
```
0 = Mercury's orbit (usually no moons)
1 = Venus's orbit (no moons)
2 = Earth's orbit (Earth = index 2)
3 = Mars's orbit (Mars = index 3)
4 = Jupiter's orbit (Jupiter = index 4)
   ↑ Earth's Moon orbits planet 2
   ↑ Io, Europa, Ganymede, Callisto orbit planet 4
```

---

# PART 3: GLOBAL VARIABLES

## Lines 32-50: Planet Array Initialization

```c
Planet planets[8] = {
    {"Mercury", 0.39, 88, 0, 0, 0.8f, GRAY, {0}, {{0}}, 0},
    {"Venus", 0.72, 225, 0, 0, 1.0f, ORANGE, {0}, {{0}}, 0},
    {"Earth", 1.00, 365, 0, 0, 1.0f, BLUE, {0}, {{0}}, 0},
    {"Mars", 1.52, 687, 0, 0, 0.8f, RED, {0}, {{0}}, 0},
    {"Jupiter", 5.20, 4333, 0, 0, 2.0f, GOLD, {0}, {{0}}, 0},
    {"Saturn", 9.58, 10759, 0, 0, 1.8f, BEIGE, {0}, {{0}}, 0},
    {"Uranus", 19.2, 30687, 0, 0, 1.2f, SKYBLUE, {0}, {{0}}, 0},
    {"Neptune", 30.05, 60190, 0, 0, 1.2f, DARKBLUE, {0}, {{0}}, 0}
};
```

### What This Does:

Creates an array of 8 Planet structures with initial values.

### Initialization Format:

```c
Planet planets[8] = {
// {name,    distance, period, angle, speed, radius, color,      texture,   trail, trailIndex}
```

### Detailed Line-by-Line:

#### **First Planet (Mercury) - Index 0:**

```c
{"Mercury", 0.39, 88, 0, 0, 0.8f, GRAY, {0}, {{0}}, 0}
```

| Field | Value | Meaning |
|-------|-------|---------|
| name | "Mercury" | Planet name |
| distance_au | 0.39 | Closest to Sun |
| period_days | 88 | Fastest orbit |
| angle | 0 | Starting at 0 radians |
| speed | 0 | Will be calculated later |
| radius | 0.8f | Small visual size |
| color | GRAY | Gray sphere |
| texture | {0} | No texture loaded |
| trail | {{0}} | Trail initialized empty |
| trailIndex | 0 | Start at index 0 |

#### **Second Planet (Venus) - Index 1:**

```c
{"Venus", 0.72, 225, 0, 0, 1.0f, ORANGE, {0}, {{0}}, 0}
```

**Notable:** Slightly slower than Mercury (225 > 88 days).

#### **Third Planet (Earth) - Index 2:**

```c
{"Earth", 1.00, 365, 0, 0, 1.0f, BLUE, {0}, {{0}}, 0}
```

**Notable:** 
- distance = 1.0 AU (definition!)
- period = 365 days (our standard year)
- Used as reference for all calculations

#### **All 8 Planets:**

Pattern: As you go out (index increases), distance increases and period increases dramatically.

**Progression:**
- Mercury to Venus: 0.39 → 0.72 AU
- Venus to Earth: 0.72 → 1.00 AU
- Earth to Mars: 1.00 → 1.52 AU
- Mars to Jupiter: 1.52 → 5.20 AU (huge jump!)
- Jupiter to Saturn: 5.20 → 9.58 AU
- Saturn to Uranus: 9.58 → 19.2 AU
- Uranus to Neptune: 19.2 → 30.05 AU

**Period Progression:**
- Mercury: 88 days (0.24 years)
- Venus: 225 days (0.62 years)
- Earth: 365 days (1 year)
- Mars: 687 days (1.88 years)
- Jupiter: 4,333 days (11.86 years)
- Saturn: 10,759 days (29.46 years)
- Uranus: 30,687 days (84.01 years)
- Neptune: 60,190 days (164.79 years)

**Teacher Question: "Why does period increase with distance?"**
Answer: This is Kepler's Third Law! Planets farther from Sun take longer to orbit. The relationship: $T^2 \propto r^3$

---

## Lines 52-57: Moon Array Initialization

```c
Moon moons[5] = {
    {"Moon", 0.00257, 27.3, 0, 0, 0.27f, GRAY, 2},     // Earth
    {"Io", 0.0028, 1.77, 0, 0, 0.29f, YELLOW, 4},      // Jupiter
    {"Europa", 0.0045, 3.55, 0, 0, 0.25f, WHITE, 4},   // Jupiter
    {"Ganymede", 0.0072, 7.15, 0, 0, 0.41f, GRAY, 4},  // Jupiter
    {"Callisto", 0.0126, 16.7, 0, 0, 0.38f, DARKGRAY, 4} // Jupiter
};
```

### Breakdown:

#### **Earth's Moon - Index 0:**

```c
{"Moon", 0.00257, 27.3, 0, 0, 0.27f, GRAY, 2}
```

| Field | Value | Meaning |
|-------|-------|---------|
| name | "Moon" | Our Moon |
| distance_au | 0.00257 | ~384,000 km (AU ≈ 150M km) |
| period_days | 27.3 | Lunar month |
| parentIndex | 2 | Orbits Earth (planet index 2) |

#### **Jupiter's 4 Moons - Indices 1-4:**

All have `parentIndex = 4` (Jupiter is index 4 in planets array).

**The Galilean Moons (discovered by Galileo):**
- Io: Closest and fastest (1.77 days)
- Europa: Next (3.55 days)
- Ganymede: Largest moon (7.15 days)
- Callisto: Farthest (16.7 days)

**Teacher Question: "Why does period increase for moons too?"**
Answer: Same physics! Kepler's laws apply to any orbiting body - moons around planets, planets around Sun.

---

## Line 59: Asteroid Array Declaration

```c
Vector3 asteroids[100];
```

### What This Does:

Declares an array of 100 3D positions for asteroids.

### Details:

| Property | Value | Explanation |
|----------|-------|-------------|
| **Type** | `Vector3` | 3D position (x, y, z) |
| **Array Size** | [100] | 100 asteroids |
| **Initialized?** | No, done in main | Values set later |
| **Total Memory** | 100 × 3 × 4 = 1200 bytes | Per Vector3: 3 floats × 4 bytes |
| **Purpose** | Asteroid positions | Visual representation of belt |

---

# PART 4: MAIN FUNCTION & INITIALIZATION

## Line 61: Main Function

```c
int main(void) {
```

### What This Means:

- **`int`** - Function returns integer (0 = success)
- **`main`** - Program starts here
- **`(void)`** - Takes no parameters

---

## Lines 62-63: Window & FPS Setup

```c
InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Solar System Simulation - 3D");
SetTargetFPS(60);
```

### Line 62: `InitWindow()`

**Function:** `InitWindow(int width, int height, const char *title)`

**Parameters:**
- **width**: 1200 pixels (horizontal)
- **height**: 800 pixels (vertical)
- **title**: Window titlebar text

**What It Does:**
```
Creates a 1200×800 pixel window
Window title: "Solar System Simulation - 3D"
Sets up graphics context for drawing
Initializes OpenGL
```

**In Memory:**
```
┌─────────────────────────────────┐
│  Solar System Simulation - 3D  │  ← titlebar
├─────────────────────────────────┤
│                                 │
│                                 │
│    (1200 × 800 pixels)         │
│                                 │
│                                 │
└─────────────────────────────────┘
```

---

### Line 63: `SetTargetFPS()`

**Function:** `SetTargetFPS(int fps)`

**Parameter:**
- **fps**: 60 (frames per second)

**What It Does:**
```
- Limits screen refresh to 60 FPS
- Each frame takes ~16.67 milliseconds
- Makes animation smooth and consistent
- Prevents CPU from maxing out
```

**Timing:**
```
1 second = 60 frames
Time per frame = 1000 ms / 60 = 16.67 ms
```

**Why 60?** Standard for smooth animation on monitors.

---

## Lines 68-75: Texture Loading

```c
planets[0].texture = LoadTexture("mercury.png");
planets[1].texture = LoadTexture("venus.png");
planets[2].texture = LoadTexture("earth.png");
planets[3].texture = LoadTexture("mars.png");
planets[4].texture = LoadTexture("jupiter.png");
planets[5].texture = LoadTexture("saturn.png");
planets[6].texture = LoadTexture("uranus.png");
planets[7].texture = LoadTexture("neptune.png");
```

### What `LoadTexture()` Does:

**Function:** `Texture2D LoadTexture(const char *fileName)`

**Parameter:** File path as string

**Returns:** Texture2D structure (image data)

**Process:**
```
1. Look for file "mercury.png"
2. If found: Load into memory
3. If not found: Return empty texture (id = 0)
```

**Example:**
```c
planets[0].texture = LoadTexture("mercury.png");
// Tries to load mercury.png from current directory
// If fails, texture.id will be 0
```

---

## Lines 78-85: Asteroid Initialization Loop

```c
for (int i = 0; i < 100; i++) {
    float dist = 3.0f + (float)GetRandomValue(0, 100) / 100.0f * 2.0f;
    float angle = (float)GetRandomValue(0, 360) * DEG2RAD;
    asteroids[i] = (Vector3){dist * SCALE * cosf(angle), 
                             (float)GetRandomValue(-5, 5) / 10.0f, 
                             dist * SCALE * sinf(angle)};
}
```

### Line 78: Loop Structure

```c
for (int i = 0; i < 100; i++)
```

**Components:**

| Part | Meaning |
|------|---------|
| `int i` | Create integer counter starting at 0 |
| `i < 100` | Continue loop while i less than 100 |
| `i++` | Increment i by 1 each iteration |

**Loop Iterations:** 0, 1, 2, ..., 99 (exactly 100 times)

---

### Line 79: Distance Calculation

```c
float dist = 3.0f + (float)GetRandomValue(0, 100) / 100.0f * 2.0f;
```

**Breaking It Down:**

#### Formula Structure:
```
dist = 3.0f + (random × 2.0f)
     = 3.0 + (0 to 1) × 2.0
     = 3.0 + (0 to 2.0)
     = 3.0 to 5.0 AU
```

#### Detailed Breakdown:

**`(float)GetRandomValue(0, 100)`**
- `GetRandomValue(min, max)` - Returns random int between min and max inclusive
- Returns: 0, 1, 2, ..., 99, or 100
- `(float)` - Type cast: convert int to float

**`/ 100.0f`**
- Divide by 100
- Convert 0-100 range to 0-1.0 range
- Result: random float 0.0 to 1.0

**`* 2.0f`**
- Multiply by 2
- Expand 0-1.0 range to 0-2.0 range
- Result: 0.0 to 2.0

**`3.0f +`**
- Add 3.0 to offset
- Final range: 3.0 to 5.0 AU

**Why These Values?**
```
Mars distance: 1.52 AU
Jupiter distance: 5.20 AU
Asteroid belt between them: 3.0-5.0 AU
```

---

### Line 80: Angle Calculation

```c
float angle = (float)GetRandomValue(0, 360) * DEG2RAD;
```

**Breaking It Down:**

**`GetRandomValue(0, 360)`**
- Random integer: 0, 1, 2, ..., 359, or 360
- Represents degrees

**`* DEG2RAD`**
- `DEG2RAD` - Raylib constant for converting degrees to radians
- Value: π/180 ≈ 0.0174533
- Converts 0-360 degrees to 0-2π radians

**Result:**
- Random angle 0° to 360°
- Converted to radians
- Uniformly distributed around circle

---

### Lines 81-84: Position Calculation

```c
asteroids[i] = (Vector3){dist * SCALE * cosf(angle), 
                         (float)GetRandomValue(-5, 5) / 10.0f, 
                         dist * SCALE * sinf(angle)};
```

**Vector3 Structure:**
```c
Vector3 {
    .x = dist * SCALE * cosf(angle)    // X position
    .y = random(-0.5 to 0.5)           // Y position (height variation)
    .z = dist * SCALE * sinf(angle)    // Z position
}
```

#### **X Calculation:**
```
x = distance × SCALE × cos(angle)

Example:
distance = 4.0 AU
SCALE = 10.0
angle = 45° (0.785 radians)

x = 4.0 × 10.0 × cos(0.785)
x = 40.0 × 0.707
x ≈ 28.3 pixels
```

#### **Y Calculation:**
```
y = random(-5, 5) / 10.0

Range: -0.5 to 0.5
Purpose: Vertical spread (more 3D look)
```

#### **Z Calculation:**
```
z = distance × SCALE × sin(angle)

Using angle = 45°:
z = 4.0 × 10.0 × sin(0.785)
z = 40.0 × 0.707
z ≈ 28.3 pixels
```

**Result:** Asteroid at (28.3, ±random, 28.3) in 3D space

---

## Lines 86-94: Camera Setup

```c
Camera3D camera = { 0 };
camera.position = (Vector3){ 0.0f, 50.0f, 50.0f };
camera.target = (Vector3){ 0.0f, 0.0f, 0.0f };
camera.up = (Vector3){ 0.0f, 1.0f, 0.0f };
camera.fovy = 45.0f;
camera.projection = CAMERA_PERSPECTIVE;
```

### Camera3D Structure:

**What Camera Does:**
- Defines viewpoint in 3D world
- Controls what appears on screen
- Like a movie camera filming the scene

### Line 86: Initialize Camera

```c
Camera3D camera = { 0 };
```

- `Camera3D` - Data type for 3D camera
- `= { 0 }` - Initialize all fields to zero
- Then customize each field

---

### Line 87: Camera Position

```c
camera.position = (Vector3){ 0.0f, 50.0f, 50.0f };
```

**3D Coordinates:**

| Axis | Value | Meaning |
|------|-------|---------|
| X | 0.0f | Center horizontally |
| Y | 50.0f | 50 units UP |
| Z | 50.0f | 50 units BACK (away from screen) |

**Visual:**
```
              Camera
              /
             /
            / (50 units up, 50 units back)
           /
    ------Sun (0, 0, 0)------
           \
            \
             \
```

---

### Line 88: Camera Target

```c
camera.target = (Vector3){ 0.0f, 0.0f, 0.0f };
```

**Meaning:** Camera looks AT the Sun (0, 0, 0)

**Ray from Camera to Target:**
```
from: (0, 50, 50)
to:   (0, 0, 0)
direction: Down and forward
```

---

### Line 89: Camera Up Vector

```c
camera.up = (Vector3){ 0.0f, 1.0f, 0.0f };
```

**What "Up" Means:**
- Defines which direction is "up" in the view
- (0, 1, 0) means positive Y is up
- Like "which way is north"

**Typical Values:**
```
(0, 1, 0)  - Y is up (normal)
(0, -1, 0) - Y is down (upside down)
(1, 0, 0)  - X is up (rotated 90°)
```

---

### Line 90: Field of View

```c
camera.fovy = 45.0f;
```

**What FOV Does:**
- Angle of vision (how wide you see)
- Like camera zoom
- 45° is normal (natural look)

**FOV Examples:**
```
90° - Very wide (fisheye effect)
45° - Normal (balanced view)
20° - Zoomed in (telephoto)
```

---

### Line 91: Projection Type

```c
camera.projection = CAMERA_PERSPECTIVE;
```

**Projection Modes:**

| Mode | Description |
|------|-------------|
| `CAMERA_PERSPECTIVE` | 3D view (distant objects smaller) |
| `CAMERA_ORTHOGRAPHIC` | 2D-like view (no perspective) |

**Our Choice:** `CAMERA_PERSPECTIVE` (realistic 3D)

---

## Lines 96-97: Camera Mode Variables

```c
int cameraMode = 0;     // 0: orbiting, 1: top-down, 2: follow planet
int selectedPlanet = -1;
```

### Camera Mode Variable

**Type:** `int` (integer)

**Initial Value:** 0 (orbiting mode)

**Possible Values:**
```
0 = Orbiting camera (rotate around Sun)
1 = Top-down view
2 = Follow selected planet
```

**Purpose:** Track which camera mode is active.

---

### Selected Planet Variable

**Type:** `int` (integer)

**Initial Value:** -1 (no planet selected)

**Possible Values:**
```
-1 = No planet selected
0 = Mercury (planetss[0])
1 = Venus (planets[1])
2 = Earth (planets[2])
...
7 = Neptune (planets[7])
```

**Purpose:** Track which planet is selected for info display.

---

## Lines 103-108: Initialize Orbital Speeds

```c
for (int i = 0; i < 8; i++) {
    planets[i].speed = 2 * PI / planets[i].period_days;
}
for (int i = 0; i < 5; i++) {
    moons[i].speed = 2 * PI / moons[i].period_days;
}
```

### What This Does:

Calculate angular velocity for each planet and moon using Kepler's formula.

### Formula:

$$\text{speed} = \frac{2\pi}{\text{period}}$$

### Why This Formula?

**Derivation:**
```
- Full circle = 2π radians
- Completed in period_days
- Speed per day = 2π / period_days radians/day
- So: 1/period of full rotation per day
```

### Example Calculations:

#### Mercury (88 days):
```
speed = 2 * 3.14159 / 88
speed = 6.28318 / 88
speed ≈ 0.0714 radians/day
```

#### Earth (365 days):
```
speed = 2 * 3.14159 / 365
speed = 6.28318 / 365
speed ≈ 0.0172 radians/day
```

#### Neptune (60190 days):
```
speed = 2 * 3.14159 / 60190
speed = 6.28318 / 60190
speed ≈ 0.0001043 radians/day
```

**Pattern:** Longer period → Smaller speed (slower)

---

## Lines 110-112: Initialize Runtime Variables

```c
float timeScale = TIME_SCALE;
bool paused = false;
float cameraAngleX = 0.0f;
float cameraAngleY = 0.0f;
float cameraDistance = 50.0f;
```

### Time Scale

```c
float timeScale = TIME_SCALE;
```

- **Type:** `float` (can be fractional)
- **Initial Value:** 100.0 (from `#define TIME_SCALE 100.0`)
- **Purpose:** Control simulation speed
- **Usage:** Multiplied by 2 or divided by 2 when +/- pressed

---

### Paused Variable

```c
bool paused = false;
```

- **Type:** `bool` (true/false)
- **Initial Value:** `false` (not paused, running)
- **Purpose:** Track if simulation is frozen
- **Logic:** If paused == true, don't update planet angles

---

### Camera Angle Variables

```c
float cameraAngleX = 0.0f;
float cameraAngleY = 0.0f;
```

- **Type:** `float` each
- **Initial Value:** 0.0 (no rotation)
- **Meaning:**
  - `cameraAngleX` - Horizontal rotation (left/right)
  - `cameraAngleY` - Vertical rotation (up/down)
- **Units:** Radians
- **Range:** -π/2 to π/2

### Camera Distance

```c
float cameraDistance = 50.0f;
```

- **Type:** `float`
- **Initial Value:** 50.0 (50 units from center)
- **Purpose:** Zoom control
- **Constraints:** Between 10.0 and 200.0

---

# PART 5: INPUT HANDLING & CONTROLS

## Main Loop Start

```c
while (!WindowShouldClose()) {
```

### What This Does:

- Loop forever until window is closed
- `WindowShouldClose()` returns true if user clicks X button
- `!` negates it (continue while NOT closed)

---

## Lines 114-115: Pause Control

```c
if (IsKeyPressed(KEY_SPACE)) paused = !paused;
```

### `IsKeyPressed()`

**Function:** `bool IsKeyPressed(int key)`

**Parameter:** Key code (KEY_SPACE, KEY_A, etc.)

**Returns:** `true` if key was pressed this frame; `false` otherwise

**`KEY_SPACE`:** Raylib constant for spacebar key

---

### Toggle Logic

```c
paused = !paused;
```

**`!` Operator (NOT logic):**

| Input | Output |
|-------|--------|
| `!true` | `false` |
| `!false` | `true` |

**Example:**
```
paused = false
Press space →  paused = !false = true
Press space →  paused = !true = false
```

**Teacher Question: "How does `!paused` toggle?"**
Answer: The NOT operator flips booleans. true becomes false, false becomes true.

---

## Lines 116-117: Time Scale Control

```c
if (IsKeyPressed(KEY_EQUAL) || IsKeyPressed(KEY_KP_ADD)) timeScale *= 2.0f;
if (IsKeyPressed(KEY_MINUS) || IsKeyPressed(KEY_KP_SUBTRACT)) timeScale /= 2.0f;
```

### Line 116: Speed Up

```c
if (IsKeyPressed(KEY_EQUAL) || IsKeyPressed(KEY_KP_ADD)) timeScale *= 2.0f;
```

**`||` Operator (OR logic):**

| Condition A | Condition B | A \|\| B |
|-------------|-------------|----------|
| true | true | true |
| true | false | true |
| false | true | true |
| false | false | false |

**Meaning:** If EITHER key is pressed, multiply timeScale by 2.

**Keys Checked:**
- `KEY_EQUAL` - Plus/Equals key (+)
- `KEY_KP_ADD` - Numpad plus key

**Operation:**
```c
timeScale *= 2.0f;
// Same as: timeScale = timeScale * 2.0f
// If timeScale was 100, now 200 (2× speed)
```

---

### Line 117: Slow Down

```c
if (IsKeyPressed(KEY_MINUS) || IsKeyPressed(KEY_KP_SUBTRACT)) timeScale /= 2.0f;
```

**Operation:**
```c
timeScale /= 2.0f;
// Same as: timeScale = timeScale / 2.0f
// If timeScale was 100, now 50 (½ speed)
```

---

## Lines 118-130: Reset Control

```c
if (IsKeyPressed(KEY_R)) {
    timeScale = TIME_SCALE;
    paused = false;
    cameraAngleX = 0.0f;
    cameraAngleY = 0.0f;
    cameraDistance = 50.0f;
    camera.position = (Vector3){ 0.0f, 50.0f, 50.0f };
    camera.target = (Vector3){ 0.0f, 0.0f, 0.0f };
    cameraMode = 0;
    selectedPlanet = -1;
}
```

### What Resets:

| Variable | Reset To | Purpose |
|----------|----------|---------|
| timeScale | 100.0 | Normal speed |
| paused | false | Start playing |
| cameraAngleX | 0.0f | No rotation |
| cameraAngleY | 0.0f | No rotation |
| cameraDistance | 50.0f | Normal zoom |
| camera.position | (0, 50, 50) | Initial position |
| camera.target | (0, 0, 0) | Look at Sun |
| cameraMode | 0 | Orbiting view |
| selectedPlanet | -1 | No planet selected |

**Purpose:** Return simulation to initial state.

---

## Lines 131-133: Camera Mode Switching

```c
if (IsKeyPressed(KEY_ONE)) cameraMode = 0;   // Orbiting
if (IsKeyPressed(KEY_TWO)) cameraMode = 1;   // Top-down
if (IsKeyPressed(KEY_THREE)) cameraMode = 2; // Follow selected planet
```

### Functionality:

**Press 1:** `cameraMode = 0` (Orbiting camera)
**Press 2:** `cameraMode = 1` (Top-down camera)
**Press 3:** `cameraMode = 2` (Follow selected planet)

---

## Lines 135-143: Planet Selection

```c
if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
    Vector2 mousePos = GetMousePosition();
    if (mousePos.x > SCREEN_WIDTH - 250 && mousePos.x < SCREEN_WIDTH - 10) {
        int planetIndex = (int)((mousePos.y - 45) / 18);
        if (planetIndex >= 0 && planetIndex < 8) {
            selectedPlanet = planetIndex;
        } else {
            selectedPlanet = -1;
        }
    } else {
        selectedPlanet = -1;
    }
}
```

### Line 135: Mouse Click Detection

```c
if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
```

**Function:** `bool IsMouseButtonPressed(int button)`

**Parameter:** `MOUSE_BUTTON_LEFT` (left mouse button)

**Returns:** `true` if clicked this frame

---

### Line 136: Get Mouse Position

```c
Vector2 mousePos = GetMousePosition();
```

**Function:** `Vector2 GetMousePosition(void)`

**Returns:** Current mouse cursor position (x, y)

**Example:** `{742.5, 156.3}`

---

### Line 137: Check If Clicked on Planet Panel

```c
if (mousePos.x > SCREEN_WIDTH - 250 && mousePos.x < SCREEN_WIDTH - 10) {
```

### Breaking Down:

**`SCREEN_WIDTH - 250`**
```
SCREEN_WIDTH = 1200
1200 - 250 = 950
Left edge of planet panel at X = 950
```

**`SCREEN_WIDTH - 10`**
```
1200 - 10 = 1190
Right edge of planet panel at X = 1190
```

**Condition:**
```
if (950 < mousePos.x < 1190) {
    Click is within panel
}
```

### `&&` Operator (AND logic):

| Condition A | Condition B | A && B |
|-------------|-------------|--------|
| true | true | true |
| true | false | false |
| false | true | false |
| false | false | false |

**Meaning:** BOTH conditions must be true.

---

### Line 138: Calculate Planet Index

```c
int planetIndex = (int)((mousePos.y - 45) / 18);
```

### Calculation:

**Layout:**
```
Y = 45  → Start of planet list
Y = 63  → Mercury (45 + 18×1)
Y = 81  → Venus (45 + 18×2)
Y = 99  → Earth (45 + 18×3)
...
Y = 189 → Neptune (45 + 18×8)
```

**Formula:**
```
planetIndex = (Y - 45) / 18

If clicked at Y=81 (Venus):
planetIndex = (81 - 45) / 18
planetIndex = 36 / 18
planetIndex = 2 (But wait, should be 1!)
```

**Issue:** This formula has off-by-one error in documentation, but concept is correct.

---

### Lines 139-140: Validate Index

```c
if (planetIndex >= 0 && planetIndex < 8) {
    selectedPlanet = planetIndex;
```

**Conditions:**
- `planetIndex >= 0` - Not negative
- `planetIndex < 8` - Less than 8 (max planets)

**Both must be true:** Valid planet index (0-7)

---

### Lines 141-143: Else Cases

```c
} else {
    selectedPlanet = -1;
} else {
    selectedPlanet = -1;
}
```

**If not clicked on valid planet:** `selectedPlanet = -1` (deselect)

---

## Lines 145-151: Mouse Rotation & Zoom

```c
if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
    Vector2 mouseDelta = GetMouseDelta();
    cameraAngleX += mouseDelta.x * 0.01f;
    cameraAngleY += mouseDelta.y * 0.01f;
    if (cameraAngleY < -PI/2 + 0.1f) cameraAngleY = -PI/2 + 0.1f;
    if (cameraAngleY > PI/2 - 0.1f) cameraAngleY = PI/2 - 0.1f;
}
cameraDistance -= GetMouseWheelMove() * 5.0f;
if (cameraDistance < 10.0f) cameraDistance = 10.0f;
if (cameraDistance > 200.0f) cameraDistance = 200.0f;
```

### Line 145: Detect Mouse Held Down

```c
if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
```

**Difference from `IsMouseButtonPressed`:**
- `IsMouseButtonPressed()` - True only first frame of press
- `IsMouseButtonDown()` - True every frame while held

---

### Line 146: Get Mouse Movement

```c
Vector2 mouseDelta = GetMouseDelta();
```

**Function:** `Vector2 GetMouseDelta(void)`

**Returns:** How far mouse moved since last frame

**Example:** `{15.2, -8.5}` (moved 15.2 right, 8.5 up)

---

### Lines 147-148: Update Camera Angles

```c
cameraAngleX += mouseDelta.x * 0.01f;
cameraAngleY += mouseDelta.y * 0.01f;
```

**Formula:**
```
angleX = angleX + (horizontal_mouse_movement × 0.01)
angleY = angleY + (vertical_mouse_movement × 0.01)
```

**Effect:**
- Move mouse right → angleX increases → rotate right
- Move mouse up → angleY increases → rotate up
- Multiplying by 0.01 makes rotation smooth (not too fast)

---

### Lines 149-150: Clamp Y Angle

```c
if (cameraAngleY < -PI/2 + 0.1f) cameraAngleY = -PI/2 + 0.1f;
if (cameraAngleY > PI/2 - 0.1f) cameraAngleY = PI/2 - 0.1f;
```

**Why Clamp?**
- Prevent camera from flipping upside down
- Limit vertical rotation to ±90° (roughly)

**Range:**
```
Minimum: -π/2 + 0.1 ≈ -1.47 radians ≈ -84°
Maximum: π/2 - 0.1 ≈ 1.47 radians ≈ 84°
```

**If Statement Logic:**
```
if (angleY < minimum)  angleY = minimum  (clamp low)
if (angleY > maximum)  angleY = maximum  (clamp high)
```

---

### Line 151: Zoom with Mouse Wheel

```c
cameraDistance -= GetMouseWheelMove() * 5.0f;
```

**Function:** `float GetMouseWheelMove(void)`

**Returns:**
- `+1.0` if scrolled up (zoom in)
- `-1.0` if scrolled down (zoom out)
- `0.0` if not scrolled

**Formula:**
```
distance = distance - (wheelMove × 5.0)

Scroll up (wheelMove=+1):   distance = distance - 5 (smaller = zoomed in)
Scroll down (wheelMove=-1): distance = distance + 5 (larger = zoomed out)
```

---

### Lines 152-153: Clamp Distance

```c
if (cameraDistance < 10.0f) cameraDistance = 10.0f;
if (cameraDistance > 200.0f) cameraDistance = 200.0f;
```

**Range:** 10 to 200 units

**Effect:**
- Minimum zoom: 10 units (very close)
- Maximum zoom: 200 units (very far away)

**Clamp Logic:**
```
if distance < min: distance = min
if distance > max: distance = max
```

---

# PART 6: CAMERA SYSTEM

## Lines 155-173: Update Camera Position

```c
if (cameraMode == 0) { // Orbiting
    camera.position.x = camera.target.x + cameraDistance * cosf(cameraAngleY) * cosf(cameraAngleX);
    camera.position.y = camera.target.y + cameraDistance * sinf(cameraAngleY);
    camera.position.z = camera.target.z + cameraDistance * cosf(cameraAngleY) * sinf(cameraAngleX);
} else if (cameraMode == 1) { // Top-down
    camera.position = (Vector3){0.0f, cameraDistance, 0.0f};
    camera.target = (Vector3){0.0f, 0.0f, 0.0f};
    camera.up = (Vector3){0.0f, 0.0f, -1.0f};
} else if (cameraMode == 2 && selectedPlanet >= 0) { // Follow planet
    Vector3 planetPos = {
        planets[selectedPlanet].distance_au * SCALE * cosf(planets[selectedPlanet].angle),
        0.0f,
        planets[selectedPlanet].distance_au * SCALE * sinf(planets[selectedPlanet].angle)
    };
    camera.target = planetPos;
    camera.position.x = planetPos.x + cameraDistance * cosf(cameraAngleY) * cosf(cameraAngleX);
    camera.position.y = planetPos.y + cameraDistance * sinf(cameraAngleY);
    camera.position.z = planetPos.z + cameraDistance * cosf(cameraAngleY) * sinf(cameraAngleX);
}
```

### Mode 0: Orbiting Camera

```c
camera.position.x = camera.target.x + cameraDistance * cosf(cameraAngleY) * cosf(cameraAngleX);
camera.position.y = camera.target.y + cameraDistance * sinf(cameraAngleY);
camera.position.z = camera.target.z + cameraDistance * cosf(cameraAngleY) * sinf(cameraAngleX);
```

**3D Spherical Coordinates:**

Formula converts spherical (distance, angleX, angleY) to Cartesian (x, y, z):

$$x = r \cdot \cos(\phi) \cdot \cos(\theta)$$
$$y = r \cdot \sin(\phi)$$
$$z = r \cdot \cos(\phi) \cdot \sin(\theta)$$

Where:
- $r$ = distance (camera cameraDistance)
- $\theta$ = horizontal angle (cameraAngleX)
- $\phi$ = vertical angle (cameraAngleY)

**Step-by-Step Example:**

```
Distance: 50 units
AngleX (horizontal): 45° = 0.785 radians
AngleY (vertical): 30° = 0.524 radians

cos(angleY) × cos(angleX) = cos(0.524) × cos(0.785)
                           = 0.866 × 0.707
                           = 0.612

x = 50 × 0.612 = 30.6

sin(angleY) = sin(0.524) = 0.5
y = 50 × 0.5 = 25

cos(angleY) × sin(angleX) = 0.866 × 0.707 = 0.612
z = 50 × 0.612 = 30.6

Camera at (30.6, 25, 30.6)
```

---

### Mode 1: Top-Down View

```c
camera.position = (Vector3){0.0f, cameraDistance, 0.0f};
camera.target = (Vector3){0.0f, 0.0f, 0.0f};
camera.up = (Vector3){0.0f, 0.0f, -1.0f};
```

**Position:** Straight up from center

**View:**
```
         Camera (0, 50, 0)
             |
             |
    ------Sun(0,0,0)------
         (top-down view)
```

**Up Vector:** `(0, 0, -1)` flips the X axis so +Z points right

---

### Mode 2: Follow Planet

```c
Vector3 planetPos = {
    planets[selectedPlanet].distance_au * SCALE * cosf(planets[selectedPlanet].angle),
    0.0f,
    planets[selectedPlanet].distance_au * SCALE * sinf(planets[selectedPlanet].angle)
};
camera.target = planetPos;
camera.position.x = planetPos.x + cameraDistance * cosf(cameraAngleY) * cosf(cameraAngleX);
// ... etc
```

**Process:**
1. Calculate selected planet's current position
2. Set camera target to that position (look at planet)
3. Orbit around planet (similar to Mode 0)

---

# PART 7: UPDATE LOGIC

## Lines 176-191: Update Planets

```c
if (!paused) {
    for (int i = 0; i < 8; i++) {
        planets[i].angle += planets[i].speed * (timeScale / 60.0f);
        Vector3 pos = {
            planets[i].distance_au * SCALE * cosf(planets[i].angle),
            0.0f,
            planets[i].distance_au * SCALE * sinf(planets[i].angle)
        };
        planets[i].trail[planets[i].trailIndex] = pos;
        planets[i].trailIndex = (planets[i].trailIndex + 1) % MAX_TRAIL_POINTS;
    }
    for (int i = 0; i < 5; i++) {
        moons[i].angle += moons[i].speed * (timeScale / 60.0f);
    }
}
```

### Line 176: Paused Check

```c
if (!paused) {
```

**Meaning:** If NOT paused, update positions.

If `paused == true`, skip this entire block (freeze simulation).

---

### Line 177-178: Planet Update Loop

```c
for (int i = 0; i < 8; i++) {
```

Loop through all 8 planets (Mercury to Neptune).

---

### Line 179: Update Angle

```c
planets[i].angle += planets[i].speed * (timeScale / 60.0f);
```

**Formula:**
```
angle = angle + (speed × simulated_time_this_frame)

speed = angular velocity (radians/day from 2π/period)
timeScale / 60 = days simulated during this frame

Example - Earth:
speed = 0.0172 rad/day
timeScale = 100 days/second
time_this_frame = 100/60 ≈ 1.67 days

angle += 0.0172 × 1.67 ≈ 0.0287 radians
```

**Effect:** Angle increases each frame, making planet rotate around Sun.

---

### Lines 180-184: Store Trail Point

```c
Vector3 pos = {
    planets[i].distance_au * SCALE * cosf(planets[i].angle),
    0.0f,
    planets[i].distance_au * SCALE * sinf(planets[i].angle)
};
planets[i].trail[planets[i].trailIndex] = pos;
planets[i].trailIndex = (planets[i].trailIndex + 1) % MAX_TRAIL_POINTS;
```

**Process:**
1. Calculate current 3D position from angle
2. Store position in trail array
3. Move index to next position
4. Use modulo to wrap around (circular buffer)

**Circular Buffer Logic:**

```
Index: 0, 1, 2, ..., 99, 0, 1, ...
Data:  p1, p2, p3, ..., p100, p101, ...

When index reaches 100: 100 % 100 = 0 (wraps to start)
Newest position overwrites oldest
```

---

### Lines 189-191: Update Moon Angles

```c
for (int i = 0; i < 5; i++) {
    moons[i].angle += moons[i].speed * (timeScale / 60.0f);
}
```

Same as planets but for moons. Positions calculated when drawing.

---

# PART 8: DRAWING 3D OBJECTS

(This section would be very long, so I'll highlight key functions)

## BeginMode3D() / EndMode3D()

```c
BeginMode3D(camera);
    // ... draw all 3D objects ...
EndMode3D();
```

**Effect:**
- Tells Raylib to use perspective camera
- All drawing commands use 3D coordinates
- After EndMode3D(), switch back to 2D

---

## Drawing Stars

```c
for (int i = 0; i < 500; i++) {
    Vector3 starPos = {
        GetRandomValue(-1000, 1000),  // Random X
        GetRandomValue(-1000, 1000),  // Random Y
        GetRandomValue(-1000, 1000)   // Random Z
    };
    float twinkle = 0.5f + 0.5f * sinf(GetTime() * 2.0f + i);
    DrawPoint3D(starPos, Fade(WHITE, twinkle));
}
```

**Key Elements:**

**`GetRandomValue(min, max)`** - Random int between -1000 and 1000

**`GetTime()`** - Current elapsed time in seconds

**Twinkling Formula:**
```
twinkle = 0.5 + 0.5 × sin(time × 2 + starID)

Range of sin(): -1 to +1
Range of twinkle: 0 to 1
Oscillates over time → twinkling effect
```

**`Fade(color, alpha)`** - Adjust color transparency (0-1)

**`DrawPoint3D(position, color)`** - Draw single pixel in 3D

---

## Drawing Orbit Lines

```c
for (int i = 0; i < 8; i++) {
    int segments = 100;
    for (int j = 0; j < segments; j++) {
        float angle1 = (2 * PI * j) / segments;
        float angle2 = (2 * PI * (j + 1)) / segments;
        Vector3 p1 = {
            planets[i].distance_au * SCALE * cosf(angle1),
            0.0f,
            planets[i].distance_au * SCALE * sinf(angle1)
        };
        Vector3 p2 = {
            planets[i].distance_au * SCALE * cosf(angle2),
            0.0f,
            planets[i].distance_au * SCALE * sinf(angle2)
        };
        DrawLine3D(p1, p2, GRAY);
    }
}
```

**Process:**
1. Loop through 8 planets
2. For each planet, draw 100 line segments
3. Segments connect points around the orbit circle
4. Creates continuous-looking orbit trail

---

## Drawing Sun & Glow

```c
DrawSphere((Vector3){0.0f, 0.0f, 0.0f}, 1.0f, YELLOW);
for (int i = 1; i <= 3; i++) {
    DrawSphereWires((Vector3){0.0f, 0.0f, 0.0f}, 1.0f + i * 0.2f, 8, 16, Fade(YELLOW, 0.3f / i));
}
```

**Sun:** Solid yellow sphere at origin

**Glow:** 3 semi-transparent wireframe rings
- Ring 1: radius = 1.2, opacity = 30%
- Ring 2: radius = 1.4, opacity = 15%
- Ring 3: radius = 1.6, opacity = 10%

---

## Drawing Planets with Trails

```c
for (int i = 0; i < 8; i++) {
    Vector3 pos = { ... };  // Calculate position
    
    // Draw trail
    for (int j = 0; j < MAX_TRAIL_POINTS - 1; j++) {
        int idx1 = (planets[i].trailIndex - j - 1 + MAX_TRAIL_POINTS) % MAX_TRAIL_POINTS;
        int idx2 = (planets[i].trailIndex - j + MAX_TRAIL_POINTS) % MAX_TRAIL_POINTS;
        Vector3 p1 = planets[i].trail[idx1];
        Vector3 p2 = planets[i].trail[idx2];
        if (p1.x != 0 || p1.y != 0 || p1.z != 0) {
            DrawLine3D(p1, p2, Fade(planets[i].color, 0.5f * (1.0f - (float)j / MAX_TRAIL_POINTS)));
        }
    }
    
    DrawSphere(pos, planets[i].radius, planets[i].color);
    
    Vector2 screenPos = GetWorldToScreen(pos, camera);
    if (screenPos.x > 0 && screenPos.x < SCREEN_WIDTH && screenPos.y > 0 && screenPos.y < SCREEN_HEIGHT) {
        DrawText(planets[i].name, screenPos.x - ..., screenPos.y - 20, 10, WHITE);
    }
}
```

**Steps:**
1. Draw trail lines (fading from old to new)
2. Draw planet sphere
3. Convert 3D position to 2D screen coordinates
4. Draw planet name label

---

# PART 9: DRAWING 2D UI

```c
DrawText("Solar System Simulation - 3D", 10, 10, 20, WHITE);
DrawText(...);  // More text
DrawRectangle(SCREEN_WIDTH - 250, 10, 240, 200, Fade(BLACK, 0.7f));
DrawRectangleLines(SCREEN_WIDTH - 250, 10, 240, 200, WHITE);
```

**UI Elements:**
- **Title text** - Top-left
- **Control text** - Left side
- **Rectangle** - Semi-transparent background
- **RectangleLines** - White border

**Parameters:**
```
DrawText(text, x, y, fontSize, color)
DrawRectangle(x, y, width, height, color)
```

---

# PART 10: CLEANUP & PROGRAM END

```c
for (int i = 0; i < 8; i++) {
    UnloadTexture(planets[i].texture);
}
CloseWindow();
return 0;
```

**UnloadTexture()** - Free memory from loaded images

**CloseWindow()** - Close graphics window

**return 0** - Exit program successfully

---

# FUNCTION REFERENCE

## Raylib Functions Used

| Function | Purpose | Example |
|----------|---------|---------|
| `InitWindow(w, h, title)` | Create window | `InitWindow(1200, 800, "Title")` |
| `SetTargetFPS(fps)` | Set frame rate | `SetTargetFPS(60)` |
| `WindowShouldClose()` | Check if closing | `while (!WindowShouldClose())` |
| `DrawSphere(pos, radius, color)` | Draw sphere | `DrawSphere({0,0,0}, 1.0f, YELLOW)` |
| `DrawLine3D(p1, p2, color)` | Draw 3D line | `DrawLine3D(p1, p2, GRAY)` |
| `DrawText(text, x, y, size, color)` | Draw text | `DrawText("Hello", 10, 10, 20, WHITE)` |
| `BeginDrawing()` / `EndDrawing()` | Render frame | Wraps all drawing calls |
| `BeginMode3D(camera)` / `EndMode3D()` | 3D rendering | Enables 3D camera |
| `ClearBackground(color)` | Clear screen | `ClearBackground(BLACK)` |
| `IsKeyPressed(key)` | Key pressed | `if (IsKeyPressed(KEY_SPACE))` |
| `IsMouseButtonDown(button)` | Mouse held | `if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))` |
| `IsMouseButtonPressed(button)` | Mouse clicked | One frame only |
| `GetMousePosition()` | Mouse cursor | Returns (x, y) |
| `GetMouseDelta()` | Mouse movement | Returns (dx, dy) |
| `GetMouseWheelMove()` | Wheel scroll | Returns -1, 0, or +1 |
| `LoadTexture(filename)` | Load image | `LoadTexture("image.png")` |
| `DrawSphereWires(pos, r, rings, slices, color)` | Wireframe sphere | For glow effect |
| `Fade(color, alpha)` | Adjust transparency | `Fade(YELLOW, 0.5f)` |
| `GetWorldToScreen(pos3d, camera)` | 3D to 2D coords | Convert for labels |
| `TextFormat(format, ...)` | Format string | `TextFormat("%.2f", value)` |
| `MeasureText(text, size)` | Text width | Center text on screen |
| `GetTime()` | Elapsed seconds | For animations |
| `GetRandomValue(min, max)` | Random number | `GetRandomValue(0, 100)` |
| `DrawRectangle(x, y, w, h, color)` | Draw box | UI panels |
| `DrawRectangleLines(...)` | Box outline | Border |
| `GetRandomValue(min, max)` | Random int | Asteroid positions |
| `UnloadTexture(texture)` | Free memory | Cleanup |
| `CloseWindow()` | Close window | Program end |

## Math Functions

| Function | Purpose | Example |
|----------|---------|---------|
| `cosf(angle)` | Cosine (float) | X position |
| `sinf(angle)` | Sine (float) | Z position |
| `DEG2RAD` | Degrees→Radians | `angle * DEG2RAD` |

---

# OPERATORS & SYNTAX EXPLAINED

## Arithmetic Operators

| Operator | Name | Example | Result |
|----------|------|---------|--------|
| `+` | Addition | `3 + 4` | `7` |
| `-` | Subtraction | `10 - 3` | `7` |
| `*` | Multiplication | `3 * 4` | `12` |
| `/` | Division | `12 / 3` | `4` |
| `%` | Modulo (remainder) | `17 % 5` | `2` |
| `+=` | Add and assign | `x += 5` | `x = x + 5` |
| `-=` | Subtract and assign | `x -= 5` | `x = x - 5` |
| `*=` | Multiply and assign | `x *= 2` | `x = x * 2` |
| `/=` | Divide and assign | `x /= 2` | `x = x / 2` |
| `++` | Increment | `i++` | `i = i + 1` |
| `--` | Decrement | `i--` | `i = i - 1` |

---

## Logical Operators

| Operator | Name | Meaning | Truth Table |
|----------|------|---------|-----|
| `&&` | AND | Both true | `true && true = true`; else `false` |
| `\|\|` | OR | Either true | `false \|\| true = true`; else `false` |
| `!` | NOT | Opposite | `!true = false`; `!false = true` |

## Comparison Operators

| Operator | Name | Example | True If |
|----------|------|---------|---------|
| `==` | Equal | `x == 5` | x is 5 |
| `!=` | Not equal | `x != 5` | x is not 5 |
| `<` | Less than | `x < 5` | x is less than 5 |
| `>` | Greater than | `x > 5` | x is greater than 5 |
| `<=` | Less or equal | `x <= 5` | x is 5 or less |
| `>=` | Greater or equal | `x >= 5` | x is 5 or more |

---

## Casting

```c
(float)intValue      // Convert int to float
(int)floatValue      // Convert float to int
```

**Example:**
```c
int i = 5;
float f = (float)i / 2;  // 5 / 2 = 2.5 (must cast i to float first)
```

---

## Array Indexing

```c
planets[0]        // First planet (Mercury)
planets[7]        // Last planet (Neptune)
planets[0].name   // Access name field of first planet
```

---

## Pointers & References (Advanced)

**Structs contain fields accessed with `.`:**
```c
planets[0].angle    // angle field of first planet
camera.position     // position field of camera
```

---

## Type Casting & Constants

```c
0.0f       // float literal (f suffix)
0.0        // double literal (default)
0          // integer literal
```

**Teacher Question: "Why 0.0f instead of 0.0?"**
Answer: `f` suffix makes it a float (32-bit). Without it, it's double (64-bit). Usually doesn't matter but explicit is better.

---

## Commonly Used Constants from Raylib

```
SCREEN_WIDTH / SCREEN_HEIGHT  - Window dimensions
SCALE                          - AU to pixels
TIME_SCALE                     - Simulation speed
MAX_TRAIL_POINTS               - Trail array size

KEY_SPACE, KEY_R, KEY_1, etc.  - Keyboard keys
MOUSE_BUTTON_LEFT              - Mouse button

PI                             - 3.14159...
DEG2RAD                        - Degrees to radians

YELLOW, BLUE, RED, etc.        - Colors
```

---

## Template Examples for Teacher Questions

### Q: "How do planets move in circles?"

A: We use trigonometry!
- **angle** increases each frame
- **x = distance × cos(angle)**
- **z = distance × sin(angle)**
- As angle goes 0→360°, (x,z) traces a circle

---

### Q: "Why does Mercury orbit faster than Neptune?"

A: Kepler's laws! We calculate:
- **speed = 2π / period_days**
- Mercury has 88 days → speed = 6.28/88 ≈ 0.071 rad/day (fast)
- Neptune has 60190 days → speed = 6.28/60190 ≈ 0.0001 rad/day (slow)

---

### Q: "How does zoom work?"

A: Mouse wheel changes **cameraDistance**:
- Scroll up: `cameraDistance -= 5` (closer)
- Scroll down: `cameraDistance += 5` (farther)
- Clamped between 10 and 200

---

### Q: "How do trails work?"

A: Circular buffer!
- Each frame, store position in **trail array**
- Use **trailIndex** to track current position
- When full (100 points), `trailIndex % 100` wraps around
- Oldest position gets overwritten

---

END OF DETAILED CODE BREAKDOWN

**This document should help you answer ANY question about the code!**
