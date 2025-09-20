# LRU Cache in C++

This project is an implementation of an **LRU (Least Recently Used) Cache** in C++.  

It was originally a **HackerRank challenge** to practice:
- **Abstract classes**  
- **Virtual functions**  

I extended the solution with **detailed comments** in the code, so that each step is explained (data structures, helper functions, and the logic behind the cache operations).

---

## 🧩 How It Works
The LRU Cache is implemented using:
- **Doubly Linked List** → for fast reordering (`move-to-front`, `remove-tail`).  
- **Map (hash map)** → for O(1) lookups by key.  

### Features
- `get(key)` → returns value if the key exists, otherwise returns `-1`.  
- `set(key, value)` → inserts or updates a key-value pair, ensuring cache size does not exceed capacity.  

---

## 🛠️ Build & Run

```bash
g++ -std=c++11 -Wall -Wextra main.cpp -o lru
./lru
```
---
## 📌 Example

Input:
```arduino
5 2
set 1 10
set 2 20
get 1
set 3 30
get 2
```
Explanation:
- set 1 10 → cache = {1=10}
- set 2 20 → cache = {2=20, 1=10}
- get 1 → returns 10, moves 1 to front → {1=10, 2=20}
- set 3 30 → capacity=2, removes least recently used (2), adds 3 → {3=30, 1=10}
- get 2 → key not found → -1
<br>
Output:  

```diff
10
-1
```
---
## 📖 Notes

- This project is mainly for learning purposes.

- I focused on writing clear code with comments explaining:

    - Why a doubly linked list is used.
    - Why map provides efficient key lookups.
    - How virtual functions enforce the interface for get and set.

---
✍️ Feel free to fork and improve this solution. Contributions and feedback are welcome!