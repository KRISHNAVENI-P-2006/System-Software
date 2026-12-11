# System Software Lab

A collection of System Software lab programs implemented as part of the Computer Science and Engineering curriculum.

This repository contains implementations of fundamental system software concepts, including assemblers, loaders, macro processors, lexical analysis, parsing techniques and intermediate code generation.

The programs are intended to understand the internal working of system software components and the different phases involved in language processing.

## 📚 Programs Included

| No. | Experiment | Description |
|:---:|---|---|
| 1 | Two-Pass Assembler | Implements a two-pass assembler using intermediate code, symbol table and opcode table. |
| 2 | Absolute Loader | Implements an absolute loader to load object code into specified memory locations. |
| 3 | Intermediate Code Generation | Generates intermediate representations such as Three Address Code, Quadruples, Triples and Indirect Triples. |
| 4 | Lexical Analyzer | Identifies tokens such as keywords, identifiers, operators and constants from source code. |
| 5 | Single-Pass Assembler | Implements a single-pass assembler with symbol table management and forward reference handling. |
| 6 | Single-Pass Macro Processor | Implements macro definition processing, parameter substitution and macro expansion. |
| 7 | Lex and Yacc | Implements lexical analysis and parsing using Lex and Yacc tools. |
| 8 | First and Follow | Computes the FIRST and FOLLOW sets for a given grammar. |
| 9 | Recursive Descent Parser | Implements a top-down parser using recursive procedures for grammar productions. |
| 10 | Shift-Reduce Parser | Implements bottom-up parsing using shift and reduce operations. |

## 🛠️ Technologies Used

- **C** – Implementation of system software algorithms and data structures.
- **Lex (Flex)** – Generation of lexical analyzers.
- **Yacc (Bison)** – Generation of syntax analyzers.
- **GCC** – Compilation of C programs.
- **Linux / Ubuntu** – Development and execution environment.

## ⚙️ Getting Started

### 1. Clone the Repository

```bash
git clone https://github.com/KRISHNAVENI-P-2006/System-Software.git
```

### 2. Navigate to the Repository

```bash
cd System-Software
```

### 3. Compile and Run C Programs

Navigate to the respective experiment folder and compile the C source file:

```bash
gcc filename.c -o output
./output
```

### 4. Run Lex and Yacc Programs

Make sure Lex/Flex, Yacc/Bison and GCC are installed.

For a Lex program:

```bash
flex filename.l
gcc lex.yy.c -o output -lfl
./output
```

For a Lex and Yacc program:

```bash
bison -d filename.y
flex filename.l
gcc lex.yy.c filename.tab.c -o output -lfl
./output
```

*Note: Compilation commands may vary depending on the program's file names and dependencies.*

## 🎯 Learning Objectives

Through these implementations, this repository explores:

- Understanding the working of assemblers and loaders.
- Managing symbol tables, opcode tables and forward references.
- Understanding macro definition and expansion.
- Performing lexical analysis and syntax analysis.
- Exploring top-down and bottom-up parsing techniques.
- Understanding different intermediate code representations.
- Applying fundamental data structures in system software implementation.

## 📂 Repository Structure

```text
System-Software/
│
├── 2 Pass Assembler/
├── Absolute Loader/
├── Intermediate_Code_Genarator/
├── Lexical_Analyzer/
├── Single Pass Assembler/
├── Single pass macro/
├── lex_yacc/
│
├── firstnfollow.c
├── recursive decent parser.c
└── shift reduce parser.c
```

## 👩‍💻 Author

**Krishnaveni P**

Computer Science and Engineering Student

[GitHub Profile](https://github.com/KRISHNAVENI-P-2006)

---

⭐ This repository serves as a collection of System Software lab implementations and a reference for understanding core system software concepts.
