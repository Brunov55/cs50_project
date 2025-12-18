# PDB Structure Parser

## Project Overview

The PDB Structure Parser is a specialized C++ application designed for the extraction and hierarchical representation of macromolecular structural data from Protein Data Bank (PDB) files. This project focuses strictly on the accurate parsing of raw atomic records and the construction of a robust, object-oriented memory model of the protein.

The primary goal of this software is to serve as a foundational tool for bioinformatics workflows. By focusing solely on parsing logic, it provides a clean, verifiable representation of the input data (Proteins, Chains, Residues, and Atoms) without the overhead of derived data calculations or secondary analysis.

## Motivation

This project was undertaken with a strong personal and academic motivation, stemming from my background as a chemistry student with a keen interest in scientific software development, particularly within the field of biochemistry. My dual passions for science and technology converge in initiatives like this, where I can actively explore their synergistic potential. The goal is to contribute to the development of robust scientific programming solutions that can streamline complex research processes, enhance data analysis, and ultimately accelerate scientific discovery. This project represents a step towards becoming a proficient scientific programmer, capable of building tools that empower researchers and simplify intricate scientific challenges.

## Architecture and File Description

The codebase is organized into distinct modules, enforcing a separation of concerns between data representation, file I/O, and the application driver.

### Entry Point
*   **`main.cpp`**: This file acts as the driver for the application. It handles command-line argument parsing (`--in` for input files, `--out` for output). Crucially, the main control flow is designed to be modular; it instantiates the `PdbReader`, executes the parsing, and then directly handles the visualization of the data. It outputs a hierarchical, indented text format directly to the specified output stream. This design facilitates easier debugging and human verification of the parsed object model, ensuring that the parent-child relationships between Chains, Residues, and Atoms are correctly established in memory.

### Input/Output Module (`io/`)
*   **`io/PdbReader.h` & `io/PdbReader.cpp`**: These files contain the core parsing engine. The `PdbReader` class is responsible for reading standard PDB files line-by-line. It implements a state machine that tracks the current chain and residue context, handling the often-messy reality of PDB formatting (such as alternate location indicators and non-contiguous residue numbering). A specific design choice here was to aggregate atoms into `ResidueData` structures dynamically before committing them to the final `Chain` objects. This allows the parser to robustly handle cases where atom records for a single residue might be split or unordered, ensuring data integrity.

### Domain Model (`domain/`)
The domain layer defines the "shape" of the data. These classes are designed to be "dumb" data containers, free of heavy business logic, to maximize their reusability.

*   **`domain/Protein.h`**: The top-level aggregate root. It represents the entire loaded structure and owns a collection of `Chain` objects.
*   **`domain/Chain.h`**: Represents a polypeptide chain. It maintains a list of `Residue` objects and carries the chain identifier (e.g., Chain 'A').
*   **`domain/Residue.h` & `domain/Residue.cpp`**: This class represents a single amino acid or nucleic acid residue. It acts as a container for its constituent atoms and maintains pointers to key backbone atoms (N, CA, C, O) for quick access. This structure simplifies navigation within the protein hierarchy.
*   **`domain/PdbAtom.h` & `domain/PdbAtom.cpp`**: An extension of the basic `Atom` concept, adding PDB-specific metadata such as occupancy, temperature factors (B-factor), and atom names (e.g., "CA", "CB").
*   **`domain/Atom.h` & `domain/Atom.cpp`**: The foundational class representing a chemical element. It includes a lookup table for atomic weights and symbols, allowing the system to derive chemical properties from simple atomic numbers or symbols.

## Design Decisions and Rationale

### 1. Dedicated Parsing Focus
The core philosophy of this tool is to do *one thing well*: parsing. By strictly limiting the scope to data extraction and representation, the project serves as a lightweight and versatile component. It avoids the complexity of secondary structure analysis or molecular dynamics, making it an ideal starting point for building custom analysis pipelines where the user needs full control over the data model.

### 2. Hierarchical Object Model vs. Flat Arrays
I chose to implement a deep object hierarchy (`Protein` -> `vector<Chain>` -> `vector<Residue>` -> `vector<Atom>`) rather than a flat array of atoms (which is how some simple parsers work). While this increases memory overhead slightly due to object pointers and vector metadata, it vastly improves the logical accessibility of the data. A developer can easily iterate over "Chain A" or ask for "Residue 42", operations that are cumbersome in flat-array implementations. This favors developer ergonomics and code clarity over premature micro-optimization.

### 3. Standard Library Ownership
The project strictly utilizes modern C++ conventions for memory management. `std::unique_ptr` is used to pass ownership of the `Protein` object from the reader to the consumer, and `std::vector` is used for all internal collections. This eliminates manual memory management (`new`/`delete`), preventing memory leaks and ensuring exception safety. This choice reflects a commitment to modern, safe C++ practices.

## Usage

The project is built using a standard Makefile.

1.  **Build:** Run `make` in the project root to compile the `pdb_parser` binary.
2.  **Run:** `./pdb_parser --in <input_file.pdb> [--out <output_file.txt>]`
    *   Example: `./pdb_parser --in 9HVE.pdb --out structure_dump.txt`
3.  **Clean:** Run `make clean` to remove build artifacts.

The output file will contain a structured text dump demonstrating the parser's interpretation of the PDB hierarchy.