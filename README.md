# Image Steganography using C

A command-line image steganography application developed using C that hides secret file data inside BMP images using the Least Significant Bit (LSB) technique.

## Overview

Image Steganography is a technique of hiding information inside an image without making noticeable visual changes to the original image.

This project implements LSB encoding and decoding to embed a secret file into a BMP image and retrieve the hidden data later.

A magic string is used to identify whether an image contains hidden information.

## Features

- Encode secret files into BMP images.
- Decode hidden data from stego images.
- Embed and retrieve file extensions.
- Store and retrieve the original secret file size.
- Verify encoded images using a magic string.
- Check image capacity before encoding.
- Preserve the original BMP header.
- Copy remaining image data after encoding.

## Supported Secret File Extensions

- `.txt`
- `.c`
- `.cpp`
- `.sh`

## Technologies & Concepts Used

- C Programming
- Structures
- Pointers
- File Handling
- Bitwise Operations
- Least Significant Bit (LSB) Manipulation
- Binary File Processing
- Dynamic Data Handling
- Command-Line Argument Handling

## How LSB Steganography Works

The Least Significant Bit technique hides information by modifying the last bit of image data bytes.

For example:

Original byte:

```text
10110100
```

After encoding one bit:

```text
10110101
```

Only the least significant bit changes, making the modification difficult to notice visually.

The application uses 8 image bytes to encode one secret data byte.

## Project Structure

```text
Image-Steganography-using-C/
│
├── main.c
├── encode.c
├── encode.h
├── decode.c
├── decode.h
├── common.h
├── beautiful.bmp
├── secret.txt
└── README.md
```

## Compilation

Compile the source files using GCC:

```bash
gcc -Wall -Wextra main.c encode.c decode.c -o steganography
```

## How to Run

### 1. Encoding

To hide a secret file inside a BMP image:

```bash
./steganography -e beautiful.bmp secret.txt stego.bmp
```

The output filename is optional. If omitted, the program uses `stego.bmp`.

```bash
./steganography -e beautiful.bmp secret.txt
```

### 2. Decoding

To retrieve the hidden file:

```bash
./steganography -d stego.bmp
```

The decoded file is saved using the filename:

```text
decoded.txt
```

The output extension is determined from the encoded secret file extension.

## Encoding Process

1. Validate the input image and secret file.
2. Open the source image, secret file, and output image.
3. Check whether the BMP image has sufficient capacity.
4. Copy the BMP header.
5. Encode the magic string.
6. Encode the secret file extension.
7. Encode the secret file size.
8. Encode the secret file data.
9. Copy the remaining image data.

## Decoding Process

1. Open the stego image.
2. Skip the BMP header.
3. Decode and verify the magic string.
4. Retrieve the secret file extension.
5. Retrieve the original secret file size.
6. Decode the hidden file data.
7. Save the recovered file.

## Requirements

- GCC compiler
- Linux environment
- BMP input image compatible with the implementation (24-bit, uncompressed BMP)
- Secret file with a supported extension

## Learning Outcomes

This project helped me gain practical experience with bitwise operations, binary file handling, LSB manipulation, and understanding how data can be embedded and extracted from image files.

It also improved my understanding of modular programming and handling multiple files through command-line applications.

## Author

**Adithyan S**
