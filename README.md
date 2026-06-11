# Image Steganography Project (C Language)

## 📌 Description
This project implements Image Steganography using C programming. It hides secret text data inside BMP images using the LSB (Least Significant Bit) technique and retrieves the hidden data without affecting the image quality.

## 🚀 Features
- Hide secret data inside BMP images
- Extract hidden data from encoded images
- Uses LSB technique for data hiding
- Simple command-line interface
- Generates decoded output file automatically

## ⚙️ How It Works

### Encoding:
- Takes a BMP image and a secret text file
- Embeds secret data into image pixels using LSB technique
- Creates encoded image file

### Decoding:
- Reads encoded BMP image
- Extracts hidden data
- Generates output file (default: decoded_output)

## ▶️ How to Run

### Encoding:
```bash
./a.out -e beautiful.bmp secret.txt

