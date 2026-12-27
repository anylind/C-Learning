This is an simple ELF (Executable and Linkable File) header interpreter.

 - For example output:
 ```ELF Header:
  Magic:     7f 45 4c 46 01 02 01 00 00 00 00 00 00 00 00 00
  Class:                             ELF32
  Data:                              2's complement, big endian
  Version:                           1
  OS/ABI:                            UNIX - System V
  ABI Version:                       0
  Type:                              Executable file
  Machine:                           Intel 80386
  Version:                           Current version (0x00000001)
  Entry point address:               0x08049000
  Start of program headers:          0x00000034
  Start of section headers:          0x000020c8
  Flags:                             0x00000000
  Size of this header:               52 (bytes)
  Size of program headers:           32 (bytes)
  Number of program headers:         5
  Size of section headers:           40 (bytes)
  Number of section headers:         6
  Section header string table index: 5
  ```
  
 -- This project can interpret either 32- and 64-bit programs.
 -- This project can interpret either liitle- and big-endian byte ordering.
