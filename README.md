# Huffman Data Compressor

This project is a custom file compression and decompression tool developed in C++. It utilizes the Huffman coding algorithm to achieve efficient, lossless data compression. The tool includes a web interface built with Flask, allowing users to easily compress and decompress single files or entire folders through a browser.

## Features

- **Lossless Compression:** The Huffman algorithm ensures that no data is lost during the compression and decompression process.
- **Custom Data Structures:** The C++ implementation uses custom data structures for the Huffman tree, which minimizes compression overhead and optimizes speed.
- **Efficient Decompression:** The tool can accurately reconstruct the original data from a compressed file.
- **Web Interface:** A user-friendly web application (using Python Flask) allows for easy file and folder selection for compression or decompression.
- **Average 60% File Size Reduction:** The frequency-based encoding approach can, on average, reduce file sizes by 60% depending on the input data.

## Project Structure

The project is composed of several C++ files that handle the core compression and decompression logic, a Makefile for compilation, and a Python Flask application that provides a web-based front-end.

- `compress.cpp`: The main C++ file for the compression logic. It reads a file, builds a Huffman tree based on character frequencies, and writes the compressed data to an output file.
- `uncompress.cpp`: The main C++ file for the decompression logic. It reads the frequency table from the compressed file, reconstructs the Huffman tree, and decodes the data.
- `HCTree.hpp` / `HCTree.cpp`: Header and implementation files for the HCTree class, which manages the Huffman tree data structure.
- `Helper.hpp` / `Helper.cpp`: Utility classes for handling bit-level input and output streams (`FancyInputStream` and `FancyOutputStream`).
- `Makefile`: Automates the compilation of the C++ source files into executable `compress` and `uncompress` binaries.
- `app.py`: The Flask application that serves the web interface and handles file uploads, calling the C++ executables via subprocess.
- `index.html` / `styles.css`: The HTML and CSS for the web interface.

## How to Run

1. **Compile the C++ programs:**
 `make`

This will create two executable files: `compress` and `uncompress`.

2. **Run the Flask web server:**

   ```bash
   python3 app.py
   ```

3. **Access the application:**

   Open your web browser and navigate to [http://127.0.0.1:5000](http://127.0.0.1:5000). You can then upload files or folders to compress or decompress them.

