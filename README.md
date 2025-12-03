# Banker's Algorithm Visual Simulator

A C-based implementation of the **Banker’s Algorithm** with automatic **GraphViz visualization**.
This project allows users to input the system state (Allocation, Max, Total resources), check if the state is **SAFE** or **UNSAFE**, and generate a **resource-process graph** in `.dot` and `.png` formats.

---

## 📌 Features

* Full implementation of **Banker’s Algorithm** (Safety Check).
* Computes:

  * Allocation Matrix
  * Max Matrix
  * Need Matrix
  * Available Vector
* Generates a **GraphViz DOT file** showing:

  * Processes (P0…Pn)
  * Resources (R0…Rm)
  * Allocated edges
  * Needed edges (dashed)
* Exports visualization as:

  * `bank_state.dot`
  * `bank_state.png` (via GraphViz `dot` command)
* Simple command-line interface.

---

## 📁 Project Structure

```
project-folder/
│
├── pro.c                 # Main C source code
├── pro.exe               # Compiled application (if Windows)
├── bank_state.dot        # Auto-generated DOT graph
├── bank_state.png        # Rendered PNG graph (via GraphViz)
└── README.md             # Project documentation
```

---

## ⚙️ How the Algorithm Works

The program:

1. Accepts:

   * Number of processes (**n**)
   * Number of resource types (**m**)
   * Total available instances for each resource
   * Allocation matrix
   * Max matrix

2. Computes:

   * `Need[i][j] = Max[i][j] - Alloc[i][j]`
   * `Avail[j] = Total[j] - Σ Alloc[*][j]`

3. Runs **Safety Algorithm**:

   * Checks if all processes can complete sequentially without deadlock.
   * Prints **SAFE** or **UNSAFE** state.

4. Generates a DOT visualization:

   * Processes drawn as yellow boxes
   * Resources drawn as blue ellipses
   * Solid arrows = allocated resources
   * Dashed arrows = needed resources

---

## ▶️ How to Compile and Run

### **1. Compile**

```bash
gcc pro.c -o pro
```

### **2. Run**

```bash
./pro
```

---

## 🖼️ Generating the GraphViz Image

### **Step 1: Install GraphViz**

Windows:
Download from: [https://graphviz.org/download/](https://graphviz.org/download/)

Linux:

```bash
sudo apt install graphviz
```

### **Step 2: Convert `.dot` to `.png`**

After program runs, it creates `bank_state.dot`.

Use:

```bash
dot -Tpng bank_state.dot -o bank_state.png
```

This generates the final visualization image:

```
bank_state.png
```

You can open the PNG to view the resource–process graph.

---

## 📥 Sample Input

```
Enter number of processes and resource types: 5 3
Enter total resources (R0..R2): 10 5 7
Enter Allocation matrix (5 x 3):
0 1 0
2 0 0
3 0 2
2 1 1
0 0 2
Enter Max matrix (5 x 3):
7 5 3
3 2 2
9 0 2
2 2 2
4 3 3
```

---

## 📤 Sample Output

```
Available: 3 3 2
The system is in a SAFE state.
DOT file saved as 'bank_state.dot'
Render: dot -Tpng bank_state.dot -o bank_state.png
```

---

## 🧩 Visualization Example

The image generated will look similar to this (resource nodes, process nodes, edges):

*(You may include an actual screenshot of `bank_state.png` here in your repo)*

---

## 📚 Concepts Used

* Deadlock avoidance
* Resource allocation graphs
* Matrix-based state representation
* Safety algorithm
* GraphViz DOT rendering

---

## 🛠️ Requirements

* C Compiler (GCC/Clang/MSVC)
* GraphViz installed
* Windows, Linux, or macOS

---

## 📄 License

This project is open for educational use.

---
