# CS 300: Data Structures and Algorithms Portfolio

Jacobsin Enriquez · Southern New Hampshire University

This repository holds two pieces of my work from CS 300:

| Folder | What it is |
|---|---|
| [`Project-One`](Project-One/) | My runtime and memory analysis of a vector, a hash table, and a binary search tree for the ABCU advising program, with my recommendation |
| [`Project-Two`](Project-Two/) | `ProjectTwo.cpp`, the working C++ program that loads the course file into a binary search tree and prints the Computer Science courses in alphanumeric order |

## Project Two at a glance

The program loads the ABCU course file, checks every line and every prerequisite, and gives advisors a menu:

1. Load Data Structure
2. Print Course List (all courses in alphanumeric order)
3. Print Course (one course with its prerequisites and their titles)
9. Exit

![Loading the file and printing the course list](Project-Two/screenshots/run_load_and_course_list.png)

![Looking up CSCI400, an invalid choice, and exiting](Project-Two/screenshots/run_course_lookup_and_exit.png)

To run it, compile `ProjectTwo.cpp` with any C++17 compiler (or open it in Visual Studio), put the course CSV in the same folder, choose option 1, and enter the file name.

---

## Reflection

**What was the problem you were solving in the projects for this course?**

The advisors in the Computer Science department at ABCU needed a program that could do two jobs. It had to print every course in the program in alphanumeric order, and it had to look up a single course and show its title and prerequisites. The course data comes from a file, so the program also had to read that file, check it for bad lines and missing prerequisites, and store the courses in a data structure that handles both jobs well.

**How did you approach the problem? Consider why data structures are important to understand.**

I planned before I coded. In Project One, I wrote pseudocode for the same program three times, once with a vector, once with a hash table, and once with a binary search tree, and then I measured how each one would perform. I pictured them as three ways to store parts in a shop. The vector is a pile on a bench, the hash table is a labeled parts wall, and the tree is a parts room shelved by part number. The vector loads fast but has to be searched one item at a time and sorted before it can print in order. The hash table finds one course in about one step but has to copy out and sort everything to print the list. The tree finds a course in about log n steps and prints the sorted list with a single in-order walk. Advisors load the file once and then search and print over and over, so I recommended the tree. That is why data structures matter. The same program can be fast or slow depending on where the data lives, and the right choice depends on how the program will actually be used.

**How did you overcome any roadblocks you encountered while going through the activities or project?**

I broke every problem into small steps and compiled after each one, so a mistake stayed small. Some roadblocks were about the language. Typing letters at the menu jammed `cin` in an endless loop, so I read the whole line as text and converted it safely. A hidden carriage return at the end of each line made "MATH201" fail to match, so I wrote a trim function. Other roadblocks were about understanding. I mixed up an empty node from the hash table with an empty spot in the tree, which is just a null pointer, and I ran a small memory test that showed deleting only the root of a tree frees one node and leaks the rest. Working through short quizzes before writing each function helped me catch those misunderstandings early. My Project One feedback also taught me something. My runtime charts left out the prerequisite check that runs after the file is read, and including it makes the vector's load O(n²) instead of O(n). It did not change my recommendation, but it showed me that the analysis has to cover everything the code actually does.

**How has your work on this project expanded your approach to designing software and developing programs?**

I now design first and translate second. My Project Two code follows my Project One pseudocode function by function, from LOAD_COURSES to PRINT_IN_ORDER, so writing the C++ was mostly turning a plan I already trusted into code. I also think about the workload before I pick a structure. Before this course, I would have reached for a vector by default.

**How has your work on this project evolved the way you write programs that are maintainable, readable, and adaptable?**

I keep each function to one job, so trimming, splitting, loading, searching, and printing each live in their own place and can be fixed or reused without touching the rest. I keep the tree's internals private and give the rest of the program a small set of public functions, so nothing outside the class can break the tree by accident. I validate input instead of trusting it, and the loader rejects a bad file completely rather than leaving partial data behind. I also write comments that explain why a step exists, not just what it does, and I use clear, consistent names. If ABCU adds courses or changes the file, the program handles it without changes, and swapping in a self-balancing tree later would only touch the tree class.
