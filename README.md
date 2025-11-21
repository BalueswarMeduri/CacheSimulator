Cache Memory Mapping Simulator

A C++ simulator that demonstrates how Direct-Mapped, Fully Associative, and Set-Associative cache memory techniques work.
The simulator shows how memory blocks are placed into cache and calculates cache hits, cache misses, and efficiency for a given memory access pattern.

🔍 Overview

Cache memory plays a crucial role in improving CPU performance by storing frequently accessed data.
This project simulates the following cache mapping techniques:

Direct-Mapped Cache

Fully Associative Cache

Set-Associative Cache

Each technique is implemented in C++ using simple data structures (map, vector) to make the logic easy to understand for students.

🎯 Features

✔ Simulates all major cache mapping techniques
✔ Calculates cache hits, misses, and efficiency
✔ Clean and easy-to-understand C++ implementation
✔ Useful for Computer Organization & Architecture students
✔ Includes example memory access patterns
✔ Fully open-source and beginner friendly

🧠 Cache Mapping Techniques Explained
1. Direct-Mapped Cache

Each memory block maps to exactly one cache line.

Formula:

Cache Line = Block Number % Cache Size


Pros: Simple, fast
Cons: High conflict misses

2. Fully Associative Cache

Any memory block can be placed in any cache line.

Pros: Lowest conflict misses
Cons: More complex & costly

3. Set-Associative Cache

Cache is divided into sets; each set contains multiple lines.

Formula:

Set Number = Block Number % Total Sets


Pros: Balanced performance
Cons: More logic than direct-mapped
