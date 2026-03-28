# CMPE326 — Homework 2: User Rating System

**Course:** CMPE326 Concepts of Programming Languages —
**Author:** Sarper Sakmak  
**ID:** 14008175400  

---

## 📌 Description

A user rating system implemented in **C** using a **singly linked list** with dynamic memory allocation.

The program reads commands from standard input, stores user ratings in a linked list, and answers queries about the stored ratings.

---

## 🗂️ Project Structure
```
CMPE382Hw2/
└── hw2.c       # Main source file — linked list implementation
```

---

## ⚙️ How It Works

Each node in the linked list stores:
- `userID`  — ID of the user who gave the rating
- `itemID`  — ID of the item being rated  
- `rating`  — Numerical rating value (double)

---

## 💻 Commands

| Command | Description |
|--------|-------------|
| `INSERT userID itemID value` | Add or update a rating |
| `REMOVE userID itemID` | Remove a rating |
| `RATING userID itemID` | Get a specific rating |
| `AVERAGE itemID` | Get average rating of an item |

---

## 🚀 Compilation & Usage

**Compile:**
```bash
gcc -Wall -Wextra -o hw2 hw2.c
```

**Run:**
```bash
./hw2
```

---

## 🧪 Sample Input / Output

**Input:**
```
INSERT 1 1 5
INSERT 1 2 1
INSERT 2 1 3.5
INSERT 2 2 5
RATING 2 1
RATING 2 3
INSERT 1 2 4
AVERAGE 2
AVERAGE 3
```

**Output:**
```
Customer rating (1, 1) is added successful
Customer rating (1, 2) is added successful
Customer rating (2, 1) is added successful
Customer rating (2, 2) is added successful
Customer rating (2, 1) is: 3.5
Customer rating (2, 3) is: 0.0
Customer rating (1, 2) is updated
Average rating (2) is: 4.5
Average rating (3) is: 0.0
```

---

## 📚 Implementation Details

- Singly linked list with `head` pointer
- Dynamic memory allocation with `malloc` / `free`
- Input read line by line with `fgets` + `sscanf`
- Only standard C libraries used: `stdio.h`, `stdlib.h`, `string.h`

---

## 📝 Notes

- A user can rate an item only once — duplicate inserts update the existing rating
- Multiple users can rate the same item
- Memory is properly freed on program exit
