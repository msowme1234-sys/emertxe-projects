# LSB Steganography

Hides a secret text file inside a BMP image using the least significant bits, and decodes it again. Supply your own .bmp image.

## Build and run

```bash
gcc *.c -o stego
./stego -e image.bmp secret.txt stego.bmp
./stego -d stego.bmp decoded.txt
```
